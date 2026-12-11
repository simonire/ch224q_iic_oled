#ifndef __OLED_UI_DRIVER_H
#define __OLED_UI_DRIVER_H
/*【如果您需要移植此项目，则需要更改以下函数的实现方式。】 */
#include "debug.h"


/* KEY按键 */

// #define KEY_PORT   GPIOA
// //  ↑
// #define KEY1_PIN    GPIO_Pin_4

// //  ↓
// #define KEY2_PIN    GPIO_Pin_6

// //  #
// #define KEY3_PIN    GPIO_Pin_1

// //  *
// #define KEY4_PIN    GPIO_Pin_3


// //获取确认，取消，上，下按键状态的函数(【Q：为什么使用宏定义而不是函数？A：因为这样可以提高效率，减少代码量】)
// #define Key_GetUpStatus()       (0 == GPIOA_ReadPortPin(KEY1_PIN))?(0):(1) //  ↑
// #define Key_GetDownStatus()     (0 == GPIOA_ReadPortPin(KEY2_PIN))?(0):(1) //  ↓
// #define Key_GetEnterStatus()    (0 == GPIOA_ReadPortPin(KEY3_PIN))?(0):(1) //  #
// #define Key_GetBackStatus()     (0 == GPIOA_ReadPortPin(KEY4_PIN))?(0):(1) //  *


/* KEY按键 */
//  #
#define KEYKick_PORT            GPIOA
#define KEYKick_PIN             GPIO_Pin_5
// #define KEYKick_EXTI            EXTI_Line5

//  →
#define KEYR_PORT               GPIOA
#define KEYR_PIN                GPIO_Pin_6
// #define KEYR_EXTI               EXTI_Line6

//  ←
#define KEYL_PORT               GPIOA
#define KEYL_PIN                GPIO_Pin_7
// #define KEYKL_EXTI              EXTI_Line7


//获取确认，取消，上，下按键状态的函数(【Q：为什么使用宏定义而不是函数？A：因为这样可以提高效率，减少代码量】)
#define Key_GetUpStatus()       (GPIO_ReadInputDataBit(KEYL_PORT, KEYL_PIN)) //  ↑
#define Key_GetDownStatus()     (GPIO_ReadInputDataBit(KEYR_PORT, KEYR_PIN)) //  ↓
#define Key_GetEnterStatus()    (GPIO_ReadInputDataBit(KEYKick_PORT, KEYKick_PIN)) //  #

#define Key_GetBackStatus()     ( 1 ) //  *






//定时器中断初始化函数
void Timer_Init(void);

//按键初始化函数
void Key_Init(void);

//编码器初始化函数
void Encoder_Init(void);

// 编码器使能函数
void Encoder_Enable(void);

//编码器失能函数
void Encoder_Disable(void);

//读取编码器的增量值
int16_t Encoder_Get(void);

//延时函数
void Delay_us(uint32_t xus);
void Delay_ms(uint32_t xms);
void Delay_s(uint32_t xs);

#endif
