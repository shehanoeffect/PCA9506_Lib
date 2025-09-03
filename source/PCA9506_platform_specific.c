/******************************************************************************
 * @file        PCA9506_platform_specific.c
 * @brief       host platform definitions
 *
 * @author      Shehan Sooriyaarachchi
 * @date        05-MAR-2025
 * @version     V1.0
 *
 * @details     host platform definition for PCA9506

 ******************************************************************************/

#include "PCA9506_platform_specific.h"

#if PLATFORM == STM32
#include "stm32f4xx_hal.h"

static int i2c_init(void *drvr)
{
	I2C_HandleTypeDef *hi2c = (I2C_HandleTypeDef *)(drvr);
	return (HAL_I2C_Init(hi2c) == HAL_OK) ? 0 : -1;
}

static int i2c_master_transmit(void *drvr, uint8_t slave_addr, uint8_t *txdata)
{
	I2C_HandleTypeDef *hi2c = (I2C_HandleTypeDef *)(drvr);
	return (HAL_I2C_Master_Transmit(hi2c, slave_addr << 1, txdata, sizeof(*txdata), I2C_TIMEOUT) == HAL_OK) ? 0 : -1;
}

static int i2c_master_receive(void *drvr, uint8_t slave_addr, uint8_t *rxdata)
{
	I2C_HandleTypeDef *hi2c = (I2C_HandleTypeDef *)(drvr);
	return (HAL_I2C_Master_Receive(hi2c, slave_addr << 1, rxdata, sizeof(*rxdata), I2C_TIMEOUT) == HAL_OK) ? 0 : -1;
}

static int i2c_mem_write(void *drvr, uint8_t slave_addr, uint8_t mem_addr, uint8_t *txdata)
{
	I2C_HandleTypeDef *hi2c = (I2C_HandleTypeDef *)(drvr);
	return (HAL_I2C_Mem_Write(hi2c, slave_addr << 1, mem_addr, sizeof(mem_addr), txdata, sizeof(*txdata), I2C_TIMEOUT) == HAL_OK) ? 0 : -1;
}

static int i2c_mem_read(void *drvr, uint8_t slave_addr, uint8_t mem_addr, uint8_t *rxdata)
{
	I2C_HandleTypeDef *hi2c = (I2C_HandleTypeDef *)(drvr);
	return (HAL_I2C_Mem_Read(hi2c, slave_addr << 1, mem_addr, sizeof(mem_addr), rxdata, sizeof(*rxdata), I2C_TIMEOUT) == HAL_OK) ? 0 : -1;
}

static int i2c_deInit(void *drvr)
{
	I2C_HandleTypeDef *hi2c = (I2C_HandleTypeDef *)(drvr);
	return (HAL_I2C_DeInit(hi2c) == HAL_OK) ? 0 : -1;
}

#endif

I2C_Interface create_i2c(void *drvr)
{
#if PLATFORM == STM32
	I2C_HandleTypeDef *driver = (I2C_HandleTypeDef *)drvr;
#endif
	if (driver == NULL)
	{
		return (I2C_Interface){0};
	}
	I2C_Interface i2c = {
		.driver = driver,
		.init = i2c_init,
		.master_transmit = i2c_master_transmit,
		.master_receive = i2c_master_receive,
		.mem_write = i2c_mem_write,
		.mem_read = i2c_mem_read,
		.deInit = i2c_deInit};
	return i2c;
}
