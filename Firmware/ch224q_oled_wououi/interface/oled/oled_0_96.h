#ifndef _OLED_0_96_H_
#define _OLED_0_96_H_


#include "debug.h"

#define _FONT_6X8   8
#define _FONT_12X16 16


#define OLED_ADDRESS	0x78
#define OLED_CMD 0x00		//命令寄存器地址
#define OLED_DATA 0x40		//数据寄存器地址

#define OLED_Memory_Addressing_Mode  0x00

#define OLED_HardWare_IIC		I2C1		//定义硬件I2C
#define OLED_I2C_RCC_Periph		RCC_PB1Periph_I2C1//定义硬件I2C RCC
#define OLED_GPIO_RCC_Periph	RCC_PB2Periph_GPIOC//定义硬件I2C 引脚时钟
#define OLED_IIC_GPIO			GPIOC//定义硬件I2C 引脚
#define OLED_SCL				GPIO_Pin_2//定义I2C_SCL 引脚
#define OLED_SDA				GPIO_Pin_1//定义I2C_SDA 引脚


#define OLED_PIXEL_X 128			//屏幕像素 X_MAX
#define OLED_PIXEL_Y 64				//屏幕像素 Y_MAX


typedef  enum{
    PerspectiveMode,
    RecoverMode,
    UnderlineMode,
    InversMode
}strings_show_Mode;

extern uint8_t xOLED_Buffer[8][128];


void DMA1_Channel6_IRQHandler(void)  __attribute__((interrupt("WCH-Interrupt-fast")));
void xOLED_Configuration();
void xOLED_Init();
void xOLED_RamClear(void);
void xOLED_RamFull( uint8_t Color);
void xOLED_Show_Logo(void);
void xOLED_Light(uint8_t Light);
void xOLED_Update(void);
void xOLED_Update_EN(void);

void xOLED_I2C_Init();
void I2C_WriteByte(uint8_t Address,uint8_t RegAddress, uint8_t num);
void I2C_Continuous_WriteREG(uint8_t Address,uint8_t addr,uint8_t* data,uint8_t Num);
void I2C_Continuous_ReadREG(uint8_t Address,uint8_t RegAddress,uint8_t* dataBuf,uint8_t Num);

uint8_t OLED_ShowStringArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, char *String, uint8_t FontSize,uint8_t mode);
void xOLED_ShowImage(uint8_t X, uint8_t Y0, uint8_t Width, uint8_t Height, const uint8_t *Image,strings_show_Mode mode);
void xOLED_Show_Str(uint8_t x,uint8_t y,uint8_t str,uint8_t font,uint8_t mode);
void xOLED_Show_Strings(uint8_t x,uint8_t y,char* strings,uint8_t font,uint8_t mode);
void xOLED_Printf(uint8_t x,uint8_t y,uint8_t FontSize,uint8_t mode,char *format,...);
void xOLED_SHOW_BOX(uint8_t x,uint8_t y,uint8_t x_len,uint8_t y_len,uint8_t mode);
void xOLED_SHOW_DOT(uint8_t x,uint8_t y,uint8_t offset);


/*显存控制函数*/
void xOLED_ClearArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);
void xOLED_Reverse(void);
void xOLED_ReverseArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);
void xOLED_Show_Round_Rect(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);
/*绘图函数*/
void xOLED_DrawPoint(uint8_t X, uint8_t Y);
uint8_t xOLED_GetPoint(uint8_t X, uint8_t Y);
void xOLED_DrawLine(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1);
void xOLED_DrawRectangle(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled);
void xOLED_DrawTriangle(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t Y2, uint8_t IsFilled);
void xOLED_DrawCircle(uint8_t X, uint8_t Y, uint8_t Radius, uint8_t IsFilled);
void xOLED_DrawEllipse(uint8_t X, uint8_t Y, uint8_t A, uint8_t B, uint8_t IsFilled);
void xOLED_DrawArc(uint8_t X, uint8_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle, uint8_t IsFilled);





#endif



