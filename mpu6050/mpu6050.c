#include "mpu6050.h"

uint8_t Data = 0;

int16_t RAWgyroX = 0;
int16_t RAWgyroY = 0;
int16_t RAWgyroZ = 0;

int16_t RAWaccelX = 0;
int16_t RAWaccelY = 0;
int16_t RAWaccelZ = 0;

float Ax = 0.0f, Ay = 0.0f, Az = 0.0f;
float Gx = 0.0f, Gy = 0.0f, Gz = 0.0f;
float Temperature = 0.0f;

static float gyro_lsb_per_dps = 131.0f;
static float accel_lsb_per_g = 16384.0f;

void MPU6050_ScanAdress(void)
{
	for (uint16_t i = 0; i <= 255; i++)
	{
		if (HAL_I2C_IsDeviceReady(MPU6050_I2C, i, 1, 10) == HAL_OK)
			break;
	}
}

void MPU6050_Init(void)
{
	uint8_t Check = 0;
	HAL_I2C_Mem_Read(MPU6050_I2C, MPU6050_ADRESS, MPU_REG_WHO_AM_I, 1, &Check, 1, 100);

	if (Check == 0x68)
	{
		MPU6050_PowerOn();
		MPU6050_Sampling();
		MPU6050_GyroScale(FS_250);
		MPU6050_AccelScale(AFS_2G);
	}
}

void MPU6050_PowerOn(void)
{
	Data = 0x00;
	HAL_I2C_Mem_Write(MPU6050_I2C, MPU6050_ADRESS, MPU_REG_PWR_MGMT_1, 1, &Data, 1, 100);
}

void MPU6050_Sampling(void)
{
	Data = 0x07;
	HAL_I2C_Mem_Write(MPU6050_I2C, MPU6050_ADRESS, MPU_REG_SMPLRT_DIV, 1, &Data, 1, 100);
}

void MPU6050_GyroScale(fs_sel scale)
{
	Data = (uint8_t)(scale << 3);
	HAL_I2C_Mem_Write(MPU6050_I2C, MPU6050_ADRESS, MPU_REG_GYRO_CONFIG, 1, &Data, 1, 100);

	switch (scale)
	{
		case FS_250:  gyro_lsb_per_dps = 131.0f; break;
		case FS_500:  gyro_lsb_per_dps = 65.5f;  break;
		case FS_1000: gyro_lsb_per_dps = 32.8f;  break;
		case FS_2000: gyro_lsb_per_dps = 16.4f;  break;
		default:      gyro_lsb_per_dps = 131.0f; break;
	}
}

void MPU6050_AccelScale(afs_sel scale)
{
	Data = (uint8_t)(scale << 3);
	HAL_I2C_Mem_Write(MPU6050_I2C, MPU6050_ADRESS, MPU_REG_ACCEL_CONFIG, 1, &Data, 1, 100);

	switch (scale)
	{
		case AFS_2G:  accel_lsb_per_g = 16384.0f; break;
		case AFS_4G:  accel_lsb_per_g = 8192.0f;  break;
		case AFS_8G:  accel_lsb_per_g = 4096.0f;  break;
		case AFS_16G: accel_lsb_per_g = 2048.0f;  break;
		default:      accel_lsb_per_g = 16384.0f; break;
	}
}

void MPU6050_GyroRead(void)
{
	uint8_t gyroData[6] = {0};
	if (HAL_I2C_Mem_Read(MPU6050_I2C, MPU6050_ADRESS, MPU_REG_GYRO_XOUT_H, 1, gyroData, 6, 100) != HAL_OK)
	{
		return;
	}

	RAWgyroX = (int16_t)(((uint16_t)gyroData[0] << 8) | gyroData[1]);
	RAWgyroY = (int16_t)(((uint16_t)gyroData[2] << 8) | gyroData[3]);
	RAWgyroZ = (int16_t)(((uint16_t)gyroData[4] << 8) | gyroData[5]);

	Gx = (float)RAWgyroX / gyro_lsb_per_dps;
	Gy = (float)RAWgyroY / gyro_lsb_per_dps;
	Gz = (float)RAWgyroZ / gyro_lsb_per_dps;
}

void MPU6050_AccelRead(void)
{
	uint8_t accelData[6] = {0};
	if (HAL_I2C_Mem_Read(MPU6050_I2C, MPU6050_ADRESS, MPU_REG_ACCEL_XOUT_H, 1, accelData, 6, 100) != HAL_OK)
	{
		return;
	}

	RAWaccelX = (int16_t)(((uint16_t)accelData[0] << 8) | accelData[1]);
	RAWaccelY = (int16_t)(((uint16_t)accelData[2] << 8) | accelData[3]);
	RAWaccelZ = (int16_t)(((uint16_t)accelData[4] << 8) | accelData[5]);

	Ax = (float)RAWaccelX / accel_lsb_per_g;
	Ay = (float)RAWaccelY / accel_lsb_per_g;
	Az = (float)RAWaccelZ / accel_lsb_per_g;
}

float MPU6050_TempRead(void)
{
	uint8_t tempData[2] = {0};
	if (HAL_I2C_Mem_Read(MPU6050_I2C, MPU6050_ADRESS, MPU_REG_ACCEL_TEMP_OUT_H, 1, tempData, 2, 100) != HAL_OK)
	{
		return Temperature;
	}

	int16_t rawTemp = (int16_t)(((uint16_t)tempData[0] << 8) | tempData[1]);
	Temperature = ((float)rawTemp / 340.0f) + 36.53f;
	return Temperature;
}
