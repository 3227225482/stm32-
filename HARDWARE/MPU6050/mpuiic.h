#ifndef __MYI2C_H
#define __MYI2C_H
#include "stm32f10x.h" 


// 
#define I2C_PORT    GPIOB
#define I2C_SCL_PIN GPIO_Pin_4
#define I2C_SDA_PIN GPIO_Pin_3

//
#define I2C_SCL_HIGH()  GPIO_SetBits(I2C_PORT, I2C_SCL_PIN)
#define I2C_SCL_LOW()   GPIO_ResetBits(I2C_PORT, I2C_SCL_PIN)
#define I2C_SDA_HIGH()  GPIO_SetBits(I2C_PORT, I2C_SDA_PIN)
#define I2C_SDA_LOW()   GPIO_ResetBits(I2C_PORT, I2C_SDA_PIN)


void MyI2C_Init(void);
void MPU_IIC_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_SendAck(void);
void I2C_SendNack(void);
uint8_t I2C_WaitAck(void);
void I2C_SendByte(uint8_t data);
uint8_t I2C_ReadByte(void);
uint8_t I2C_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data);  
uint8_t I2C_ReadReg(uint8_t dev_addr, uint8_t reg_addr);                 


#endif
