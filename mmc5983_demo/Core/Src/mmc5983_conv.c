/*
 * mmc5983_conv.c
 *
 *  Created on: Dec 10, 2026
 *      Author: kaashvi
 */


#ifndef MMC5983_CONV_H
#define MMC5983_CONV_H

#include <stdint.h>
/* Numbers from the datasheet (18-bit mode) */
#define MMC5983_NULL_FIELD_COUNTS  131072     /* what the chip outputs at zero field */
#define MMC5983_COUNTS_PER_GAUSS   16384.0f   /* counts for each gauss of field */
#define MMC5983_GAUSS_TO_TESLA     1.0e-4f    /* 1 gauss = 0.0001 tesla */
/* Raw numbers from the chip: 18 bits each, never negative */
typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t z;
} MMC5983_Raw;

/* Magnetic field in tesla */
typedef struct {
    float x;
    float y;
    float z;
} MMC5983_Field;
/* Turn the 7 bytes read from the chip into three raw numbers */
void MMC5983_UnpackRaw(const uint8_t buf[7], MMC5983_Raw *raw);

/* Turn raw numbers into tesla */
void MMC5983_RawToTesla(const MMC5983_Raw *raw, MMC5983_Field *out);

#endif /* MMC5983_CONV_H */
