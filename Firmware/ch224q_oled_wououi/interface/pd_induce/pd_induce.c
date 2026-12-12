#include "pd_induce.h"




#ifdef __PD_CONTROL_GPIO
/***************** IO Control Handing *****************/
uint8_t IO_Change_Volt( VOLT_ENUM volt)
{
    uint8_t ReqV;
    switch (volt) {
        
        case VOLT_5V:
            GPIO_WriteBit(CFG1_PORT, CFG1_PIN,1);
            GPIO_WriteBit(CFG2_PORT, CFG2_PIN,0);
            GPIO_WriteBit(CFG3_PORT, CFG3_PIN,0);
            ReqV = 5;
            break;
        case VOLT_9V:
            GPIO_WriteBit(CFG1_PORT, CFG1_PIN,0);
            GPIO_WriteBit(CFG2_PORT, CFG2_PIN,0);
            GPIO_WriteBit(CFG3_PORT, CFG3_PIN,0);
            ReqV = 9; 
            break;
        case VOLT_12V:
            GPIO_WriteBit(CFG1_PORT, CFG1_PIN,0);
            GPIO_WriteBit(CFG2_PORT, CFG2_PIN,0);
            GPIO_WriteBit(CFG3_PORT, CFG3_PIN,1);
            ReqV = 12;
            break;
        case VOLT_20V:
            GPIO_WriteBit(CFG1_PORT, CFG1_PIN,0);
            GPIO_WriteBit(CFG2_PORT, CFG2_PIN,1);
            GPIO_WriteBit(CFG3_PORT, CFG3_PIN,1);
            ReqV = 20;
            break;
        case VOLT_28V:
            GPIO_WriteBit(CFG1_PORT, CFG1_PIN,0);
            GPIO_WriteBit(CFG2_PORT, CFG2_PIN,1);
            GPIO_WriteBit(CFG3_PORT, CFG3_PIN,0);
            ReqV = 28;
            break;
        default:
            ReqV = 66;
            printf("No Req Info!\n");
    }
    return ReqV;
}
#endif

#ifdef __PD_CONTROL_IIC
/***************** IIC Control Handing *****************/
__attribute__ ((aligned(4))) uint8_t _Srccapbuf[48];

uint32_t rxSrcCap[CH224_PDO_MAX];
uint8_t  rxSrcCapCnt;

/*硬件层*/

static void I2C_W_SCL(uint8_t BitValue)
{
	GPIO_WriteBit(Soft_SCL_PORT, Soft_SCL_PIN, (BitAction)BitValue);		//根据BitValue，设置SCL引脚的电平
	Delay_Us(2);												                //延时10us，防止时序频率超过要求
}
 
/**
  * 函    数：I2C写SDA引脚电平
  * 参    数：BitValue 协议层传入的当前需要写入SDA的电平，范围0~0xFF
  * 返 回 值：无
  * 注意事项：此函数需要用户实现内容，当BitValue为0时，需要置SDA为低电平，当BitValue非0时，需要置SDA为高电平
  */
static void I2C_W_SDA(uint8_t BitValue)
{
	GPIO_WriteBit(Soft_SDA_PORT, Soft_SDA_PIN, (BitAction)BitValue);		//根据BitValue，设置SDA引脚的电平，BitValue要实现非0即1的特性
	Delay_Us(2);												//延时10us，防止时序频率超过要求
}
 
/**
  * 函    数：I2C读SDA引脚电平
  * 参    数：无
  * 返 回 值：协议层需要得到的当前SDA的电平，范围0~1
  * 注意事项：此函数需要用户实现内容，当前SDA为低电平时，返回0，当前SDA为高电平时，返回1
  */
static uint8_t I2C_R_SDA(void)
{
	uint8_t BitValue;
	BitValue = GPIO_ReadInputDataBit(Soft_SDA_PORT, Soft_SDA_PIN);		//读取SDA电平
	Delay_Us(2);												//延时10us，防止时序频率超过要求
	return BitValue;											//返回SDA电平
}
 
/*协议层*/
 
/**
  * 函    数：I2C起始
  * 参    数：无
  * 返 回 值：无
  */
void I2C_Start(void)
{
	I2C_W_SDA(1);							//释放SDA，确保SDA为高电平
	I2C_W_SCL(1);							//释放SCL，确保SCL为高电平
	I2C_W_SDA(0);							//在SCL高电平期间，拉低SDA，产生起始信号
	I2C_W_SCL(0);							//起始后把SCL也拉低，即为了占用总线，也为了方便总线时序的拼接
}
 
/**
  * 函    数：I2C终止
  * 参    数：无
  * 返 回 值：无
  */
void I2C_Stop(void)
{
	I2C_W_SDA(0);							//拉低SDA，确保SDA为低电平
	I2C_W_SCL(1);							//释放SCL，使SCL呈现高电平
	I2C_W_SDA(1);							//在SCL高电平期间，释放SDA，产生终止信号
}
 
/**
  * 函    数：I2C发送一个字节
  * 参    数：Byte 要发送的一个字节数据，范围：0x00~0xFF
  * 返 回 值：无
  */
void I2C_SendByte(uint8_t Byte)
{
	uint8_t i;
	for (i = 0; i < 8; i ++)				//循环8次，主机依次发送数据的每一位
	{
		I2C_W_SDA(Byte & (0x80 >> i));	//使用掩码的方式取出Byte的指定一位数据并写入到SDA线
		I2C_W_SCL(1);						//释放SCL，从机在SCL高电平期间读取SDA
		I2C_W_SCL(0);						//拉低SCL，主机开始发送下一位数据
	}
}
 
/**
  * 函    数：I2C接收一个字节
  * 参    数：无
  * 返 回 值：接收到的一个字节数据，范围：0x00~0xFF
  */
uint8_t I2C_ReceiveByte(void)
{
	uint8_t i, Byte = 0x00;					//定义接收的数据，并赋初值0x00，此处必须赋初值0x00，后面会用到
	I2C_W_SDA(1);							//接收前，主机先确保释放SDA，避免干扰从机的数据发送
	for (i = 0; i < 8; i ++)				//循环8次，主机依次接收数据的每一位
	{
		I2C_W_SCL(1);						//释放SCL，主机机在SCL高电平期间读取SDA
		if (I2C_R_SDA() == 1){Byte |= (0x80 >> i);}	//读取SDA数据，并存储到Byte变量
														//当SDA为1时，置变量指定位为1，当SDA为0时，不做处理，指定位为默认的初值0
		I2C_W_SCL(0);						//拉低SCL，从机在SCL低电平期间写入SDA
	}
	return Byte;							//返回接收到的一个字节数据
}
 
/**
  * 函    数：I2C发送应答位
  * 参    数：Byte 要发送的应答位，范围：0~1，0表示应答，1表示非应答
  * 返 回 值：无
  */
void I2C_SendAck(uint8_t AckBit)
{
	I2C_W_SDA(AckBit);					//主机把应答位数据放到SDA线
	I2C_W_SCL(1);							//释放SCL，从机在SCL高电平期间，读取应答位
	I2C_W_SCL(0);							//拉低SCL，开始下一个时序模块
}
 
/**
  * 函    数：I2C接收应答位
  * 参    数：无
  * 返 回 值：接收到的应答位，范围：0~1，0表示应答，1表示非应答
  */
uint8_t I2C_ReceiveAck(void)
{
	uint8_t AckBit;							//定义应答位变量
	I2C_W_SDA(1);							//接收前，主机先确保释放SDA，避免干扰从机的数据发送
	I2C_W_SCL(1);							//释放SCL，主机机在SCL高电平期间读取SDA
	AckBit = I2C_R_SDA();					//将应答位存储到变量里
	I2C_W_SCL(0);							//拉低SCL，开始下一个时序模块
	return AckBit;							//返回定义应答位变量
}

/*用户层*/

void xWriteReg(uint8_t SlaveAddress,uint8_t RegAddress, uint8_t Data)
{
	I2C_Start();						//I2C起始
	I2C_SendByte(SlaveAddress);	//发送从机地址，读写位为0，表示即将写入
	I2C_ReceiveAck();					//接收应答
	I2C_SendByte(RegAddress);			//发送寄存器地址
	I2C_ReceiveAck();					//接收应答
	I2C_SendByte(Data);				//发送要写入寄存器的数据
	I2C_ReceiveAck();					//接收应答
	I2C_Stop();						//I2C终止
}

void xWriteReg_Len(uint8_t SlaveAddress,uint8_t RegAddress, uint8_t* Data,uint8_t len)
{
	I2C_Start();						//I2C起始
	I2C_SendByte(SlaveAddress);	//发送从机地址，读写位为0，表示即将写入
	I2C_ReceiveAck();					//接收应答
	I2C_SendByte(RegAddress);			//发送寄存器地址
	I2C_ReceiveAck();					//接收应答
    for (uint8_t i=0; i<len; i++) {
        I2C_SendByte(*Data);				//发送要写入寄存器的数据
	    I2C_ReceiveAck();					//接收应答
        Data++;
    }
	

	I2C_Stop();						//I2C终止
}


uint8_t xReadReg(uint8_t SlaveAddress,uint8_t RegAddress)
{
	uint8_t Data;
	
	I2C_Start();						//I2C起始
	I2C_SendByte(SlaveAddress);	//发送从机地址，读写位为0，表示即将写入
	I2C_ReceiveAck();					//接收应答
	I2C_SendByte(RegAddress);			//发送寄存器地址
	I2C_ReceiveAck();					//接收应答
	
	I2C_Start();						//I2C重复起始
	I2C_SendByte(SlaveAddress | 0x01);	//发送从机地址，读写位为1，表示即将读取
	I2C_ReceiveAck();					//接收应答
	Data = I2C_ReceiveByte();			//接收指定寄存器的数据
	I2C_SendAck(1);					//发送应答，给从机非应答，终止从机的数据输出
	I2C_Stop();						//I2C终止
	
	return Data;
}

void xReadReg_Len(uint8_t SlaveAddress,uint8_t RegAddress,uint8_t *DataBuf,uint8_t len)
{
	
	I2C_Start();						//I2C起始
	I2C_SendByte(SlaveAddress);	//发送从机地址，读写位为0，表示即将写入
	I2C_ReceiveAck();					//接收应答
	I2C_SendByte(RegAddress);			//发送寄存器地址
	I2C_ReceiveAck();					//接收应答
	
	I2C_Start();						//I2C重复起始
	I2C_SendByte(SlaveAddress | 0x01);	//发送从机地址，读写位为1，表示即将读取
	I2C_ReceiveAck();					//接收应答
    for (uint8_t i=0; i<len-1; i++) {
        *DataBuf = I2C_ReceiveByte();			//接收指定寄存器的数据
        I2C_SendAck(0);					//发送应答，给从机非应答，终止从机的数据输出
        DataBuf++;
    }
	*DataBuf = I2C_ReceiveByte();			//接收指定寄存器的数据
	I2C_SendAck(1);					//发送应答，给从机非应答，终止从机的数据输出
	
	I2C_Stop();						//I2C终止
	
}

/*交互层*/

void IIC_ReadFlag(void)
{

    printf("flag=%02x\r\n", xReadReg(CH224_ADDRESS, CH224_I2C_FLAG));
}



void IIC_ReadMaxCurr(void)
{

    printf("curr=%d\r\n", (xReadReg(CH224_ADDRESS, CH224_CURR_DATA)) * 50 );
}


void IIC_WriteVolt(VOLT_ENUM Volt)
{
    if(Volt > VOLT_AVS )
    {printf("no req!\r\n");    return ;}

    xWriteReg(CH224_ADDRESS, CH224_VOLT_DATA, Volt);
}


/* Checked transactions keep a disconnected device from becoming seven fake PDOs. */
static uint8_t srcCapStatus = CH224_CAP_EMPTY;
static uint8_t ReadSrcCapChecked(void)
{
    I2C_Start();
    I2C_SendByte(CH224_ADDRESS);
    if(I2C_ReceiveAck()) goto failed;
    I2C_SendByte(CH224_SRCCAP_BUF);
    if(I2C_ReceiveAck()) goto failed;
    I2C_Start();
    I2C_SendByte(CH224_ADDRESS | 1);
    if(I2C_ReceiveAck()) goto failed;
    for(uint8_t i=0;i<sizeof(_Srccapbuf);++i) {
        _Srccapbuf[i]=I2C_ReceiveByte();
        I2C_SendAck(i==sizeof(_Srccapbuf)-1);
    }
    I2C_Stop(); return 1;
failed:
    I2C_Stop(); return 0;
}
uint8_t IIC_SrcCapStatus(void) { return srcCapStatus; }
void IIC_ReadSrcCap(void)
{
    rxSrcCapCnt=0;
    memset(rxSrcCap,0,sizeof(rxSrcCap));
    memset(_Srccapbuf,0,sizeof(_Srccapbuf));
    if(!ReadSrcCapChecked()) { srcCapStatus=CH224_CAP_IO_ERROR; return; }
    uint16_t header=(uint16_t)_Srccapbuf[0] | ((uint16_t)_Srccapbuf[1]<<8);
    uint8_t count=(header>>12)&7u, offset=2;
    uint8_t extended=(header&0x8000u)!=0;
    if(extended) {
        uint16_t ext=(uint16_t)_Srccapbuf[2] | ((uint16_t)_Srccapbuf[3]<<8);
        uint16_t bytes=ext&0x1ffu;
        /* EPR_Source_Capabilities (0x11), assembled data, not a chunk request.
         * This parser consumes a CH224 register snapshot, not USB PD wire packets.
         * Reject nonzero chunk indices and sizes exceeding the available window.
         */
        if((header&31u)!=17u || (ext&0x7c00u) || !bytes || bytes>44u || bytes%4u) {
            srcCapStatus=CH224_CAP_INVALID; return;
        }
        count=bytes/4u; offset=4;
    } else {
        if(count==0) { srcCapStatus=CH224_CAP_EMPTY; return; }
        if((header&31u)!=1u) { srcCapStatus=CH224_CAP_INVALID; return; }
    }
    uint8_t actual=0;
    for(uint8_t i=0;i<count;++i) {
        const uint8_t *p=&_Srccapbuf[offset+4*i];
        uint32_t raw=(uint32_t)p[0] | ((uint32_t)p[1]<<8) |
                     ((uint32_t)p[2]<<16) | ((uint32_t)p[3]<<24);
        /* EPR capabilities may pad unused SPR positions with zero PDOs. */
        if(extended && i>0 && raw==0) continue;
        rxSrcCap[actual++]=raw;
    }
    /* A PD Source_Capabilities message starts with its fixed 5 V PDO. */
    if((rxSrcCap[0]>>30)!=0 || ((rxSrcCap[0]>>10)&1023u)!=100u || !(rxSrcCap[0]&1023u)) {
        memset(rxSrcCap,0,sizeof(rxSrcCap)); srcCapStatus=CH224_CAP_INVALID; return;
    }
    rxSrcCapCnt=actual; srcCapStatus=CH224_CAP_OK;
    /* Reading is read-only. Voltage changes require explicit confirmation. */
}
static uint8_t WriteRegChecked(uint8_t reg, uint8_t value)
{
    I2C_Start(); I2C_SendByte(CH224_ADDRESS);
    if(I2C_ReceiveAck()) goto failed;
    I2C_SendByte(reg);
    if(I2C_ReceiveAck()) goto failed;
    I2C_SendByte(value);
    if(I2C_ReceiveAck()) goto failed;
    I2C_Stop(); return 1;
failed:
    I2C_Stop(); return 0;
}
uint8_t IIC_RequestAPDO(uint8_t index, uint16_t target_mv)
{
    uint16_t lo,hi,units;
    uint8_t mode;
    if(srcCapStatus!=CH224_CAP_OK || index>=rxSrcCapCnt ||
       !CH224_APDORange(rxSrcCap[index],&lo,&hi,&mode) ||
       target_mv<lo || target_mv>hi || target_mv%CH224_TARGET_STEP_MV) return 0;
    units=target_mv/CH224_TARGET_STEP_MV;
    if(mode==VOLT_PPS) {
        if(!WriteRegChecked(CH224_PPS_VOLT,(uint8_t)units)) return 0;
    } else {
        /* V2.1: low byte first, then high seven bits plus enable. */
        if(!WriteRegChecked(CH224_AVS_VOLT_L,(uint8_t)units)) return 0;
        if(!WriteRegChecked(CH224_AVS_VOLT_H,(uint8_t)((units>>8)|0x80u))) return 0;
    }
    /* Explicitly select mode after configuration. Repeating mode selection is
     * intentional: firmware does not assume a previous write survived detach.
     * No subsequent write is attempted after a NACK.
     */
    return WriteRegChecked(CH224_VOLT_DATA,mode);
}
uint8_t IIC_RequestFixedPDO(uint8_t index)
{
    uint8_t command;
    if(srcCapStatus!=CH224_CAP_OK || index>=rxSrcCapCnt || (rxSrcCap[index]>>30)!=0) return 0;
    switch(((rxSrcCap[index]>>10)&1023u)*50u) {
        case 5000: command=VOLT_5V; break;
        case 9000: command=VOLT_9V; break;
        case 12000: command=VOLT_12V; break;
        case 15000: command=VOLT_15V; break;
        case 20000: command=VOLT_20V; break;
        case 28000: command=VOLT_28V; break;
        default: return 0;
    }
    I2C_Start(); I2C_SendByte(CH224_ADDRESS);
    if(I2C_ReceiveAck()) goto failed;
    I2C_SendByte(CH224_VOLT_DATA);
    if(I2C_ReceiveAck()) goto failed;
    I2C_SendByte(command);
    if(I2C_ReceiveAck()) goto failed;
    I2C_Stop(); return 1;
failed:
    I2C_Stop(); return 0;
}

uint8_t checkVoltReq(uint8_t Volt)
{
    uint8_t back_volt;

    switch (Volt) {
        case VOLT_5V:
        back_volt = 5;
        break;

        case VOLT_9V:
        back_volt = 9;
        break;

        case VOLT_12V:
        back_volt = 12;
        break;

        case VOLT_15V:
        back_volt = 15;
        break;

        case VOLT_20V:
        back_volt = 20;
        break;

        case VOLT_28V:
        back_volt = 28;
        break;

        case VOLT_PPS:
        back_volt = 66;
        break;

        case VOLT_AVS:
        back_volt = 88;
        break;

        default:
        back_volt = 99;
        break;
    }

    return back_volt;
}


















#endif



/***************** Initial Handing *****************/
uint8_t CH224_initial(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

#ifdef __PD_CONTROL_GPIO

    RCC_APB2PeriphClockCmd(CFG1_RCC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = CFG1_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(CFG1_PORT, &GPIO_InitStructure);



    RCC_APB2PeriphClockCmd(CFG2_RCC | CFG3_RCC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = CFG2_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(CFG2_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = CFG3_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(CFG3_PORT, &GPIO_InitStructure);

    IO_Change_Volt( VOLT_5V );
#endif

#ifdef __PD_CONTROL_IIC
    // GPIO_WriteBit(CFG1_PORT, CFG1_PIN,1);

    RCC_APB2PeriphClockCmd(Soft_SCL_RCC | Soft_SDA_RCC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = Soft_SCL_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(Soft_SCL_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = Soft_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(Soft_SDA_PORT, &GPIO_InitStructure);
    I2C_W_SDA(1);
    I2C_W_SCL(1);
    /* Request 5 V after the I2C pins are ready. */
    for(unsigned attempt=1; attempt<=6; ++attempt) {
        if(attempt>1) Delay_Ms(20);
        if(WriteRegChecked(CH224_VOLT_DATA, VOLT_5V)) {
            printf("CH224 5V ACK attempt %u\r\n",attempt);
            return 1;
        }
    }
    printf("CH224 5V NACK after 6 attempts\r\n");
    return 0;
#else
    return 1;
#endif
}