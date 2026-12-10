/*
 * mmc5983.c
 *
 *  Created on: Dec 10, 2026
 *      Author: kaashvi
 */


#include "mmc5983.h"

#define MMC5983_I2C_TIMEOUT_MS  10u   /* give up on a transfer after 10 ms */

/* Read 'len' bytes, starting at register 'reg', into 'buf' */
static MMC5983_Status mmc5983_read_regs(MMC5983_Handle *dev, uint8_t reg,
                                        uint8_t *buf, uint16_t len)
{
    HAL_StatusTypeDef r = HAL_I2C_Mem_Read(dev->hi2c, dev->addr, reg,
                                           I2C_MEMADD_SIZE_8BIT, buf, len,
                                           MMC5983_I2C_TIMEOUT_MS);
    return (r == HAL_OK) ? MMC5983_OK : MMC5983_ERROR;
}

/* Write one byte 'value' into register 'reg' */
static MMC5983_Status mmc5983_write_reg(MMC5983_Handle *dev, uint8_t reg,
                                        uint8_t value)
{
    HAL_StatusTypeDef r = HAL_I2C_Mem_Write(dev->hi2c, dev->addr, reg,
                                            I2C_MEMADD_SIZE_8BIT, &value, 1,
                                            MMC5983_I2C_TIMEOUT_MS);
    return (r == HAL_OK) ? MMC5983_OK : MMC5983_ERROR;
}
MMC5983_Status MMC5983_ReadProductId(MMC5983_Handle *dev, uint8_t *id)
{
    return mmc5983_read_regs(dev, MMC5983_REG_PRODUCT_ID, id, 1);
}

MMC5983_Status MMC5983_SoftReset(MMC5983_Handle *dev)
{
    MMC5983_Status s = mmc5983_write_reg(dev, MMC5983_REG_CTRL1,
                                         MMC5983_CTRL1_SW_RST);
    if (s != MMC5983_OK)
        return s;

    HAL_Delay(MMC5983_RESET_TIME_MS);   /* chip is busy restarting */
    return MMC5983_OK;
}

MMC5983_Status MMC5983_Init(MMC5983_Handle *dev, I2C_HandleTypeDef *hi2c)
{
    dev->hi2c  = hi2c;
    dev->addr  = MMC5983_I2C_ADDR;
    dev->state = MMC5983_STATE_IDLE;

    uint8_t id = 0;
    if (MMC5983_ReadProductId(dev, &id) != MMC5983_OK)
        return MMC5983_ERROR;                 /* nobody answered */

    if (id != MMC5983_PRODUCT_ID_VALUE)
        return MMC5983_BAD_ID;                /* something answered, but not our chip */

    return MMC5983_SoftReset(dev);            /* known clean state */
}
MMC5983_Status MMC5983_StartMeasurement(MMC5983_Handle *dev)
{
    return mmc5983_write_reg(dev, MMC5983_REG_CTRL0, MMC5983_CTRL0_TM_M);
}

MMC5983_Status MMC5983_IsMeasurementDone(MMC5983_Handle *dev, bool *done)
{
    uint8_t status = 0;
    MMC5983_Status s = mmc5983_read_regs(dev, MMC5983_REG_STATUS, &status, 1);
    if (s != MMC5983_OK)
        return s;

    *done = (status & MMC5983_STATUS_MEAS_M_DONE) != 0;
    return MMC5983_OK;
}

MMC5983_Status MMC5983_ReadRaw(MMC5983_Handle *dev, MMC5983_Raw *raw)
{
    uint8_t buf[7];   /* X high, X mid, Y high, Y mid, Z high, Z mid, leftover bits */
    MMC5983_Status s = mmc5983_read_regs(dev, MMC5983_REG_XOUT0, buf, 7);
    if (s != MMC5983_OK)
        return s;

    MMC5983_UnpackRaw(buf, raw);
    return MMC5983_OK;
}
MMC5983_Status MMC5983_Poll(MMC5983_Handle *dev, bool *new_sample)
{
    MMC5983_Status s;
    *new_sample = false;

    if (dev->state == MMC5983_STATE_IDLE) {
        /* Nothing running: start a measurement and come back later */
        s = MMC5983_StartMeasurement(dev);
        if (s == MMC5983_OK)
            dev->state = MMC5983_STATE_MEASURING;
        return s;
    }

    /* A measurement is running: is it finished yet? */
    bool done = false;
    s = MMC5983_IsMeasurementDone(dev, &done);
    if (s != MMC5983_OK)
        return s;
    if (!done)
        return MMC5983_OK;            /* not yet: return immediately, try again later */

    /* Finished: read, convert, store, and get ready for the next one */
    MMC5983_Raw raw;
    s = MMC5983_ReadRaw(dev, &raw);
    if (s != MMC5983_OK)
        return s;

    MMC5983_RawToTesla(&raw, &dev->field);
    dev->state = MMC5983_STATE_IDLE;
    *new_sample = true;
    return MMC5983_OK;
}
