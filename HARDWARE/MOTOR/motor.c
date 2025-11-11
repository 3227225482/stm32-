#include "motor.h"



/*电机初始化函数*/
void Motor_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//开启时钟
	
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;//初始化GPIO--PB12、PB13、PB14、PB15为推挽输出
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_12 |GPIO_Pin_13 |GPIO_Pin_14 |GPIO_Pin_15;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);	
}

/*限幅函数*/
void Limit(int *motoA,int *motoB)
{
	if(*motoA>7200)*motoA=7200;
	if(*motoA<-7200)*motoA=-7200;
	
	if(*motoB>7200)*motoB=7200;
	if(*motoB<-7200)*motoB=-7200;
}

//延时函数
void Delay_ms(uint32_t ms)
{
    volatile uint32_t i,j;
    for(i=0; i<ms; i++)
        for(j=0;j<8000;j++);
}



/*绝对值函数*/
int GFP_abs(int p)
{
	int q;
	q=p>0?p:(-p);
	return q;
}

/*赋值函数*/
/*入口参数：PID运算完成后的最终PWM值*/
void Load(int moto1, int moto2) // moto1=-200：反转200个脉冲  
{  
    int pwm1 = GFP_abs(moto1);
    int pwm2 = GFP_abs(moto2);

    if(pwm1 > 7199) pwm1 = 7199;
    if(pwm2 > 7199) pwm2 = 7199;
    // 电机A控制 (对应B13, B12引脚，PWM通道4)  
    if(moto1 > 0)   
    {  
        Bin1 = 1;  // B13  
        Bin2 = 0;  // B12  
    }  
    else  
    {  
        Bin1 = 0;  
        Bin2 = 1;  
    }  
		Delay_ms(1); // 延时1ms
    TIM_SetCompare4(TIM1,  GFP_abs(moto1));  // PWM 通道4  


    // 电机B控制 (对应B14, B15引脚，PWM通道1)  
    if(moto2 > 0)   
    {  
        Ain1 = 1;  // B14  
        Ain2 = 0;  // B15  
    }  
    else  
    {  
        Ain1 = 0;  
        Ain2 = 1;  
    }  
		Delay_ms(1); // 延时1ms
    TIM_SetCompare1(TIM1, GFP_abs(moto2));  // PWM 通道1  
}  





char PWM_Zero=0,stop=0;
void Stop(float *Med_Jiaodu,float *Jiaodu)
{
	if(GFP_abs(*Jiaodu-*Med_Jiaodu)>60)
	{
		Load(PWM_Zero,PWM_Zero);
		stop=1;
	}
}
