#include "stm32f10x.h"
#include "Delay.h"

uint16_t distance,count;


void Init_Senser(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);//AFIO作用：1.中断引脚选择 2.复用功能引脚重映射
	
	
	GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN_FLOATING;
    GPIO_InitStruct.GPIO_Pin=GPIO_Pin_2;//外部中断
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Pin=GPIO_Pin_3;
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource2);//指定要配置的外部中断线（PB0就通过AFIO进入EXIT线路了）

	
	//配置中断
	EXTI_InitTypeDef EXIT_Structure;
	EXIT_Structure.EXTI_Line=EXTI_Line2;
	EXIT_Structure.EXTI_LineCmd=ENABLE;
	EXIT_Structure.EXTI_Mode=EXTI_Mode_Interrupt;//模式
	EXIT_Structure.EXTI_Trigger=EXTI_Trigger_Rising_Falling;//触发方式
	EXTI_Init(&EXIT_Structure);
	
	//在misc.h中
	
	
	
	
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
    //RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE); 

    TIM_InternalClockConfig(TIM3);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_Period=65536-1;
    TIM_TimeBaseInitStruct.TIM_Prescaler=72-1;
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;
    TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
}

void getDistance(void)
{

    GPIO_SetBits(GPIOA,GPIO_Pin_3);
    delay_us(20);
    GPIO_ResetBits(GPIOA,GPIO_Pin_3);//开始接收数据
    
}

void EXTI2_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line2)==SET)
    {
        
        if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2)==1)
        {//计数寄存器清零，开始计时
           
        TIM_GetCounter(TIM3);
            TIM_SetCounter(TIM3,0);
            TIM_Cmd(TIM3,ENABLE);
        }
        else if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2)==0)
        {//计数结束，停止计时
            TIM_Cmd(TIM3,DISABLE);
            count=TIM_GetCounter(TIM3);
            distance=(uint16_t)(count*0.034/2);//cm

        }
    }

     EXTI_ClearITPendingBit(EXTI_Line2); 
}