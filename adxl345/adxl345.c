#include "adxl345.h"

uint8_t myDatas[6] = {0};
int16_t x = 0, y = 0, z = 0;
float xg = 0.0f, yg = 0.0f, zg = 0.0f;

void ADXL345_ScanAdress(void)
{
	for (uint16_t i = 0; i <= 255; i++)
	{
		if (HAL_I2C_IsDeviceReady(ADXL345_I2C, i, 1, 10) == HAL_OK)
			break;
	}
}

void ADXL345_Init(void)
{
	ADXL345_Read(DEVID_ID, 1);
	if (myDatas[0] != ADXL345_DEVID_VAL)
	{
		return;
	}
	ADXL345_Write(POWER_CTL, 0x00);      // Standby / reset
	ADXL345_Write(POWER_CTL, 0x08);      // Measure bit SET
	ADXL345_Write(DATA_FORMAT, 0x01);    // Range +-4g (7.8 mg/LSB)
}

void ADXL345_Write(uint8_t rRegister, uint8_t value)
{
	uint8_t data[2] = { rRegister, value };
	HAL_I2C_Master_Transmit(ADXL345_I2C, ADXL345_ADDRESS, data, 2, 100);
}

void ADXL345_Read(uint8_t rRegister, uint8_t numberOfBytes)
{
	if (numberOfBytes == 0 || numberOfBytes > sizeof(myDatas))
	{
		return;
	}
	HAL_I2C_Mem_Read(ADXL345_I2C, ADXL345_ADDRESS, rRegister, 1, myDatas, numberOfBytes, 100);
}

void ADXL345_AccelRead(void)
{
	ADXL345_Read(DATAX0, 6);

	x = (int16_t)(((uint16_t)myDatas[1] << 8) | myDatas[0]);
	y = (int16_t)(((uint16_t)myDatas[3] << 8) | myDatas[2]);
	z = (int16_t)(((uint16_t)myDatas[5] << 8) | myDatas[4]);

	xg = (float)x * 0.0078f;
	yg = (float)y * 0.0078f;
	zg = (float)z * 0.0078f;
}
