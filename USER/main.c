#include "stm32f10x.h"
#include "oled.h"
#include "stdio.h"
#include "mpu6050.h"
#include "delay.h"
#include "sys.h"
#include "pwm.h"
#include "motor.h"

short gx, gy, gz;
short ax, ay, az;

int main(void)
{

    OLED_Init(); // OLED
    //MPU_Init();  // I2C
	MyI2C_Init();   
	Motor_Init();
	PWM_Init_TIM1(72-1, 7199);
	
    OLED_ShowString(1, 1, "MPU6050 Init");


    //TIM测试
    
    OLED_ShowString(2, 1, "Motor Run");

   
    Load(300, 300); 

    while (1)
    {

        OLED_ShowNum(3,3,TIM_GetCounter(TIM1),5);
    
        delay_ms(1000);
	}
}
