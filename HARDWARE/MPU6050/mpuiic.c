#include "mpuiic.h"
#include "delay.h"

void MyI2C_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
   
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;     
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(I2C_PORT, &GPIO_InitStructure);
    
   
    I2C_SCL_HIGH();
    I2C_SDA_HIGH();
}

void MPU_IIC_Init(void)
{			
    GPIO_InitTypeDef GPIO_InitStructure;
    


    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
     
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;  
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(I2C_PORT, &GPIO_InitStructure);

    // 
    GPIO_SetBits(I2C_PORT, GPIO_Pin_4 | GPIO_Pin_3);
}


void I2C_Start(void)
{
    I2C_SDA_HIGH();
    I2C_SCL_HIGH();
    delay_us(5);
    I2C_SDA_LOW();
    delay_us(5);
    I2C_SCL_LOW();
    delay_us(5);
}

void I2C_Stop(void)
{
    I2C_SCL_LOW();
    I2C_SDA_LOW();
    delay_us(5);
    I2C_SCL_HIGH();
    delay_us(5);
    I2C_SDA_HIGH();
    delay_us(5);
}

// 简化的等待应答函数
uint8_t I2C_WaitAck(void)
{
    uint8_t ack;
    
    I2C_SCL_LOW();
    I2C_SDA_HIGH();  // 释放SDA�??
    delay_us(2);
    I2C_SCL_HIGH();
    delay_us(5);
    
    // 直接读取SDA状�?
    if(GPIO_ReadInputDataBit(I2C_PORT, I2C_SDA_PIN) == Bit_RESET) {
        ack = 0;  // 有应�??
    } else {
        ack = 1;  // 无应�??
    }
    
    I2C_SCL_LOW();
    delay_us(2);
    
    return ack;
}

void I2C_SendAck(void)
{
    I2C_SCL_LOW();
    I2C_SDA_LOW();
    delay_us(2);
    I2C_SCL_HIGH();
    delay_us(5);
    I2C_SCL_LOW();
}

void I2C_SendNack(void)
{
    I2C_SCL_LOW();
    I2C_SDA_HIGH();
    delay_us(2);
    I2C_SCL_HIGH();
    delay_us(5);
    I2C_SCL_LOW();
}

void I2C_SendByte(uint8_t data)
{
    uint8_t i;
    
    for (i = 0; i < 8; i++)
    {
        I2C_SCL_LOW();
        delay_us(2);
        
        if (data & 0x80) {
            I2C_SDA_HIGH();
        } else {
            I2C_SDA_LOW();
        }
        data <<= 1;
        
        delay_us(2);
        I2C_SCL_HIGH();
        delay_us(5);
        I2C_SCL_LOW();
        delay_us(2);
    }
    
    // 释放SDA，准备接收ACK
    I2C_SDA_HIGH();
}

uint8_t I2C_ReadByte(void)
{
    uint8_t i, data = 0;
    
    I2C_SDA_HIGH();  // 释放SDA，�?�从机控�??
    
    for(i = 0; i < 8; i++) {
        I2C_SCL_LOW();
        delay_us(2);
        I2C_SCL_HIGH();  // 
        delay_us(5);
        
        data <<= 1;
        if(GPIO_ReadInputDataBit(I2C_PORT, I2C_SDA_PIN) == Bit_SET) {
            data |= 0x01;
        }
        
        I2C_SCL_LOW();
        delay_us(2);
    }
    
    return data;
}

// 补全：向设�?�寄存器写入数据
uint8_t I2C_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data)
{
    uint8_t ret = 0;
    
    I2C_Start();
    
    // 发送�?��?�地址(�??)
    I2C_SendByte(dev_addr << 1);
    if(I2C_WaitAck()) {
        ret = 1;
        goto exit;
    }
    
    // 发送寄存器地址
    I2C_SendByte(reg_addr);
    if(I2C_WaitAck()) {
        ret = 1;
        goto exit;
    }
    
    // 发送数�??
    I2C_SendByte(data);
    if(I2C_WaitAck()) {
        ret = 1;
        goto exit;
    }
    
exit:
    I2C_Stop();
    return ret;
}

// 补全：从设�?�寄存器读取数据
uint8_t I2C_ReadReg(uint8_t dev_addr, uint8_t reg_addr)
{
    uint8_t data = 0xFF;
    
    // 先发送寄存器地址
    I2C_Start();
    I2C_SendByte(dev_addr << 1);  // 写地址
    if(I2C_WaitAck()) {
        goto exit;
    }
    
    I2C_SendByte(reg_addr);       // 寄存器地址
    if(I2C_WaitAck()) {
        goto exit;
    }
    
    // 重新�??动并读取数据
    I2C_Start();
    I2C_SendByte((dev_addr << 1) | 0x01);  // 读地址
    if(I2C_WaitAck()) {
        goto exit;
    }
    
    data = I2C_ReadByte();        // 读取数据
    I2C_SendNack();               // 发送NACK
    
exit:
    I2C_Stop();
    return data;
}


