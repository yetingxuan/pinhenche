#include "main.h"
#include "i2c.h"
#include "MPU6050.h"
void MPU6050_WriteReg(uint8_t RegAddress,uint8_t Data)
{
    HAL_I2C_Mem_Write(&hi2c2,0xd0,RegAddress,I2C_MEMADD_SIZE_8BIT,&Data,1,HAL_MAX_DELAY);
}
void MPU6050_ReadRegs(uint8_t RegAddress,uint8_t *Data,uint8_t Count)
{
    HAL_I2C_Mem_Read(&hi2c2,0xd0,RegAddress,I2C_MEMADD_SIZE_8BIT,Data,Count,HAL_MAX_DELAY);
}

void MPU6050_Init(void)
{
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1,0x01);
    MPU6050_WriteReg(MPU6050_PWR_MGMT_2,0x00);
    MPU6050_WriteReg(MPU6050_SMPLRT_DIV,0x07);
    MPU6050_WriteReg(MPU6050_CONFIG,0x00);
    MPU6050_WriteReg(MPU6050_GYRO_CONFIG,0x18);
    MPU6050_WriteReg(MPU6050_ACCEL_CONFIG,0x18);
}

void MPU6050_GetData(int16_t *Accx,int16_t *Accy,int16_t *Accz,int16_t *Gyrox,int16_t *Gyroy,int16_t *Gyroz)
{
    uint8_t Data[14];
    MPU6050_ReadRegs(MPU6050_ACCEL_XOUT_H,Data,14);
    *Accx=Data[0]<<8|Data[1];
    *Accy=Data[2]<<8|Data[3];
    *Accz=Data[4]<<8|Data[5];
    *Gyrox=Data[8]<<8|Data[9];
    *Gyroy=Data[10]<<8|Data[11];
    *Gyroz=Data[12]<<8|Data[13];
}
