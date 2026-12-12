#ifndef __OLED_DRIVER_H
#define __OLED_DRIVER_H



#include "debug.h"
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdbool.h>

#define OLED_IIC_ADDR       0x7A
#define OLED_I2C_MODE       1   //0-soft 1-hard
#define OLED_CH_MODE        1   //0-CH5yx(y=789)    1=CH32

#if(OLED_CH_MODE == 1)

    #define OLED_GPIO_RCC_Periph	RCC_APB2Periph_GPIOB//定义硬件I2C 引脚时钟
    #define OLED_IIC_GPIO			GPIOB//定义硬件I2C 引脚
    #define OLED_SCL				GPIO_Pin_10//定义I2C_SCL 引脚
    #define OLED_SDA				GPIO_Pin_11//定义I2C_SDA 引脚
#endif

//	oled初始化函数
void OLED_Init(void);
// 设置颜色模式
void OLED_SetColorMode(bool colormode);
//	oled全局刷新函数
void OLED_Update(void);
//	oled局部刷新函数
void OLED_UpdateArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);

void OLED_Update_EN(void);
// OLED 设置亮度函数
void OLED_Brightness(int16_t Brightness);
#endif







