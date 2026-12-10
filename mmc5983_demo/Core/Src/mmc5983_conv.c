/*
 * mmc5983_conv.c
 *
 *  Created on: Dec 10, 2026
 *      Author: kaashvi
 */

#include "mmc5983_conv.h"

void MMC5983_UnpackRaw(const uint8_t buf[7], MMC5983_Raw *raw)
{
    /* buf[0],buf[1] = X high bits, buf[2],buf[3] = Y, buf[4],buf[5] = Z
       buf[6] holds the 2 leftover low bits of each axis:
       bit layout of buf[6] = [X1 X0 Y1 Y0 Z1 Z0 0 0]                   */
    raw->x = ((uint32_t)buf[0] << 10) | ((uint32_t)buf[1] << 2)
           | ((buf[6] >> 6) & 0x03u);
    raw->y = ((uint32_t)buf[2] << 10) | ((uint32_t)buf[3] << 2)
           | ((buf[6] >> 4) & 0x03u);
    raw->z = ((uint32_t)buf[4] << 10) | ((uint32_t)buf[5] << 2)
           | ((buf[6] >> 2) & 0x03u);
}
void MMC5983_RawToTesla(const MMC5983_Raw *raw, MMC5983_Field *out)
{
    const float scale = MMC5983_GAUSS_TO_TESLA / MMC5983_COUNTS_PER_GAUSS;

    out->x = (float)((int32_t)raw->x - MMC5983_NULL_FIELD_COUNTS) * scale;
    out->y = (float)((int32_t)raw->y - MMC5983_NULL_FIELD_COUNTS) * scale;
    out->z = (float)((int32_t)raw->z - MMC5983_NULL_FIELD_COUNTS) * scale;
}
