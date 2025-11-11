#include "stm32f10x.h"
#include "delay.h"

void delay_s(u32 nus)
{
	while(nus--)
	{
		delay_ms(1000);
	}
}
void delay_ms(u16 nms)
{
	while(nms--)
	{
		delay_us(1000);
	}
}

void delay_us(u32 nus)
{
	SysTick->LOAD = 72 * nus;				//
	SysTick->VAL = 0x00;					//
	SysTick->CTRL = 0x00000005;				//
	while(!(SysTick->CTRL & 0x00010000));	//
	SysTick->CTRL = 0x00000004;				//
}


