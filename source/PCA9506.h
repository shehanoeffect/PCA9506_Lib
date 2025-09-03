/******************************************************************************
 * @file        PCA9506.h
 * @brief       PCA9506 Device driver header .
 *
 * @author      Shehan Sooriyaarachchi
 * @date        05-MAR-2025
 * @version     V1.0
 *
 * @details     Basic IO functions and type declarations

 ******************************************************************************/

#ifndef _PCA9506_H
#define _PCA9506_H

// C_LANG INCLUDES
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

// DEVELOPER SETTINGS

#define DEBUG_PCA9506 1

// INCLUDE DEPENDENCIES
#include "PCA9506_platform_specific.h"

// DEVICE CONSTANTS
#define NUM_PORTS 5
_Static_assert(NUM_PORTS == 5, "Error: NUM_PORTS must be 5");

typedef enum
{
	NO_ERROR,
	OUT_OF_BOUND = -1,
	NOT_INITIALIZED = -2,
	WRONG_CONFIGURATION = -3
} PCA9506_Errors;

typedef enum
{
	IN_RESET,
	IN_SET,
} PCA9506_IN_STATUS;

typedef enum
{
	OUT_RESET,
	OUT_SET
} PCA9506_OUT_STATUS;

typedef enum
{
	NOT_INVERTED,
	INVERTED
} PCA9506_POLRTY_STATUS;

typedef enum
{
	OUTPUT = 0,
	INPUT = 1
} PCA9506_I0_STATUS;

typedef enum
{
	INTRPT_ON,
	INTRPT_OFF
} PCA9506_INTRPT_STATUS;

// REGISTER ADDRESSES (portlists)
extern const uint8_t PCA9506_in_regs[];
extern const uint8_t PCA9506_out_regs[];
extern const uint8_t PCA9506_polar_regs[];
extern const uint8_t PCA9506_ioconfig_regs[];
extern const uint8_t PCA9506_mskintrpt_regs[];

typedef struct PCA9506_deviceType
{
	// attributes
	//	struct PCA9506_deviceType *self;
	I2C_Interface *i2c_bus; // must
	uint8_t i2c_txbuf;
	uint8_t i2c_rxbuf;
	uint8_t i2c_slave_addr; // must
	//**private methods**
	//    int (*confg_intrpt)();
	//    int (*confg_polrty)();
	//**public methods**
	int (*write_port)(struct PCA9506_deviceType, uint8_t, uint8_t);
	int (*write_pin)(struct PCA9506_deviceType, uint8_t, uint8_t, bool);
	int (*read_port)(struct PCA9506_deviceType, uint8_t);
	int (*read_pin)(struct PCA9506_deviceType, uint8_t, uint8_t);
	int (*pinMode_set)(struct PCA9506_deviceType, uint8_t, uint8_t, uint8_t);
	int (*pinMode_get)(struct PCA9506_deviceType, uint8_t, uint8_t);
	int (*portMode_set)(struct PCA9506_deviceType device, uint8_t port, uint8_t bitvals);
	int (*portMode_get)(struct PCA9506_deviceType device, uint8_t port);
	int (*pin_cfg_intrpt)(struct PCA9506_deviceType, uint8_t, uint8_t, uint8_t);
	int (*pin_cfg_polar)(struct PCA9506_deviceType, uint8_t, uint8_t, uint8_t);

} PCA9506_deviceType;

PCA9506_deviceType init_PCA9506(I2C_Interface *i2c_bus, uint8_t slave_adr);

#endif
