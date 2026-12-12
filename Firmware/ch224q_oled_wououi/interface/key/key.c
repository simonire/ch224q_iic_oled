#include "debug.h"
#include "key.h"
#include "pd_induce.h"


volatile uint8_t Req_Cnt = 0;
volatile uint8_t fReq;


void key_initial(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    EXTI_InitTypeDef EXTI_InitStructure = {0};
    NVIC_InitTypeDef NVIC_InitStructure = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin = KEYKick_PIN | KEYL_PIN | KEYR_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* GPIOA ----> EXTI_Line5 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource5);
    EXTI_InitStructure.EXTI_Line = KEYKick_EXTI;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* GPIOA ----> EXTI_Line6 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource6);
    EXTI_InitStructure.EXTI_Line = KEYKL_EXTI;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* GPIOA ----> EXTI_Line7 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource7);
    EXTI_InitStructure.EXTI_Line = KEYR_EXTI;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);



    NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}







void EXTI9_5_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void EXTI9_5_IRQHandler(void)
{

    if(EXTI_GetITStatus(KEYKick_EXTI) != RESET)
    {
        
        Delay_Ms(10);   
        if( GPIO_ReadInputDataBit(KEYKick_PORT, KEYKick_PIN) == Bit_RESET )
        {     
            
            printf("Run #.\r\n");   
            fReq = 1;
        }

        EXTI_ClearITPendingBit(KEYKick_EXTI);     /* Clear Flag */
    }

    if(EXTI_GetITStatus(KEYKL_EXTI) != RESET)
    {
        
        Delay_Ms(10); 
        if( GPIO_ReadInputDataBit(KEYL_PORT, KEYL_PIN) == Bit_RESET )
        {    
            
            ( !Req_Cnt )?( Req_Cnt = NDO_NUM ):( Req_Cnt--);
           
            printf("Req ¡û.%dV.\r\n",checkVoltReq(Req_Cnt));
        }


        EXTI_ClearITPendingBit(KEYKL_EXTI);     /* Clear Flag */
    }

    if(EXTI_GetITStatus(KEYR_EXTI) != RESET)
    {
        
        Delay_Ms(10); 
        if( GPIO_ReadInputDataBit(KEYR_PORT, KEYR_PIN) == Bit_RESET )
        {    
            
            ( Req_Cnt >= NDO_NUM )?( Req_Cnt = 0 ):( Req_Cnt++ );


            printf("Req ¡ú.%dV.\r\n",checkVoltReq(Req_Cnt));    
        }

        EXTI_ClearITPendingBit(KEYR_EXTI);     /* Clear Flag */
    }
}