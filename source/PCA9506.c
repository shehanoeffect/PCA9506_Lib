/******************************************************************************
 * @file        PCA9506.c
 * @brief       PCA9506 Device driver source .
 *
 * @author      Shehan Sooriyaarachchi
 * @date        05-MAR-2025
 * @version     V1.0
 *
 * @details     Basic IO functions and type definitions

 ******************************************************************************/
#include "PCA9506.h"
#include <string.h>
#include "error_police.h"

//========== temporary debug variables ========

// ===========================================

// REGISTER ADDRESSES (portlists)
const uint8_t PCA9506_in_regs[] = {0x00, 0x01, 0x02, 0x03, 0x04 /*,0x05,0x06,0x07*/}; //
const uint8_t PCA9506_out_regs[] = {0x08, 0x09, 0x0A, 0x0B, 0x0C /*, 0x0D, 0x0E, 0x0F*/};
const uint8_t PCA9506_polar_regs[] = {0x10, 0x11, 0x12, 0x13, 0x14 /*,0x15,0x16, 0x17*/};
const uint8_t PCA9506_ioconfig_regs[] = {0x18, 0X19, 0X1A, 0x1B, 0x1C /*, 0x1D, 0x1E, 0x1F*/};
const uint8_t PCA9506_mskintrpt_regs[] = {0x20, 0x21, 0x22, 0x23, 0x24 /*0x25, 0x26 ,0x27*/};

// Helper functions
uint8_t bitset(uint8_t *variable, uint8_t bitpos, bool setval)
{
	if (setval == true)
	{
		*variable = *variable | (1 << bitpos); // set a desired bit
	}
	else
	{
		*variable = *variable & ~(1 << bitpos); // reset a desired bit
	}
	return *variable;
}

bool bitget(uint8_t *variable, uint8_t bitpos)
{
	uint8_t val = (*variable >> bitpos) & 1;
	return val;
}

// private functions

// ------------- GENERAL REGISTER OPERATIONS ----------------------
static int PCA9506_write_register(PCA9506_deviceType device, const uint8_t *portlist, uint8_t port, uint8_t bitvals)
{
	if (port > 4)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: ports has to be 0 to 4", "PCA9506.C", "PCA9506_write_register");
#endif
		return OUT_OF_BOUND;
	}
	device.i2c_txbuf = bitvals;
	uint8_t reg = (uint8_t)portlist[port];
	return (device.i2c_bus->mem_write(device.i2c_bus->driver, device.i2c_slave_addr, reg, &(device.i2c_txbuf)));
}

static int PCA9506_read_register(PCA9506_deviceType device, const uint8_t *portlist, uint8_t port)
{
	if (port > 4)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: ports has to be 0 to 4", "PCA9506.C", "PCA9506_read_register");
#endif
		return OUT_OF_BOUND;
	}
	uint8_t reg = (uint8_t)portlist[port];
	if (device.i2c_bus->mem_read(device.i2c_bus->driver, device.i2c_slave_addr, reg, &(device.i2c_rxbuf)) == 0)
	{
		return device.i2c_rxbuf;
	}
	else
	{
		return -1;
	}
}

static int PCA9506_write_regbit(PCA9506_deviceType device, const uint8_t *portlist, uint8_t port, uint8_t bitpos, bool bitval)
{
	if (port > 4)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: ports has to be 0 to 4", "PCA9506.C", "PCA9506_write_regbit");
#endif
		return OUT_OF_BOUND;
	}
	if (bitpos > 7)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: pins from 0 to 7 only", "PCA9506.C", "PCA9506_write_regbit");
#endif
		return OUT_OF_BOUND;
	}
	uint8_t current_status = PCA9506_read_register(device, portlist, port);
	uint8_t new_status = bitset(&current_status, bitpos, bitval);
	return (PCA9506_write_register(device, portlist, port, new_status));
}

static int PCA9506_read_regbit(PCA9506_deviceType device, const uint8_t *portlist, uint8_t port, uint8_t bitpos)
{
	if (port > 4)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: ports has to be 0 to 4", "PCA9506.C", "PCA9506_read_regbit");
#endif
		return OUT_OF_BOUND;
	}
	if (bitpos > 7)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: pins from 0 to 7 only", "PCA9506.C", "PCA9506_read_regbit");
#endif
		return OUT_OF_BOUND;
	}
	uint8_t current_status = PCA9506_read_register(device, portlist, port);
	uint8_t bit_status = bitget(&current_status, bitpos);
	return bit_status;
}

// public functions

// --------------------- SPECIFIC REGISTER OPERATIONS -------------

// ** WHOLE PORT CONTROLS

static int PCA9506_portMode_set(PCA9506_deviceType device, uint8_t port, uint8_t bitvals)
{
	if (port > 4)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: ports has to be 0 to 4", "PCA9506.C", "PCA9506_portMode_set");
#endif
		return OUT_OF_BOUND;
	}
	//	PCA9506_write_register(device,PCA9506_ioconfig_regs, port,OUTPUT);
	return (PCA9506_write_register(device, PCA9506_ioconfig_regs, port, bitvals));
}

static int PCA9506_portMode_get(PCA9506_deviceType device, uint8_t port)
{
	if (port > 4)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: ports has to be 0 to 4", "PCA9506.C", "PCA9506_portMode_get");
#endif
		return OUT_OF_BOUND;
	}
	return (PCA9506_read_register(device, PCA9506_ioconfig_regs, port));
}

static int PCA9506_write_port(PCA9506_deviceType device, uint8_t port, uint8_t bitvals)
{
	if (port > 4)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: ports has to be 0 to 4", "PCA9506.C", "PCA9506_write_port");
#endif
		return OUT_OF_BOUND;
	}
	//	PCA9506_write_register(device,PCA9506_ioconfig_regs, port,OUTPUT);
	uint8_t port_io_status = PCA9506_portMode_get(device, port);
	if (port_io_status != 0x00)
	{
#if DEBUG_PCA9506 == 1
		log_error(WRONG_CONFIGURATION, "error: can't write - port contains pins set to input", "PCA9506.C", "PCA9506_write_port");
#endif
	}
	return (PCA9506_write_register(device, PCA9506_out_regs, port, bitvals));
}

static int PCA9506_read_port(PCA9506_deviceType device, uint8_t port)
{
	if (port > 4)
	{
#if DEBUG_PCA9506 == 1
		log_error(OUT_OF_BOUND, "error: ports has to be 0 to 4", "PCA9506.C", "PCA9506_read_port");
#endif
		return OUT_OF_BOUND;
	}
	uint8_t port_io_status = PCA9506_portMode_get(device, port);
	if (port_io_status != 0xFF)
	{
#if DEBUG_PCA9506 == 1
		log_error(WRONG_CONFIGURATION, "error: can't READ - port contains pins set to OUTPUT", "PCA9506.C", "PCA9506_read_port");
#endif
	}
	return (PCA9506_read_register(device, PCA9506_out_regs, port));
}

// ** Single pin controls
static int PCA9506_pinMode_set(PCA9506_deviceType device, uint8_t port, uint8_t bitpos, PCA9506_I0_STATUS iostatus)
{
	return (PCA9506_write_regbit(device, PCA9506_ioconfig_regs, port, bitpos, (uint8_t)iostatus));
}

static int PCA9506_pinMode_get(PCA9506_deviceType device, uint8_t port, uint8_t bitpos)
{
	return (PCA9506_read_regbit(device, PCA9506_ioconfig_regs, port, bitpos));
}

static int PCA9506_write_pin(PCA9506_deviceType device, uint8_t port, uint8_t bitpos, bool setval)
{
	uint8_t io_mode = PCA9506_pinMode_get(device, port, bitpos);
	if (io_mode == INPUT)
	{
#if DEBUG_PCA9506 == 1
		log_error(WRONG_CONFIGURATION, "error: writing to a pin init as input", "PCA9506.C", "PCA9506_write_pin");
#endif
		return WRONG_CONFIGURATION;
	}
	return (PCA9506_write_regbit(device, PCA9506_out_regs, port, bitpos, setval));
}

static int PCA9506_read_pin(PCA9506_deviceType device, uint8_t port, uint8_t bitpos)
{
	uint8_t io_mode = PCA9506_pinMode_get(device, port, bitpos);
	if (io_mode == OUTPUT)
	{
#if DEBUG_PCA9506 == 1
		log_error(WRONG_CONFIGURATION, "error: reading from a pin set as output", "PCA9506.C", "PCA9506_write_pin");
#endif
		return WRONG_CONFIGURATION;
	}
	return (PCA9506_read_regbit(device, PCA9506_in_regs, port, bitpos));
}

static int PCA9506_pin_cfg_intrpt(PCA9506_deviceType device, uint8_t port, uint8_t bitpos, PCA9506_INTRPT_STATUS intrpt_stat)
{
	uint8_t io_mode = PCA9506_pinMode_get(device, port, bitpos);
	if (io_mode == OUTPUT)
	{
#if DEBUG_PCA9506 == 1
		log_error(WRONG_CONFIGURATION, "error: interrupt cfg to a pin set as output", "PCA9506.C", "PCA9506_pin_cfg_intrpt");
#endif
		return WRONG_CONFIGURATION;
	}
	return (PCA9506_write_regbit(device, PCA9506_mskintrpt_regs, port, bitpos, (uint8_t)intrpt_stat));
}

static int PCA9506_pin_cfg_polar(PCA9506_deviceType device, uint8_t port, uint8_t bitpos, PCA9506_POLRTY_STATUS polarity)
{
	uint8_t io_mode = PCA9506_pinMode_get(device, port, bitpos);
	if (io_mode == OUTPUT)
	{
#if DEBUG_PCA9506 == 1
		log_error(WRONG_CONFIGURATION, "error: interrupt cfg to a pin set as output", "PCA9506.C", "PCA9506_pin_cfg_polar");
#endif
		return WRONG_CONFIGURATION;
	}
	return (PCA9506_write_regbit(device, PCA9506_polar_regs, port, bitpos, (uint8_t)polarity));
}

PCA9506_deviceType init_PCA9506(I2C_Interface *i2c_bus, uint8_t slave_adr)
{
	PCA9506_deviceType newdevice;
	newdevice.i2c_bus = i2c_bus;
	newdevice.i2c_slave_addr = slave_adr;
	newdevice.i2c_txbuf = 0;
	newdevice.i2c_rxbuf = 0;
	newdevice.write_port = PCA9506_write_port;
	newdevice.write_pin = PCA9506_write_pin;
	newdevice.read_port = PCA9506_read_port;
	newdevice.read_pin = PCA9506_read_pin;
	newdevice.pinMode_set = PCA9506_pinMode_set;
	newdevice.pinMode_get = PCA9506_pinMode_get;
	newdevice.portMode_set = PCA9506_portMode_set;
	newdevice.portMode_get = PCA9506_portMode_get;
	newdevice.pin_cfg_intrpt = PCA9506_pin_cfg_intrpt;
	newdevice.pin_cfg_polar = PCA9506_pin_cfg_polar;

	// testing area
	for (int port = 0; port < 5; port++)
	{
		newdevice.portMode_set(newdevice, port, 0x00);
		newdevice.write_port(newdevice, port, 0x00);
	}
	return newdevice;
}
