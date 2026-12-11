# MMC5983 driver (STM32U5, HAL, I2C)
- mmc5983.c/.h: hardware layer (init, measurement, non-blocking Poll)
- mmc5983_conv.c/.h: maths (raw bytes to tesla), tested on a PC via tests/test_conv.c
- Output unit: tesla
- Tested: conversion maths on laptop (all cases pass)
- NOT yet tested on hardware: chip ID/address, reset, measurement, real readings
- I2C pins in the project are CubeMX defaults (PG14/PG13), to be changed to match the board
- Datasheet used: MMC5983MA Rev A (4/3/2019)
