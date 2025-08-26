#include "sys.h" 

/*
  ============================================================================================================================
    NVIC_PriorityGroup   | NVIC_IRQChannelPreemptionPriority | NVIC_IRQChannelSubPriority  | Description
  ============================================================================================================================
   NVIC_PriorityGroup_0  |                0                  |            0-15             |   0 bits for pre-emption priority
                         |                                   |                             |   4 bits for subpriority
  ----------------------------------------------------------------------------------------------------------------------------
   NVIC_PriorityGroup_1  |                0-1                |            0-7              |   1 bits for pre-emption priority
                         |                                   |                             |   3 bits for subpriority
  ----------------------------------------------------------------------------------------------------------------------------    
   NVIC_PriorityGroup_2  |                0-3                |            0-3              |   2 bits for pre-emption priority
                         |                                   |                             |   2 bits for subpriority
  ----------------------------------------------------------------------------------------------------------------------------    
   NVIC_PriorityGroup_3  |                0-7                |            0-1              |   3 bits for pre-emption priority
                         |                                   |                             |   1 bits for subpriority
  ----------------------------------------------------------------------------------------------------------------------------    
   NVIC_PriorityGroup_4  |                0-15               |            0                |   4 bits for pre-emption priority
                         |                                   |                             |   0 bits for subpriority                       
  ============================================================================================================================
*/

void NVIC_Config(void){


  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//配置NVIC中断优先级分组为2位，即最高优先级为4，最低优先级为0
   NVIC_InitTypeDef NVIC_Structure;	

    //定时器中断优先级
	NVIC_Structure.NVIC_IRQChannel=SysTick_IRQn;//通道选择
	NVIC_Structure.NVIC_IRQChannelCmd=ENABLE;//中断通道使能
	NVIC_Structure.NVIC_IRQChannelPreemptionPriority=1;//抢占优先级
	NVIC_Structure.NVIC_IRQChannelSubPriority=1;//次优先级
	NVIC_Init(&NVIC_Structure);

   //MPU6050中断优先级
	NVIC_Structure.NVIC_IRQChannel=EXTI9_5_IRQn;//通道选择
	NVIC_Structure.NVIC_IRQChannelCmd=ENABLE;//中断通道使能
	NVIC_Structure.NVIC_IRQChannelPreemptionPriority=1;//抢占优先级
	NVIC_Structure.NVIC_IRQChannelSubPriority=1;//次优先级
	NVIC_Init(&NVIC_Structure);

//超声波

	NVIC_Structure.NVIC_IRQChannel=EXTI2_IRQn;
	NVIC_Structure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Structure.NVIC_IRQChannelPreemptionPriority=1;
	NVIC_Structure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&NVIC_Structure);

  //串口通信
	NVIC_Structure.NVIC_IRQChannel=USART3_IRQn;
	NVIC_Structure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Structure.NVIC_IRQChannelPreemptionPriority=1;
	NVIC_Structure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&NVIC_Structure);
}

