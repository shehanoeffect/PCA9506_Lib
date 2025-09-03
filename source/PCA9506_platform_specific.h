/******************************************************************************
 * @file        PCA9506_platform_specific.h
 * @brief       host platform definitions
 *
 * @author      Shehan Sooriyaarachchi
 * @date        05-MAR-2025
 * @version     V1.0
 *
 * @details     host platform definition for PCA9506

 ******************************************************************************/

#ifndef _PCA9506_USER_H
#define _PCA9506_USER_H

typedef enum
{
    STM32 = 1,
    ARDUINO,
    ESP
} platforms;

#define PLATFORM STM32

// C_LANG INCLUDES
#include <stdint.h>

// platform specific includes
#if PLATFORM == STM32
#define I2C_TIMEOUT 1000
#endif

typedef struct I2C_Interface
{
    void *driver;
    int (*init)(void *drvr);
    int (*master_transmit)(void *, uint8_t, uint8_t *);
    int (*master_receive)(void *, uint8_t, uint8_t *);
    int (*mem_write)(void *, uint8_t, const uint8_t, uint8_t *);
    int (*mem_read)(void *, uint8_t, uint8_t, uint8_t *);
    int (*deInit)(void *);
} I2C_Interface;

I2C_Interface create_i2c(void *drvr);

#endif
