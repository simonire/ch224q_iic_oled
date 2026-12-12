#include "oled_0_96.h"
#include "stdarg.h"
#include "oled_font.h"
#include <math.h>
#include "string.h"
uint8_t xOLED_Buffer[8][128];
uint8_t xOLED_Frame_Update = 0;


void I2C1_Event_WaitEvent(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT ,ErrorStatus Status,uint8_t ERROR_NUM)
{
	uint16_t Timeout;
	Timeout = 100;
	while (I2C_CheckEvent(I2Cx, I2C_EVENT) != Status)
	{
		Timeout --;
		if (Timeout == 0)
		{
            // printf("I2C_Event_Wait Break#%d\r\n",ERROR_NUM);
			break;
		}
	}
}

void I2C_Continuous_WriteREG(uint8_t Address,uint8_t addr,uint8_t* data,uint8_t Num)
{
	if (Num==0)return;

    I2C1_Event_WaitEvent(I2C1, I2C_FLAG_BUSY,0,4);
    
	I2C_GenerateSTART(I2C1, ENABLE);//开启I2C1
	I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT,1,5);/*EV5,主模式*/

	I2C_Send7bitAddress(I2C1, Address, I2C_Direction_Transmitter);//器件地址 -- 默认0x78
	I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED,1,8);

	I2C_SendData(I2C1, addr);//寄存器地址
	I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED,1,7);

    while (Num--) {
        I2C_SendData(I2C1, *data);//发送数据
        data++;
	    I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED,1,8);
    }

	I2C_GenerateSTOP(I2C1, ENABLE);//关闭I2C1总线
}
void I2C_WriteByte(uint8_t Address,uint8_t RegAddress, uint8_t num)
{
	uint8_t i = num;
	I2C_Continuous_WriteREG(Address,RegAddress, &i,1);
}

void I2C_Continuous_ReadREG(uint8_t Address,uint8_t RegAddress,uint8_t* dataBuf,uint8_t Num)
{
	if (Num==0)return;

    I2C1_Event_WaitEvent(I2C1, I2C_FLAG_BUSY,0,9);

	I2C_GenerateSTART(I2C1, ENABLE);
	I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT,1,10);

	I2C_Send7bitAddress(I2C1, Address, I2C_Direction_Transmitter);
	I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED,1,11);


    I2C_Cmd(I2C1, ENABLE);

	I2C_SendData(I2C1, RegAddress);
	I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED,1,12);

	I2C_GenerateSTART(I2C1, ENABLE);
	I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT,1,13);

	I2C_Send7bitAddress(I2C1, Address, I2C_Direction_Receiver);
	I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED,1,14);

    while (Num) {
        if (Num == 1) {
            I2C_AcknowledgeConfig(I2C1, DISABLE);
	        I2C_GenerateSTOP(I2C1, ENABLE);
        }
        I2C1_Event_WaitEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED,1,15);
        *dataBuf = I2C_ReceiveData(I2C1);
        dataBuf++;
        Num--;
    }
	I2C_AcknowledgeConfig(I2C1, ENABLE);
}



static void WriteCmd(unsigned char I2C_Command)//写命令
{
	I2C_WriteByte(OLED_ADDRESS,OLED_CMD, I2C_Command);
}

void xOLED_RamClear(void)
{
	u8 i,n;  
	for(i=0;i<8;i++)
    {
        for(n=0;n<128;n++)
        {
            xOLED_Buffer[i][n]=0; 
			// xOLED_Update_EN();
        }
    }    
}
void xOLED_RamFull( uint8_t Color)
{
	u8 i,n;  
	for(i=0;i<8;i++)
    {
        for(n=0;n<128;n++)
        {
            xOLED_Buffer[i][n]=Color; 
			// xOLED_Update_EN();
        }
    }    
}


void xOLED_DMA_Configuration(DMA_Channel_TypeDef* DMA_CHx,u32 cpar,u32 cmar)
{
	DMA_InitTypeDef DMA_InitStructure;
 	RCC_HBPeriphClockCmd(RCC_HBPeriph_DMA1, ENABLE);	//使能DMA传输
	
    DMA_DeInit(DMA_CHx);   //将DMA的通道1寄存器重设为缺省值
 
	DMA_InitStructure.DMA_PeripheralBaseAddr = cpar;  //DMA外设基地址
	DMA_InitStructure.DMA_MemoryBaseAddr = cmar;  //DMA内存基地址
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;  //数据传输方向，从内存读取发送到外设  外设作为目的地
	DMA_InitStructure.DMA_BufferSize = 1024;  //DMA通道的DMA缓存的大小
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;  //外设地址寄存器不变
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;  //内存地址寄存器递增
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;  //数据宽度为8位
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte; //数据宽度为8位
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;  //工作在正常模式
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium; //DMA通道 x拥有中优先级 
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;  //DMA通道x没有设置为内存到内存传输
	DMA_Init(DMA_CHx, &DMA_InitStructure);  //根据DMA_InitStruct中指定的参数初始化DMA的通道所标识的寄存器
	  
	NVIC_InitTypeDef NVIC_InitStructure;
	//中断优先级NVIC设置
	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel6_IRQn;  //DMA中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;  //从优先级1级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器
	
	/* Enable DMA Channelx complete transfer interrupt */
	DMA_ITConfig(DMA_CHx, DMA_IT_TC, ENABLE);
}
//开启一次DMA传输
void MYDMA_Enable(DMA_Channel_TypeDef*DMA_CHx)
{ 
	DMA_Cmd(DMA_CHx, DISABLE );  //关闭 DMA 所指示的通道 	
 	DMA_SetCurrDataCounter(DMA_CHx,1025);//DMA通道的DMA缓存的大小
 	DMA_Cmd(DMA_CHx, ENABLE);  //使能 DMA 所指示的通道 
}	 


void DMA1_Channel6_IRQHandler(void)
{
	if(DMA_GetFlagStatus(DMA1_FLAG_TC6))
	{
		/* Clear the DMA Channel3 transfer error interrupt pending bit */
		DMA_ClearFlag(DMA1_FLAG_TC6);
		I2C_GenerateSTOP(OLED_HardWare_IIC, ENABLE);//关闭I2C1总线
		xOLED_Frame_Update = 0;
	}
}
void xOLED_Update(void)
{

    if (xOLED_Frame_Update==1) {
		WriteCmd(0xb7);
		WriteCmd(0x10);
		WriteCmd(0x00);
        I2C1_Event_WaitEvent(OLED_HardWare_IIC, I2C_FLAG_BUSY,0,1);
        I2C_GenerateSTOP(OLED_HardWare_IIC, DISABLE);
        I2C_GenerateSTART(OLED_HardWare_IIC, ENABLE);//开启I2C1

        I2C1_Event_WaitEvent(OLED_HardWare_IIC, I2C_EVENT_MASTER_MODE_SELECT,1,2);

        I2C_Send7bitAddress(OLED_HardWare_IIC, OLED_ADDRESS, I2C_Direction_Transmitter);//器件地址 -- 默认0x78
        I2C1_Event_WaitEvent(OLED_HardWare_IIC, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED,1,3);

        I2C_SendData(OLED_HardWare_IIC, OLED_DATA);//寄存器地址
        I2C1_Event_WaitEvent(OLED_HardWare_IIC, I2C_EVENT_MASTER_BYTE_TRANSMITTED,1,4);


        // I2C_DMACmd(OLED_HardWare_IIC, ENABLE);

        xOLED_DMA_Configuration(DMA1_Channel6, (uint32_t)&OLED_HardWare_IIC->DATAR, (uint32_t)xOLED_Buffer);

        MYDMA_Enable(DMA1_Channel6);
    }

}
void xOLED_Update_EN(void)
{
	xOLED_Frame_Update = 1;
}
void xOLED_I2C_Init()
{
	I2C_InitTypeDef  I2C_InitStructure;
	GPIO_InitTypeDef  GPIO_InitStructure; 

	RCC_PB1PeriphClockCmd(OLED_I2C_RCC_Periph,ENABLE);
	RCC_PB2PeriphClockCmd(OLED_GPIO_RCC_Periph,ENABLE);

	GPIO_InitStructure.GPIO_Pin =  OLED_SCL | OLED_SDA;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;//I2C必须开漏输出
	GPIO_Init(OLED_IIC_GPIO, &GPIO_InitStructure);

	I2C_DeInit(OLED_HardWare_IIC);//使用I2C1
	I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
	I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
	I2C_InitStructure.I2C_OwnAddress1 = 0x30;//主机的I2C地址,随便写的
	I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
	I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
	I2C_InitStructure.I2C_ClockSpeed = 1000000;//400K

	I2C_Cmd(OLED_HardWare_IIC, ENABLE);
	I2C_Init(OLED_HardWare_IIC, &I2C_InitStructure);
}
void xOLED_Configuration()
{
	xOLED_I2C_Init();

    Delay_Ms(100); //这里的延时很重要

	WriteCmd(0xAE); //display off
 
	WriteCmd(0x20);	//Set Memory Addressing Mode	
	WriteCmd(0x10);	//00,Horizontal Addressing Mode;01,Vertical Addressing Mode;10,Page Addressing Mode (RESET);11,Invalid
	
	WriteCmd(0xb0);	//Set Page Start Address for Page Addressing Mode,0-7
 
	WriteCmd(0xc8);	//Set COM Output Scan Direction
 
	WriteCmd(0x00); //---set low column address
	WriteCmd(0x10); //---set high column address
 
	WriteCmd(0x40); //--set start line address
 
	WriteCmd(0x81); //--set contrast control register
	WriteCmd(0x7F); //亮度调节 0x00~0xff
 
	WriteCmd(0xa1); //--set segment re-map 0 to 127
	WriteCmd(0xa6); //--set normal display
	WriteCmd(0xa8); //--set multiplex ratio(1 to 64)
	WriteCmd(0x3F); //
 
	WriteCmd(0xa4); //0xa4,Output follows RAM content;0xa5,Output ignores RAM content
 
	WriteCmd(0xd3); //-set display offset
	WriteCmd(0x3F-7); //-not offset
 
	WriteCmd(0xd5); //--set display clock divide ratio/oscillator frequency
	WriteCmd(0xf0); //--set divide ratio
 
	WriteCmd(0xd9); //--set pre-charge period
	WriteCmd(0x22); //
 
	WriteCmd(0xda); //--set com pins hardware configuration
	WriteCmd(0x12);
 
	WriteCmd(0xdb); //--set vcomh
	WriteCmd(0x20); //0x20,0.77xVcc
 
	WriteCmd(0x8d); //--set DC-DC enable
	WriteCmd(0x14); //
 
	WriteCmd(0xaf); //--turn on oled panel


    xOLED_RamClear();
    xOLED_Update_EN();
	// xOLED_Show_Logo();
	xOLED_DMA_Configuration(DMA1_Channel6, (uint32_t)&OLED_HardWare_IIC->DATAR, (uint32_t)xOLED_Buffer);
	I2C_DMACmd(OLED_HardWare_IIC, ENABLE);
	xOLED_Update();
}
void xOLED_Light(uint8_t Light)
{
	WriteCmd(0x81);//--set contrast control register
	WriteCmd(Light);// Set SEG Output Current Brightness
}



/**
  * 数据存储格式：
  * 纵向8点，高位在下，先从左到右，再从上到下
  * 每一个Bit对应一个像素点
  * 
  *      B0 B0                  B0 B0
  *      B1 B1                  B1 B1
  *      B2 B2                  B2 B2
  *      B3 B3  ------------->  B3 B3 --
  *      B4 B4                  B4 B4  |
  *      B5 B5                  B5 B5  |
  *      B6 B6                  B6 B6  |
  *      B7 B7                  B7 B7  |
  *                                    |
  *  -----------------------------------
  *  |   
  *  |   B0 B0                  B0 B0
  *  |   B1 B1                  B1 B1
  *  |   B2 B2                  B2 B2
  *  --> B3 B3  ------------->  B3 B3
  *      B4 B4                  B4 B4
  *      B5 B5                  B5 B5
  *      B6 B6                  B6 B6
  *      B7 B7                  B7 B7
  * 
  * 坐标轴定义：
  * 左上角为(0, 0)点
  * 横向向右为X轴，取值范围：0~127
  * 纵向向下为Y轴，取值范围：0~63
  * 
  *       0             X轴           127 
  *      .------------------------------->
  *    0 |
  *      |
  *      |
  *      |
  *  Y轴 |
  *      |
  *      |
  *      |
  *   63 |
  *      v
  * 
  */
/*工具函数*********************/

/*工具函数仅供内部部分函数使用*/

/**
  * 函    数：次方函数
  * 参    数：X 底数
  * 参    数：Y 指数
  * 返 回 值：等于X的Y次方
  */
uint32_t xOLED_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//结果默认为1
	while (Y --)			//累乘Y次
	{
		Result *= X;		//每次把X累乘到结果上
	}
	return Result;
}
/**
  * 函    数：判断指定点是否在指定多边形内部
  * 参    数：nvert 多边形的顶点数
  * 参    数：vertx verty 包含多边形顶点的x和y坐标的数组
  * 参    数：testx testy 测试点的X和y坐标
  * 返 回 值：指定点是否在指定多边形内部，1：在内部，0：不在内部
  */
uint8_t xOLED_pnpoly(uint8_t nvert, int16_t *vertx, int16_t *verty, int16_t testx, int16_t testy)
{
	int16_t i, j, c = 0;
	
	/*此算法由W. Randolph Franklin提出*/
	/*参考链接：https://wrfranklin.org/Research/Short_Notes/pnpoly.html*/
	for (i = 0, j = nvert - 1; i < nvert; j = i++)
	{
		if (((verty[i] > testy) != (verty[j] > testy)) &&
			(testx < (vertx[j] - vertx[i]) * (testy - verty[i]) / (verty[j] - verty[i]) + vertx[i]))
		{
			c = !c;
		}
	}
	return c;
}

/**
  * 函    数：判断指定点是否在指定角度内部
  * 参    数：X Y 指定点的坐标
  * 参    数：StartAngle EndAngle 起始角度和终止角度，范围：-180~180
  *           水平向右为0度，水平向左为180度或-180度，下方为正数，上方为负数，顺时针旋转
  * 返 回 值：指定点是否在指定角度内部，1：在内部，0：不在内部
  */
uint8_t xOLED_IsInAngle(int16_t X, int16_t Y, int16_t StartAngle, int16_t EndAngle)
{
	int16_t PointAngle;
	PointAngle = atan2(Y, X) / 3.14 * 180;	//计算指定点的弧度，并转换为角度表示
	if (StartAngle < EndAngle)	//起始角度小于终止角度的情况
	{
		/*如果指定角度在起始终止角度之间，则判定指定点在指定角度*/
		if (PointAngle >= StartAngle && PointAngle <= EndAngle)
		{
			return 1;
		}
	}
	else			//起始角度大于于终止角度的情况
	{
		/*如果指定角度大于起始角度或者小于终止角度，则判定指定点在指定角度*/
		if (PointAngle >= StartAngle || PointAngle <= EndAngle)
		{
			return 1;
		}
	}
	return 0;		//不满足以上条件，则判断判定指定点不在指定角度
}

/*********************工具函数*/


/**
  * 函    数：将OLED显存数组部分清零
  * 参    数：X 指定区域左上角的横坐标，范围：0~127
  * 参    数：Y 指定区域左上角的纵坐标，范围：0~63
  * 参    数：Width 指定区域的宽度，范围：0~128
  * 参    数：Height 指定区域的高度，范围：0~64
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_ClearArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height)
{
	uint8_t i, j;
	
	/*参数检查，保证指定区域不会超出屏幕范围*/
	if (X > 127) {return;}
	if (Y > 63) {return;}
	if (X + Width > 128) {Width = 128 - X;}
	if (Y + Height > 64) {Height = 64 - Y;}
	
	for (j = Y; j < Y + Height; j ++)		//遍历指定页
	{
		for (i = X; i < X + Width; i ++)	//遍历指定列
		{
			xOLED_Buffer[j / 8][i] &= ~(0x01 << (j % 8));	//将显存数组指定数据清零
		}
	}
}
/**
  * 函    数：将OLED显存数组全部取反
  * 参    数：无
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_Reverse(void)
{
	uint8_t i, j;
	for (j = 0; j < 8; j ++)				//遍历8页
	{
		for (i = 0; i < 128; i ++)			//遍历128列
		{
			xOLED_Buffer[j][i] ^= 0xFF;	//将显存数组数据全部取反
		}
	}
}
/**
  * 函    数：将OLED显存数组部分取反
  * 参    数：X 指定区域左上角的横坐标，范围：0~127
  * 参    数：Y 指定区域左上角的纵坐标，范围：0~63
  * 参    数：Width 指定区域的宽度，范围：0~128
  * 参    数：Height 指定区域的高度，范围：0~64
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_ReverseArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height)
{
	uint8_t i, j;
	
	/*参数检查，保证指定区域不会超出屏幕范围*/
	if (X > 127) {return;}
	if (Y > 63) {return;}
	if (X + Width > 128) {Width = 128 - X;}
	if (Y + Height > 64) {Height = 64 - Y;}
	
	for (j = Y; j < Y + Height; j ++)		//遍历指定页
	{
		for (i = X; i < X + Width; i ++)	//遍历指定列
		{
			xOLED_Buffer[j/8][i] ^= 0x01<<(j%8);	//将显存数组指定数据取反
		}
	}
}
/**
  * 函    数：将OLED显存数组部分取反
  * 参    数：X 指定区域左上角的横坐标，范围：0~127
  * 参    数：Y 指定区域左上角的纵坐标，范围：0~63
  * 参    数：Width 指定区域的宽度，范围：0~128
  * 参    数：Height 指定区域的高度，范围：0~64
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_Show_Round_Rect(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height)
{
	uint8_t i, j;
	
	/*参数检查，保证指定区域不会超出屏幕范围*/
	if (X > 127) {return;}
	if (Y > 63) {return;}
	if (X + Width > 128) {Width = 128 - X;}
	if (Y + Height > 64) {Height = 64 - Y;}
	
	for (j = 0; j < Height; j ++)		//遍历指定页
	{
		for (i = 0; i < Width; i ++)	//遍历指定列
		{
			if (((i==0)||(i==Width-1))&&((j<1)||(Height-j<2))) {
			
			}
			else {
				xOLED_Buffer[(j+Y)/8][i+X] ^= 0x01<<((j+Y)%8);	//将显存数组指定数据取反
			}
			
		}
	}
}

/**
  * 函    数：OLED在指定位置画一个点
  * 参    数：X 指定点的横坐标，范围：0~127
  * 参    数：Y 指定点的纵坐标，范围：0~63
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_DrawPoint(uint8_t X, uint8_t Y)
{
	/*参数检查，保证指定位置不会超出屏幕范围*/
	if (X > 127) {return;}
	if (Y > 63) {return;}
	
	/*将显存数组指定位置的一个Bit数据置1*/
	xOLED_Buffer[Y / 8][X] |= 0x01 << (Y % 8);
}

/**
  * 函    数：OLED获取指定位置点的值
  * 参    数：X 指定点的横坐标，范围：0~127
  * 参    数：Y 指定点的纵坐标，范围：0~63
  * 返 回 值：指定位置点是否处于点亮状态，1：点亮，0：熄灭
  */
uint8_t xOLED_GetPoint(uint8_t X, uint8_t Y)
{
	/*参数检查，保证指定位置不会超出屏幕范围*/
	if (X > 127) {return 0;}
	if (Y > 63) {return 0;}
	
	/*判断指定位置的数据*/
	if (xOLED_Buffer[Y / 8][X] & 0x01 << (Y % 8))
	{
		return 1;	//为1，返回1
	}
	
	return 0;		//否则，返回0
}

/**
  * 函    数：OLED画线
  * 参    数：X0 指定一个端点的横坐标，范围：0~127
  * 参    数：Y0 指定一个端点的纵坐标，范围：0~63
  * 参    数：X1 指定另一个端点的横坐标，范围：0~127
  * 参    数：Y1 指定另一个端点的纵坐标，范围：0~63
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_DrawLine(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1)
{
	int16_t x, y, dx, dy, d, incrE, incrNE, temp;
	int16_t x0 = X0, y0 = Y0, x1 = X1, y1 = Y1;
	uint8_t yflag = 0, xyflag = 0;
	
	if (y0 == y1)		//横线单独处理
	{
		/*0号点X坐标大于1号点X坐标，则交换两点X坐标*/
		if (x0 > x1) {temp = x0; x0 = x1; x1 = temp;}
		
		/*遍历X坐标*/
		for (x = x0; x <= x1; x ++)
		{
			xOLED_DrawPoint(x, y0);	//依次画点
		}
	}
	else if (x0 == x1)	//竖线单独处理
	{
		/*0号点Y坐标大于1号点Y坐标，则交换两点Y坐标*/
		if (y0 > y1) {temp = y0; y0 = y1; y1 = temp;}
		
		/*遍历Y坐标*/
		for (y = y0; y <= y1; y ++)
		{
			xOLED_DrawPoint(x0, y);	//依次画点
		}
	}
	else				//斜线
	{
		/*使用Bresenham算法画直线，可以避免耗时的浮点运算，效率更高*/
		/*参考文档：https://www.cs.montana.edu/courses/spring2009/425/dslectures/Bresenham.pdf*/
		/*参考教程：https://www.bilibili.com/video/BV1364y1d7Lo*/
		
		if (x0 > x1)	//0号点X坐标大于1号点X坐标
		{
			/*交换两点坐标*/
			/*交换后不影响画线，但是画线方向由第一、二、三、四象限变为第一、四象限*/
			temp = x0; x0 = x1; x1 = temp;
			temp = y0; y0 = y1; y1 = temp;
		}
		
		if (y0 > y1)	//0号点Y坐标大于1号点Y坐标
		{
			/*将Y坐标取负*/
			/*取负后影响画线，但是画线方向由第一、四象限变为第一象限*/
			y0 = -y0;
			y1 = -y1;
			
			/*置标志位yflag，记住当前变换，在后续实际画线时，再将坐标换回来*/
			yflag = 1;
		}
		
		if (y1 - y0 > x1 - x0)	//画线斜率大于1
		{
			/*将X坐标与Y坐标互换*/
			/*互换后影响画线，但是画线方向由第一象限0~90度范围变为第一象限0~45度范围*/
			temp = x0; x0 = y0; y0 = temp;
			temp = x1; x1 = y1; y1 = temp;
			
			/*置标志位xyflag，记住当前变换，在后续实际画线时，再将坐标换回来*/
			xyflag = 1;
		}
		
		/*以下为Bresenham算法画直线*/
		/*算法要求，画线方向必须为第一象限0~45度范围*/
		dx = x1 - x0;
		dy = y1 - y0;
		incrE = 2 * dy;
		incrNE = 2 * (dy - dx);
		d = 2 * dy - dx;
		x = x0;
		y = y0;
		
		/*画起始点，同时判断标志位，将坐标换回来*/
		if (yflag && xyflag){xOLED_DrawPoint(y, -x);}
		else if (yflag)		{xOLED_DrawPoint(x, -y);}
		else if (xyflag)	{xOLED_DrawPoint(y, x);}
		else				{xOLED_DrawPoint(x, y);}
		
		while (x < x1)		//遍历X轴的每个点
		{
			x ++;
			if (d < 0)		//下一个点在当前点东方
			{
				d += incrE;
			}
			else			//下一个点在当前点东北方
			{
				y ++;
				d += incrNE;
			}
			
			/*画每一个点，同时判断标志位，将坐标换回来*/
			if (yflag && xyflag){xOLED_DrawPoint(y, -x);}
			else if (yflag)		{xOLED_DrawPoint(x, -y);}
			else if (xyflag)	{xOLED_DrawPoint(y, x);}
			else				{xOLED_DrawPoint(x, y);}
		}	
	}
}

/**
  * 函    数：OLED矩形
  * 参    数：X 指定矩形左上角的横坐标，范围：0~127
  * 参    数：Y 指定矩形左上角的纵坐标，范围：0~63
  * 参    数：Width 指定矩形的宽度，范围：0~128
  * 参    数：Height 指定矩形的高度，范围：0~64
  * 参    数：IsFilled 指定矩形是否填充
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_DrawRectangle(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled)
{
	uint8_t i, j;
	if (!IsFilled)		//指定矩形不填充
	{
		/*遍历上下X坐标，画矩形上下两条线*/
		for (i = X; i < X + Width; i ++)
		{
			xOLED_DrawPoint(i, Y);
			xOLED_DrawPoint(i, Y + Height - 1);
		}
		/*遍历左右Y坐标，画矩形左右两条线*/
		for (i = Y; i < Y + Height; i ++)
		{
			xOLED_DrawPoint(X, i);
			xOLED_DrawPoint(X + Width - 1, i);
		}
	}
	else				//指定矩形填充
	{
		/*遍历X坐标*/
		for (i = X; i < X + Width; i ++)
		{
			/*遍历Y坐标*/
			for (j = Y; j < Y + Height; j ++)
			{
				/*在指定区域画点，填充满矩形*/
				xOLED_DrawPoint(i, j);
			}
		}
	}
}

/**
  * 函    数：OLED三角形
  * 参    数：X0 指定第一个端点的横坐标，范围：0~127
  * 参    数：Y0 指定第一个端点的纵坐标，范围：0~63
  * 参    数：X1 指定第二个端点的横坐标，范围：0~127
  * 参    数：Y1 指定第二个端点的纵坐标，范围：0~63
  * 参    数：X2 指定第三个端点的横坐标，范围：0~127
  * 参    数：Y2 指定第三个端点的纵坐标，范围：0~63
  * 参    数：IsFilled 指定三角形是否填充
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_DrawTriangle(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t Y2, uint8_t IsFilled)
{
	uint8_t minx = X0, miny = Y0, maxx = X0, maxy = Y0;
	uint8_t i, j;
	int16_t vx[] = {X0, X1, X2};
	int16_t vy[] = {Y0, Y1, Y2};
	
	if (!IsFilled)			//指定三角形不填充
	{
		/*调用画线函数，将三个点用直线连接*/
		xOLED_DrawLine(X0, Y0, X1, Y1);
		xOLED_DrawLine(X0, Y0, X2, Y2);
		xOLED_DrawLine(X1, Y1, X2, Y2);
	}
	else					//指定三角形填充
	{
		/*找到三个点最小的X、Y坐标*/
		if (X1 < minx) {minx = X1;}
		if (X2 < minx) {minx = X2;}
		if (Y1 < miny) {miny = Y1;}
		if (Y2 < miny) {miny = Y2;}
		
		/*找到三个点最大的X、Y坐标*/
		if (X1 > maxx) {maxx = X1;}
		if (X2 > maxx) {maxx = X2;}
		if (Y1 > maxy) {maxy = Y1;}
		if (Y2 > maxy) {maxy = Y2;}
		
		/*最小最大坐标之间的矩形为可能需要填充的区域*/
		/*遍历此区域中所有的点*/
		/*遍历X坐标*/		
		for (i = minx; i <= maxx; i ++)
		{
			/*遍历Y坐标*/	
			for (j = miny; j <= maxy; j ++)
			{
				/*调用OLED_pnpoly，判断指定点是否在指定三角形之中*/
				/*如果在，则画点，如果不在，则不做处理*/
				if (xOLED_pnpoly(3, vx, vy, i, j)) {xOLED_DrawPoint(i, j);}
			}
		}
	}
}

/**
  * 函    数：OLED画圆
  * 参    数：X 指定圆的圆心横坐标，范围：0~127
  * 参    数：Y 指定圆的圆心纵坐标，范围：0~63
  * 参    数：Radius 指定圆的半径，范围：0~255
  * 参    数：IsFilled 指定圆是否填充
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_DrawCircle(uint8_t X, uint8_t Y, uint8_t Radius, uint8_t IsFilled)
{
	int16_t x, y, d, j;
	
	/*使用Bresenham算法画圆，可以避免耗时的浮点运算，效率更高*/
	/*参考文档：https://www.cs.montana.edu/courses/spring2009/425/dslectures/Bresenham.pdf*/
	/*参考教程：https://www.bilibili.com/video/BV1VM4y1u7wJ*/
	
	d = 1 - Radius;
	x = 0;
	y = Radius;
	
	/*画每个八分之一圆弧的起始点*/
	xOLED_DrawPoint(X + x, Y + y);
	xOLED_DrawPoint(X - x, Y - y);
	xOLED_DrawPoint(X + y, Y + x);
	xOLED_DrawPoint(X - y, Y - x);
	
	if (IsFilled)		//指定圆填充
	{
		/*遍历起始点Y坐标*/
		for (j = -y; j < y; j ++)
		{
			/*在指定区域画点，填充部分圆*/
			xOLED_DrawPoint(X, Y + j);
		}
	}
	
	while (x < y)		//遍历X轴的每个点
	{
		x ++;
		if (d < 0)		//下一个点在当前点东方
		{
			d += 2 * x + 1;
		}
		else			//下一个点在当前点东南方
		{
			y --;
			d += 2 * (x - y) + 1;
		}
		
		/*画每个八分之一圆弧的点*/
		xOLED_DrawPoint(X + x, Y + y);
		xOLED_DrawPoint(X + y, Y + x);
		xOLED_DrawPoint(X - x, Y - y);
		xOLED_DrawPoint(X - y, Y - x);
		xOLED_DrawPoint(X + x, Y - y);
		xOLED_DrawPoint(X + y, Y - x);
		xOLED_DrawPoint(X - x, Y + y);
		xOLED_DrawPoint(X - y, Y + x);
		
		if (IsFilled)	//指定圆填充
		{
			/*遍历中间部分*/
			for (j = -y; j < y; j ++)
			{
				/*在指定区域画点，填充部分圆*/
				xOLED_DrawPoint(X + x, Y + j);
				xOLED_DrawPoint(X - x, Y + j);
			}
			
			/*遍历两侧部分*/
			for (j = -x; j < x; j ++)
			{
				/*在指定区域画点，填充部分圆*/
				xOLED_DrawPoint(X - y, Y + j);
				xOLED_DrawPoint(X + y, Y + j);
			}
		}
	}
}

/**
  * 函    数：OLED画椭圆
  * 参    数：X 指定椭圆的圆心横坐标，范围：0~127
  * 参    数：Y 指定椭圆的圆心纵坐标，范围：0~63
  * 参    数：A 指定椭圆的横向半轴长度，范围：0~255
  * 参    数：B 指定椭圆的纵向半轴长度，范围：0~255
  * 参    数：IsFilled 指定椭圆是否填充
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void OLED_DrawEllipse(uint8_t X, uint8_t Y, uint8_t A, uint8_t B, uint8_t IsFilled)
{
	int16_t x, y, j;
	int16_t a = A, b = B;
	float d1, d2;
	
	/*使用Bresenham算法画椭圆，可以避免部分耗时的浮点运算，效率更高*/
	/*参考链接：https://blog.csdn.net/myf_666/article/details/128167392*/
	
	x = 0;
	y = b;
	d1 = b * b + a * a * (-b + 0.5);
	
	if (IsFilled)	//指定椭圆填充
	{
		/*遍历起始点Y坐标*/
		for (j = -y; j < y; j ++)
		{
			/*在指定区域画点，填充部分椭圆*/
			xOLED_DrawPoint(X, Y + j);
			xOLED_DrawPoint(X, Y + j);
		}
	}
	
	/*画椭圆弧的起始点*/
	xOLED_DrawPoint(X + x, Y + y);
	xOLED_DrawPoint(X - x, Y - y);
	xOLED_DrawPoint(X - x, Y + y);
	xOLED_DrawPoint(X + x, Y - y);
	
	/*画椭圆中间部分*/
	while (b * b * (x + 1) < a * a * (y - 0.5))
	{
		if (d1 <= 0)		//下一个点在当前点东方
		{
			d1 += b * b * (2 * x + 3);
		}
		else				//下一个点在当前点东南方
		{
			d1 += b * b * (2 * x + 3) + a * a * (-2 * y + 2);
			y --;
		}
		x ++;
		
		if (IsFilled)	//指定椭圆填充
		{
			/*遍历中间部分*/
			for (j = -y; j < y; j ++)
			{
				/*在指定区域画点，填充部分椭圆*/
				xOLED_DrawPoint(X + x, Y + j);
				xOLED_DrawPoint(X - x, Y + j);
			}
		}
		
		/*画椭圆中间部分圆弧*/
		xOLED_DrawPoint(X + x, Y + y);
		xOLED_DrawPoint(X - x, Y - y);
		xOLED_DrawPoint(X - x, Y + y);
		xOLED_DrawPoint(X + x, Y - y);
	}
	
	/*画椭圆两侧部分*/
	d2 = b * b * (x + 0.5) * (x + 0.5) + a * a * (y - 1) * (y - 1) - a * a * b * b;
	
	while (y > 0)
	{
		if (d2 <= 0)		//下一个点在当前点东方
		{
			d2 += b * b * (2 * x + 2) + a * a * (-2 * y + 3);
			x ++;
			
		}
		else				//下一个点在当前点东南方
		{
			d2 += a * a * (-2 * y + 3);
		}
		y --;
		
		if (IsFilled)	//指定椭圆填充
		{
			/*遍历两侧部分*/
			for (j = -y; j < y; j ++)
			{
				/*在指定区域画点，填充部分椭圆*/
				xOLED_DrawPoint(X + x, Y + j);
				xOLED_DrawPoint(X - x, Y + j);
			}
		}
		
		/*画椭圆两侧部分圆弧*/
		xOLED_DrawPoint(X + x, Y + y);
		xOLED_DrawPoint(X - x, Y - y);
		xOLED_DrawPoint(X - x, Y + y);
		xOLED_DrawPoint(X + x, Y - y);
	}
}

/**
  * 函    数：OLED画圆弧
  * 参    数：X 指定圆弧的圆心横坐标，范围：0~127
  * 参    数：Y 指定圆弧的圆心纵坐标，范围：0~63
  * 参    数：Radius 指定圆弧的半径，范围：0~255
  * 参    数：StartAngle 指定圆弧的起始角度，范围：-180~180
  *           水平向右为0度，水平向左为180度或-180度，下方为正数，上方为负数，顺时针旋转
  * 参    数：EndAngle 指定圆弧的终止角度，范围：-180~180
  *           水平向右为0度，水平向左为180度或-180度，下方为正数，上方为负数，顺时针旋转
  * 参    数：IsFilled 指定圆弧是否填充，填充后为扇形
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
  * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
  */
void xOLED_DrawArc(uint8_t X, uint8_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle, uint8_t IsFilled)
{
	int16_t x, y, d, j;
	
	/*此函数借用Bresenham算法画圆的方法*/
	
	d = 1 - Radius;
	x = 0;
	y = Radius;
	
	/*在画圆的每个点时，判断指定点是否在指定角度内，在，则画点，不在，则不做处理*/
	if (xOLED_IsInAngle(x, y, StartAngle, EndAngle))	{xOLED_DrawPoint(X + x, Y + y);}
	if (xOLED_IsInAngle(-x, -y, StartAngle, EndAngle)) {xOLED_DrawPoint(X - x, Y - y);}
	if (xOLED_IsInAngle(y, x, StartAngle, EndAngle)) {xOLED_DrawPoint(X + y, Y + x);}
	if (xOLED_IsInAngle(-y, -x, StartAngle, EndAngle)) {xOLED_DrawPoint(X - y, Y - x);}
	
	if (IsFilled)	//指定圆弧填充
	{
		/*遍历起始点Y坐标*/
		for (j = -y; j < y; j ++)
		{
			/*在填充圆的每个点时，判断指定点是否在指定角度内，在，则画点，不在，则不做处理*/
			if (xOLED_IsInAngle(0, j, StartAngle, EndAngle)) {xOLED_DrawPoint(X, Y + j);}
		}
	}
	
	while (x < y)		//遍历X轴的每个点
	{
		x ++;
		if (d < 0)		//下一个点在当前点东方
		{
			d += 2 * x + 1;
		}
		else			//下一个点在当前点东南方
		{
			y --;
			d += 2 * (x - y) + 1;
		}
		
		/*在画圆的每个点时，判断指定点是否在指定角度内，在，则画点，不在，则不做处理*/
		if (xOLED_IsInAngle(x, y, StartAngle, EndAngle)) {xOLED_DrawPoint(X + x, Y + y);}
		if (xOLED_IsInAngle(y, x, StartAngle, EndAngle)) {xOLED_DrawPoint(X + y, Y + x);}
		if (xOLED_IsInAngle(-x, -y, StartAngle, EndAngle)) {xOLED_DrawPoint(X - x, Y - y);}
		if (xOLED_IsInAngle(-y, -x, StartAngle, EndAngle)) {xOLED_DrawPoint(X - y, Y - x);}
		if (xOLED_IsInAngle(x, -y, StartAngle, EndAngle)) {xOLED_DrawPoint(X + x, Y - y);}
		if (xOLED_IsInAngle(y, -x, StartAngle, EndAngle)) {xOLED_DrawPoint(X + y, Y - x);}
		if (xOLED_IsInAngle(-x, y, StartAngle, EndAngle)) {xOLED_DrawPoint(X - x, Y + y);}
		if (xOLED_IsInAngle(-y, x, StartAngle, EndAngle)) {xOLED_DrawPoint(X - y, Y + x);}
		
		if (IsFilled)	//指定圆弧填充
		{
			/*遍历中间部分*/
			for (j = -y; j < y; j ++)
			{
				/*在填充圆的每个点时，判断指定点是否在指定角度内，在，则画点，不在，则不做处理*/
				if (xOLED_IsInAngle(x, j, StartAngle, EndAngle)) {xOLED_DrawPoint(X + x, Y + j);}
				if (xOLED_IsInAngle(-x, j, StartAngle, EndAngle)) {xOLED_DrawPoint(X - x, Y + j);}
			}
			
			/*遍历两侧部分*/
			for (j = -x; j < x; j ++)
			{
				/*在填充圆的每个点时，判断指定点是否在指定角度内，在，则画点，不在，则不做处理*/
				if (xOLED_IsInAngle(-y, j, StartAngle, EndAngle)) {xOLED_DrawPoint(X - y, Y + j);}
				if (xOLED_IsInAngle(y, j, StartAngle, EndAngle)) {xOLED_DrawPoint(X + y, Y + j);}
			}
		}
	}
}

/*********************功能函数*/
void xOLED_ShowImage(uint8_t X, uint8_t Y0, uint8_t Width, uint8_t Height, const uint8_t *Image,strings_show_Mode mode)
{
	int8_t Y = (int8_t)Y0; // XY值为负数时,只要图片还有部分在屏幕内显示,就还是有意义的;

	uint8_t i, j;
	/*参数检查，保证指定图像不会超出屏幕范围*/
	if (X > 127)
	{
		return;
	} // 如果X大于127则打印无意义,故无需打印

	uint8_t k = 0, l = 0, temp_Height=Height; //(创建Y为负数相关变量)
	if (Y < 0)						   // 如果Y小于0, 则需打印图片位于屏幕内的部分;
	{
		temp_Height = Height; // 记录图片高度
		Height += Y;		  // 图片的高 减去Y轴绝对值
		k = (-Y - 1) / 8 + 1; // 图片的Byte行的下标偏移量;
		l = (-Y - 1) % 8 + 1; // Byte位移基	//(8 + Y % 8)%8;//		OLED_ShowNum(0, 56, l, 3, 6);
		Y = 0;				  // 图片仍然从屏幕Y0开始打印
		if ((int8_t)Height < 1)
		{
			return;
		} // 需打印的图片高小于1时,说明不需要打印;
	}
	else if (Y > 63)
	{
		return;
	} // 如果Y大于63则打印无意义,故无需打印

	/*将图像所在区域清空*/
	// xOLED_ClearArea(X, Y, Width, Height);

	/*遍历指定图像涉及的相关页*/
	/*(Height - 1) / 8 + 1的目的是Height / 8并向上取整*/
	uint8_t Height_ceil = (Height - 1) / 8 + 1;

	for (j = 0; j < Height_ceil; j++) // 以OLED_DisplayBuf行下标遍历,(图像涉及的相关页)
	{
		/*遍历指定图像涉及的相关列*/
		for (i = 0; i < Width; i++)
		{
			/*超出边界，则跳过显示*/
			if (X + i > 127)
			{
				break;
			}
			if (Y / 8 + j > 7)
			{
				return;
			}

			if (k) // 以一行OLED_DisplayBuf行下标为基础, 取两行图像Byte, 根据位移基放置;
			{
				/*显示上一Byte图像在当前页的内容*/
				if (mode == PerspectiveMode) {
					xOLED_Buffer[Y / 8 + j][X + i] |= Image[(j + k - 1) * Width + i] >> ((l));
				}else if(mode == RecoverMode){
					xOLED_Buffer[Y / 8 + j][X + i] = Image[(j + k - 1) * Width + i] >> ((l));
				}else if (mode == UnderlineMode) {
					xOLED_Buffer[Y / 8 + j][X + i] |= (Image[(j + k - 1) * Width + i]|0x80) >> ((l));
				}else if(mode == InversMode){
					xOLED_Buffer[Y / 8 + j][X + i] = (Image[(j + k - 1) * Width + i]^0xFF) >> ((l));
				}

				/*超出边界，则跳过显示*/
				/*使用continue的目的是，当前Byte超出图片时，上一Byte的后续内容还需要继续显示*/
				if ((j + k) * 8 >= temp_Height)
				{
					continue;
				} // 如果当前行Byte已经不属于图像,则不放置;

				/*显示当前Byte图像在当前页的内容*/
				if (mode == PerspectiveMode) {
					xOLED_Buffer[Y / 8 + j][X + i] |= Image[(j + k) * Width + i] << (8 - (l));
				}else if(mode == RecoverMode){
					xOLED_Buffer[Y / 8 + j][X + i] = Image[(j + k) * Width + i] << (8 - (l));
				}else if (mode == UnderlineMode) {
					xOLED_Buffer[Y / 8 + j][X + i] |= (Image[(j + k) * Width + i]|0x80) << (8 - (l));
				}else if(mode == InversMode){
					xOLED_Buffer[Y / 8 + j][X + i] = (Image[(j + k) * Width + i]^0xFF) << (8 - (l));
				}
			}

			else // 以一行图像Byte为基础, 放于两行OLED_DisplayBuf行之间;
			{
				/*显示图像在当前页的内容*/
				// xOLED_Buffer[Y / 8 + j][X + i] |= Image[(j)*Width + i] << ((Y) % 8);
				if (mode == PerspectiveMode) {
					xOLED_Buffer[Y / 8 + j][X + i] |= Image[(j)*Width + i] << ((Y) % 8);
				}else if(mode == RecoverMode){
					xOLED_Buffer[Y / 8 + j][X + i] = Image[(j)*Width + i] << ((Y) % 8);
				}else if (mode == UnderlineMode) {
					xOLED_Buffer[Y / 8 + j][X + i] |= (Image[(j)*Width + i]|0x80) << ((Y) % 8);
				}else if(mode == InversMode){
					xOLED_Buffer[Y / 8 + j][X + i] = (Image[(j)*Width + i]^0xFF) << ((Y) % 8);
				}
				/*超出边界，则跳过显示*/
				/*使用continue的目的是，下一页超出边界时，上一页的后续内容还需要继续显示*/
				if (Y / 8 + j + 1 > 7)
				{
					continue;
				}

				/*显示图像在下一页的内容*/
				xOLED_Buffer[Y / 8 + j + 1][X + i] |= Image[(j)*Width + i] >> (8 - (Y) % 8);
				if (mode == PerspectiveMode) {
					xOLED_Buffer[Y / 8 + j + 1][X + i] |= Image[(j)*Width + i] >> (8 - (Y) % 8);
				}else if(mode == RecoverMode){
					xOLED_Buffer[Y / 8 + j + 1][X + i] = Image[(j)*Width + i] >> (8 - (Y) % 8);
				}else if (mode == UnderlineMode) {
					xOLED_Buffer[Y / 8 + j + 1][X + i] |= (Image[(j)*Width + i]|0x80) >> (8 - (Y) % 8);
				}else if(mode == InversMode){
					xOLED_Buffer[Y / 8 + j + 1][X + i] |= (Image[(j)*Width + i]^0xFF) >> (8 - (Y) % 8);
				}
			}
		}
	}
}

/**
 * 函    数：OLED显示字符串
 * 参    数：X 指定字符串左上角的横坐标，范围：0~127
 * 参    数：Y 指定字符串左上角的纵坐标，范围：0~63
 * 参    数：String 指定要显示的字符串，范围：字库字符组成的字符串
 * 参    数：FontSize 指定字体大小
 *           范围：OLED_8X16		宽8像素，高16像素
 *                 OLED_6X8		宽6像素，高8像素
 * 返 回 值：无
 * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
 */
void OLED_ShowString(uint8_t X, uint8_t Y, char *String, uint8_t FontSize,strings_show_Mode mode) // 中英文打印;
{
	uint8_t i = 0, len = 0;
	while (String[i] != '\0') // 遍历字符串的每个字符
	{
		if (String[i] == '\n')
		{
			Y += (FontSize == 8) ? 16 : 8;
			len = 0;
			i++;
		} // 兼容换行符
		if (X + (len + 1) * FontSize > 128)
		{
			Y += (FontSize == 8) ? 16 : 8;
			len = 0;
		} // 超出屏幕自动换行
		if ((int8_t)Y > 64)
		{
			return;
		} //

		if (String[i] > '~') // 如果不属于英文字符
		{

		}
		else /*调用OLED_ShowChar函数，依次显示每个字符*/
		{
			xOLED_Show_Str(X + len * FontSize, Y, String[i], FontSize,mode);
			i++;
			len++;
		}
	}
}

/**
 * 函    数：OLED区域显示字符串
 * 参    数：X 指定字符串左上角的横坐标，范围：0~127
 * 参    数：Y 指定字符串左上角的纵坐标，范围：0~63
 * 参    数：Width 指定区域宽度，范围：0~127
 * 参    数：Height 指定区域高度，范围：0~63
 * 参    数：String 指定要显示的字符串，范围：字库字符组成的字符串
 * 参    数：FontSize 指定字体大小
 *           范围：OLED_8X16		宽8像素，高16像素
 *                 OLED_6X8		宽6像素，高8像素
 * 返 回 值：无
 * 说    明：调用此函数后，要想真正地呈现在屏幕上，还需调用更新函数
 */
uint8_t OLED_ShowStringArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, char *String, uint8_t FontSize,uint8_t mode) // 区域打印打印;
{
	uint8_t i = 0, len = 0;
	while (String[i] != '\0') // 遍历字符串的每个字符
	{
		if (String[i] == '\n') // 兼容换行符
		{
			Y += (FontSize == 8) ? 16 : 8;
			Height -= (FontSize == 8) ? 16 : 8;
			if (Height < ((FontSize == 8) ? 16 : 8))
			{
				break;
			}

			len = 0;
			i++;
		}

		if ((len + 1) * FontSize > Width) // 超出屏幕自动换行
		{
			Y += (FontSize == 8) ? 16 : 8;
			Height -= (FontSize == 8) ? 16 : 8;
			if (Height < ((FontSize == 8) ? 16 : 8))
			{
				break;
			}

			len = 0;
		}

		if (String[i] > '~') // 如果不属于英文字符
		{

		}
		else /*调用OLED_ShowChar函数，依次显示每个字符*/
		{
			xOLED_Show_Str(X + len * FontSize, Y, String[i],FontSize,mode);
			i++;
			len++;
		}
	}
	return len;
}



void xOLED_Show_Str(uint8_t x,uint8_t y,uint8_t str,uint8_t font,uint8_t mode)
{
	if (font == _FONT_12X16)		//字体为宽8像素，高16像素
	{
		/*将ASCII字模库OLED_F8x16的指定数据以8*16的图像格式显示*/
		xOLED_ShowImage(x, y, 12, 16, font_12x16[str],mode);
	}else{
		/*将ASCII字模库OLED_F6x8的指定数据以6*8的图像格式显示*/
		xOLED_ShowImage(x, y, 6, 8, font_6x8[str],mode);
	}
}
void xOLED_Show_Strings(uint8_t x,uint8_t y,char* strings,uint8_t font,uint8_t mode)
{
    char* str = strings;
    uint8_t str_vaule;
    uint8_t offset = 0;
    while (*str != 0) {
        str_vaule = *str;
        if ( str_vaule != '\n') {
            if (font == USE_FONT_12X16) {
                xOLED_Show_Str(x+(offset*12), y, *str,font,mode);
            }else {
                xOLED_Show_Str(x+(offset*6), y, *str,font,mode);
            }
            
            str++;
            offset++;
        }
    }

}

void xOLED_Printf(uint8_t x,uint8_t y,uint8_t FontSize,uint8_t mode,char *format,...)
{
    char str[22] = {0};
    va_list ap;					//使用ap保存变参变量
    va_start(ap,format);		//获取变参列表
    vsprintf(str,format,ap);	//将变参写入到格式化字符串中
    va_end(ap);					//释放变参结构体
    xOLED_Show_Strings(x,y,(char*)str,FontSize,mode);
}


void xOLED_SHOW_DOT(uint8_t x,uint8_t y,uint8_t offset)
{

    xOLED_Buffer[x][y] |= 0xC0>>offset; 
    xOLED_Buffer[x][y+1] |= 0xC0>>offset; 
}


