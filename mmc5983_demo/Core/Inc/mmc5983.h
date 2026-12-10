#ifndef MMC5983_H
#define MMC5983_H

#include "stm32u5xx_hal.h"
#include <stdint.h>
#include <stdbool.h>
#include "mmc5983_conv.h"
/* I2C address: the chip's 7-bit address is 0x30.
   The STM32 HAL wants it shifted left by one bit. */
#define MMC5983_I2C_ADDR          (0x30u << 1)

/* Register addresses (from the datasheet register map) */
#define MMC5983_REG_XOUT0         0x00u   /* first of 7 data bytes */
#define MMC5983_REG_STATUS        0x08u
#define MMC5983_REG_CTRL0         0x09u
#define MMC5983_REG_CTRL1         0x0Au
#define MMC5983_REG_PRODUCT_ID    0x2Fu

#define MMC5983_PRODUCT_ID_VALUE  0x30u   /* what the ID register should read */
/* Bits inside the registers */
#define MMC5983_STATUS_MEAS_M_DONE  (1u << 0)   /* status bit 0: measurement finished */
#define MMC5983_CTRL0_TM_M          (1u << 0)   /* control 0 bit 0: start measuring   */
#define MMC5983_CTRL1_SW_RST        (1u << 7)   /* control 1 bit 7: reset the chip    */

#define MMC5983_RESET_TIME_MS       10u         /* chip needs 10 ms after reset */
typedef enum {
    MMC5983_OK     =  0,
    MMC5983_ERROR  = -1,   /* I2C transfer failed */
    MMC5983_BAD_ID = -2    /* chip answered, but with the wrong ID */
} MMC5983_Status;

typedef enum {
    MMC5983_STATE_IDLE = 0,    /* nothing in progress */
    MMC5983_STATE_MEASURING    /* measurement started, waiting for it to finish */
} MMC5983_State;

typedef struct {
    I2C_HandleTypeDef *hi2c;   /* which I2C port the chip is on */
    uint8_t            addr;   /* chip address in HAL format */
    MMC5983_State      state;  /* what the driver is doing right now */
    MMC5983_Field      field;  /* latest reading, in tesla */
} MMC5983_Handle;
/* --- Milestone 1: is the chip there? --- */
MMC5983_Status MMC5983_Init(MMC5983_Handle *dev, I2C_HandleTypeDef *hi2c);
MMC5983_Status MMC5983_ReadProductId(MMC5983_Handle *dev, uint8_t *id);
MMC5983_Status MMC5983_SoftReset(MMC5983_Handle *dev);

/* --- Milestone 2: take a measurement --- */
MMC5983_Status MMC5983_StartMeasurement(MMC5983_Handle *dev);
MMC5983_Status MMC5983_IsMeasurementDone(MMC5983_Handle *dev, bool *done);
MMC5983_Status MMC5983_ReadRaw(MMC5983_Handle *dev, MMC5983_Raw *raw);

/* --- Milestone 3: do it all without waiting --- */
MMC5983_Status MMC5983_Poll(MMC5983_Handle *dev, bool *new_sample);

#endif /* MMC5983_H */
