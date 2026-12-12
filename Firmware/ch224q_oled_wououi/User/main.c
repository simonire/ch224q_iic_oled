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
#include "WouoUI.h"
#include "WouoUI_port.h"

void board_initial(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    SystemCoreClockUpdate();
    Delay_Init();
    USART_Printf_Init(921600);
    printf("CH224Q WouoUI: %lu MHz\r\n", (unsigned long)(SystemCoreClock/1000000));
}

int main(void)
{
    board_initial();
    WouoUI_Init();
    while(1) WouoUI_Process(WouoUI_PortMillis());
}
