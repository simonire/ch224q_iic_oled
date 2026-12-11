/********************************** (C) COPYRIGHT *******************************
* File Name          : main.c
* Author             : WCH
* Version            : V1.0.0
* Date               : 2021/06/06
* Description        : Main program body.
*********************************************************************************
* Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/

/*
	PA5		-	_Kick
	PA6		-	_KEY	R
	PA7		-	_KEY	L	

	PB15	-	224_CFG1
	PC8		-	224_CFG2(SCL)
	PA8		-	224_CFG3(SDA)	

	PB10	-	OLED_SCL
	PB11	-	OLED_SDA

	PC2		-	CH_TXD7
	PC3		-	CH_RXD7
*/

#include "debug.h"
#include "key.h"

/* Global typedef */



/* Global define */
// #include "pd_induce.h"
/* Global Variable */
#include "OLED.h"
// 包含OLED_UI.h头文件
#include "OLED_UI.h"
// 包含例程菜单数据头文件
#include "OLED_UI_MenuData.h"
#include "OLED_UI_MainMenuBoard.h"


void board_initial(void)
{
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	SystemCoreClockUpdate();
	Delay_Init();
	USART_Printf_Init(921600);
	
	printf("CH224A/Q example with CH32V305 :%dMHz!\r\n", SystemCoreClock/1000000);
}

// int main(void)
// {

// 	board_initial();

// 	key_initial();

// 	CH224_initial();


// 	Delay_Ms(500);
// 	IIC_ReadFlag();
// 	IIC_ReadMaxCurr();
// 	IIC_ReadSrcCap();

// 	printf("Now Req:%d\r\n", Req_Cnt);
	
// 	while(1)
//     {
		

// 	   	if(fReq)
// 		{
// 			fReq = 0;
//         	// printf("Run %d\r\n", Req_Cnt);
// 			#ifdef __PD_CONTROL_IO
// 				IO_Change_Volt( Req_Cnt );
// 			#endif	

// 			#ifdef __PD_CONTROL_IIC
// 				IIC_WriteVolt(Req_Cnt);
// 			#endif
// 		}



// 	}
// }


int main(){

    board_initial();

// 1
	// OLED_Init();

    // while(1) {
    //     // 清除屏幕
    //     OLED_Clear();
    //     // 使用可以显示中英文混合字符串的函数，中文使用12X12的字体，英文使用7X12的字体
    //     OLED_PrintfMix(0, 0,OLED_12X12_FULL,OLED_7X12_HALF,"你好666,H66I.");
    //     OLED_PrintfMix(0, 30,OLED_12X12_FULL,OLED_7X12_HALF,"你好66,H66I.");
    //     OLED_PrintfMix(0, 60,OLED_12X12_FULL,OLED_7X12_HALF,"你好66,H66I.");
    //     // 将显存数组的内容刷新到屏幕上
    //     OLED_Update();
    // }

// 2
    // OLED_UI_Init(&MainMenuPage);
    // while(1) 
	// {
    //     //OLED_UI的主循环函数
    //     OLED_UI_MainLoop();
    //     OLED_UI_InterruptHandler();
    // }

// 3
    OLED_UI_Init(&UserMainMenuPage);
    while(1) 
	{
        //OLED_UI的主循环函数
        OLED_UI_MainLoop();
    }

}

__attribute__((interrupt("WCH-Interrupt-fast"))) void TIM6_IRQHandler( void );
void TIM6_IRQHandler( void )
{
    OLED_UI_InterruptHandler();
    /* clear status */
    TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
    

}