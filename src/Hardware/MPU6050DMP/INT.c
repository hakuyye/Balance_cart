#include "stm32f10x.h"
#include "PID.h"
#include "OLED.h"

void Int_Init(void){
    
    // RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);

    
    //PB5  INT1
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5; 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//上拉输入
    GPIO_Init(GPIOB,&GPIO_InitStructure);

     GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource5);

    EXTI_InitTypeDef EXTI_InitStructure;
    EXTI_InitStructure.EXTI_Line = EXTI_Line5;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断触发
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;//下降沿触发
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

     //NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    // NVIC_InitTypeDef NVIC_Structure;	
	// NVIC_Structure.NVIC_IRQChannel=EXTI9_5_IRQn;//通道选择
	// NVIC_Structure.NVIC_IRQChannelCmd=ENABLE;//中断通道使能
	// NVIC_Structure.NVIC_IRQChannelPreemptionPriority=0;//抢占优先级
	// NVIC_Structure.NVIC_IRQChannelSubPriority=0;//次优先级
	// NVIC_Init(&NVIC_Structure);
    
}

void EXTI9_5_IRQHandler(void){
    if(EXTI_GetITStatus(EXTI_Line5)==SET)//当进入中断
	{
		Control();
		EXTI_ClearITPendingBit(EXTI_Line5);//中断清除
	}
}