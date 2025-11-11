#include "pwm.h"


// //定时器1 PWM初始化 作为驱动两个电机的PWM波输出      PWMA  PA8通道1  PWMB PA11 通道4
// void PWM_Init_TIM1(u16 Psc,u16 Per)
// {

//     TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
//     TIM_OCInitTypeDef  TIM_OCInitStructure;
//     GPIO_InitTypeDef GPIO_InitStructure;
    
//     /* 1. 开启时钟 */
//     RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1 | RCC_APB2Periph_GPIOA, ENABLE);
    
//     /* 2. 配置GPIO */
//     GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_11; // TIM1 CH1-CH4
//     GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;      // 复用推挽输出
//     GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//     GPIO_Init(GPIOA, &GPIO_InitStructure);
    
//     /* 3. 时基单元配置 */
// 	TIM_TimeBaseStructInit(&TIM_TimeBaseStructure);  //先初始化结构体，防止个别参数未配置
//     TIM_TimeBaseStructure.TIM_Period = Per;              // ARR
//     TIM_TimeBaseStructure.TIM_Prescaler = Psc;            // PSC
//     TIM_TimeBaseStructure.TIM_ClockDivision = 0;
//     TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
//     TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
//     TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);
    
//     /* 4. 输出比较配置 */
//     TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;    // PWM模式1
//     TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; // 输出使能
//     TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable; // 互补输出使能
//     TIM_OCInitStructure.TIM_Pulse = 7200;                 // 占空比设置
//     TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
//     TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;
//     TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Set;
//     TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCNIdleState_Reset;
    
//     /* 5. 初始化各个通道 */
//     TIM_OC1Init(TIM1, &TIM_OCInitStructure);

//     TIM_OC4Init(TIM1, &TIM_OCInitStructure);
    
//     /* 6. 使能预装载寄存器 */
//     TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);

//     TIM_OC4PreloadConfig(TIM1, TIM_OCPreload_Enable);
    
//     /* 7. 使能定时器 */
//     TIM_Cmd(TIM1, ENABLE);
    
// 	//高级定时器-MOE主输出使能
//  	TIM_CtrlPWMOutputs(TIM1, ENABLE);


// 	// GPIO_InitTypeDef GPIO_InitStruct;
// 	// RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//开启时钟
// 	// GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;//初始化GPIO--PB12、PB13、PB14、PB15为推挽输出
// 	// GPIO_InitStruct.GPIO_Pin=GPIO_Pin_12 |GPIO_Pin_13 |GPIO_Pin_14 |GPIO_Pin_15;
// 	// GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
// 	// GPIO_Init(GPIOB,&GPIO_InitStruct);	
// 	// /* 电机运转测试 */
//     // // 电机A正转
//     // GPIO_WriteBit(GPIOB,GPIO_Pin_12,Bit_SET);   // AIN1 = 1
//     // GPIO_WriteBit(GPIOB,GPIO_Pin_13,Bit_RESET); // AIN2 = 0
//     // // 电机B正转  
//     // GPIO_WriteBit(GPIOB,GPIO_Pin_14,Bit_SET);   // BIN1 = 1
//     // GPIO_WriteBit(GPIOB,GPIO_Pin_15,Bit_RESET); // BIN2 = 0
// 	// TIM_SetCompare1(TIM1,5000);
//  	// TIM_SetCompare4(TIM1,5000);


// }





void PWM_Init_TIM1(u16 Psc,u16 Per)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_OCInitTypeDef TIM_OCInitStruct;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_TIM1 | RCC_APB2Periph_AFIO,ENABLE);//开启时钟
	
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;//初始化GPIO--PA8、PA11为复用推挽输出
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_8 |GPIO_Pin_11;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);//初始化定时器。
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_Period=Per;
	TIM_TimeBaseInitStruct.TIM_Prescaler=Psc;
	TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitStruct);/*【2】*///TIM2
	
	TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;//初始化输出比较
	TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;
	TIM_OCInitStruct.TIM_Pulse=0;
	TIM_OC1Init(TIM1,&TIM_OCInitStruct);
	TIM_OC4Init(TIM1,&TIM_OCInitStruct);
	
	TIM_CtrlPWMOutputs(TIM1,ENABLE);//高级定时器专属--MOE主输出使能
	
	TIM_OC1PreloadConfig(TIM1,TIM_OCPreload_Enable);/*【3】*///ENABLE//OC1预装载寄存器使能
	TIM_OC4PreloadConfig(TIM1,TIM_OCPreload_Enable);//ENABLE//OC4预装载寄存器使能
	TIM_ARRPreloadConfig(TIM1,ENABLE);//TIM1在ARR上预装载寄存器使能
	
	TIM_Cmd(TIM1,ENABLE);//开定时器。
}


