#include "mpu6050.h"
#include "delay.h"

// 初始化MPU6050
void MPU_Init(void)
{ 
    MyI2C_Init(); // 使用 MyI2C 的初始化
    
    // 复位MPU6050
    MPU_Write_Byte(MPU_PWR_MGMT1_REG, 0x80);
    delay_ms(100);
    
    // 唤醒MPU6050
    MPU_Write_Byte(MPU_PWR_MGMT1_REG, 0x00);
    
    // 设置传感器量程
    MPU_Write_Byte(MPU_GYRO_CFG_REG, 0x18);     // 陀螺仪±2000dps
    MPU_Write_Byte(MPU_ACCEL_CFG_REG, 0x00);    // 加速度计±2g
    
    // 设置采样率
    MPU_Write_Byte(MPU_SAMPLE_RATE_REG, 0x07);  // 1KHz/(7+1)=125Hz
    
    // 设置数字低通滤波器
    MPU_Write_Byte(MPU_CFG_REG, 0x06);          // 5Hz
    
    // 关闭中断、FIFO等
    MPU_Write_Byte(MPU_INT_EN_REG, 0x00);
    MPU_Write_Byte(MPU_USER_CTRL_REG, 0x00);
    MPU_Write_Byte(MPU_FIFO_EN_REG, 0x00);
    
    // 设置中断引脚
    MPU_Write_Byte(MPU_INTBP_CFG_REG, 0x80);    // INT引脚低电平有效
    
    // 设置时钟源
    MPU_Write_Byte(MPU_PWR_MGMT1_REG, 0x01);    // PLL X轴为参考
    MPU_Write_Byte(MPU_PWR_MGMT2_REG, 0x00);    // 加速度与陀螺仪都工作
}

// IIC连续写
uint8_t MPU_Write_Len(uint8_t addr, uint8_t reg, uint8_t len, uint8_t *buf)
{
    I2C_Start();  // 使用 I2C_Start 而不是 MPU_IIC_Start
    
    // 发送设备地址+写命令
    I2C_SendByte((addr << 1) | 0);  // 使用 I2C_SendByte
    if(I2C_WaitAck()) {             // 使用 I2C_WaitAck
        I2C_Stop();                 // 使用 I2C_Stop
        return 1;
    }
    
    // 发送寄存器地址
    I2C_SendByte(reg);
    if(I2C_WaitAck()) {
        I2C_Stop();
        return 1;
    }
    
    // 发送数据
    for(uint8_t i = 0; i < len; i++) {
        I2C_SendByte(buf[i]);
        if(I2C_WaitAck()) {
            I2C_Stop();
            return 1;
        }
    }
    
    I2C_Stop();
    return 0;
}

// IIC连续读
uint8_t MPU_Read_Len(uint8_t addr, uint8_t reg, uint8_t len, uint8_t *buf)
{
    I2C_Start();
    
    // 发送设备地址+写命令
    I2C_SendByte((addr << 1) | 0);
    if(I2C_WaitAck()) {
        I2C_Stop();
        return 1;
    }
    
    // 发送寄存器地址
    I2C_SendByte(reg);
    if(I2C_WaitAck()) {
        I2C_Stop();
        return 1;
    }
    
    // 重新启动
    I2C_Start();
    
    // 发送设备地址+读命令
    I2C_SendByte((addr << 1) | 1);
    if(I2C_WaitAck()) {
        I2C_Stop();
        return 1;
    }
    
    // 读取数据
    for(uint8_t i = 0; i < len; i++) {
        if(i == len - 1) {
            // 最后一个字节，发送NACK
            buf[i] = I2C_ReadByte();  // 使用 I2C_ReadByte
            I2C_SendNack();           // 使用 I2C_SendNack
        } else {
            // 其他字节，发送ACK
            buf[i] = I2C_ReadByte();
            I2C_SendAck();            // 使用 I2C_SendAck
        }
    }
    
    I2C_Stop();
    return 0;
}

// IIC写一个字节
uint8_t MPU_Write_Byte(uint8_t reg, uint8_t data)
{
    return I2C_WriteReg(MPU_ADDR, reg, data);  // 使用 I2C_WriteReg
}

// IIC读一个字节
uint8_t MPU_Read_Byte(uint8_t reg)
{
    return I2C_ReadReg(MPU_ADDR, reg);  // 使用 I2C_ReadReg
}

// 得到温度值
short MPU_Get_Temperature(void)
{
    uint8_t buf[2];
    short raw;
    float temp;
    
    MPU_Read_Len(MPU_ADDR, MPU_TEMP_OUTH_REG, 2, buf);
    
    raw = ((uint16_t)buf[0] << 8) | buf[1];
    temp = 36.53 + ((double)raw) / 340.0;
    
    return (short)(temp * 100); // 返回扩大100倍的温度值
}

// 得到陀螺仪值(原始值)
uint8_t MPU_Get_Gyroscope(short *gx, short *gy, short *gz)
{
    uint8_t buf[6], res;
    
    res = MPU_Read_Len(MPU_ADDR, MPU_GYRO_XOUTH_REG, 6, buf);
    if(res == 0) {
        *gx = ((int16_t)((uint16_t)buf[0] << 8) | buf[1]);
        *gy = ((int16_t)((uint16_t)buf[2] << 8) | buf[3]);
        *gz = ((int16_t)((uint16_t)buf[4] << 8) | buf[5]);
    }
    
    return res;
}

// 得到加速度值(原始值)
uint8_t MPU_Get_Accelerometer(short *ax, short *ay, short *az)
{
    uint8_t buf[6], res;
    
    res = MPU_Read_Len(MPU_ADDR, MPU_ACCEL_XOUTH_REG, 6, buf);
    if(res == 0) {
        *ax = ((int16_t)((uint16_t)buf[0] << 8) | buf[1]);
        *ay = ((int16_t)((uint16_t)buf[2] << 8) | buf[3]);
        *az = ((int16_t)((uint16_t)buf[4] << 8) | buf[5]);
    }
    
    return res;
}
