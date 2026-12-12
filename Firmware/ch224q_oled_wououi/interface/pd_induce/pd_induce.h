#ifndef __CH512_H__
#define __CH512_H__

#include "debug.h"
#include "pd_apdo.h"
#include "string.h"

/*  pd induce device use IIC */
// #define     __PD_CONTROL_GPIO
#define     __PD_CONTROL_IIC



#define CFG1_RCC    RCC_APB2Periph_GPIOB
#define CFG1_PORT   GPIOB
#define CFG1_PIN    GPIO_Pin_15

/* IO控制 */
#ifdef __PD_CONTROL_GPIO
//CFG2
#define CFG2_RCC    RCC_APB2Periph_GPIOC
#define CFG2_PORT   GPIOC
#define CFG2_PIN    GPIO_Pin_8
//CFG3
#define CFG3_RCC    RCC_APB2Periph_GPIOA
#define CFG3_PORT   GPIOA
#define CFG3_PIN    GPIO_Pin_8

#endif

/* I2C控制 */
#ifdef __PD_CONTROL_IIC
//CFG2
#define Soft_SCL_RCC    RCC_APB2Periph_GPIOC
#define Soft_SCL_PORT   GPIOC
#define Soft_SCL_PIN    GPIO_Pin_8
//CFG3
#define Soft_SDA_RCC    RCC_APB2Periph_GPIOA
#define Soft_SDA_PORT   GPIOA
#define Soft_SDA_PIN    GPIO_Pin_8


#define DELAY_NOP   {asm("NOP");asm("NOP");asm("NOP");}


#endif

#include "reg_ch224a_ch224q.h"
#include "pd_prot.h"


void xWriteReg(uint8_t SlaveAddress,uint8_t RegAddress, uint8_t Data);
void xWriteReg_Len(uint8_t SlaveAddress,uint8_t RegAddress, uint8_t* Data,uint8_t len);
uint8_t xReadReg(uint8_t SlaveAddress,uint8_t RegAddress);
void xReadReg_Len(uint8_t SlaveAddress,uint8_t RegAddress,uint8_t *DataBuf,uint8_t len);






void IIC_ReadFlag(void);
void IIC_ReadMaxCurr(void);
void IIC_WriteVolt(VOLT_ENUM Volt);

/* Source capabilities cache. Count is zero after empty/failed reads. */
extern uint32_t rxSrcCap[CH224_PDO_MAX];
extern uint8_t rxSrcCapCnt;
#define CH224_CAP_OK 0
#define CH224_CAP_EMPTY 1
#define CH224_CAP_IO_ERROR 2
#define CH224_CAP_INVALID 3
uint8_t IIC_SrcCapStatus(void);
/* PDO index is zero based; only supported fixed voltages can be requested. */
uint8_t IIC_RequestFixedPDO(uint8_t index);
uint8_t IIC_RequestAPDO(uint8_t index, uint16_t target_mv);
void IIC_ReadSrcCap(void);



uint8_t checkVoltReq(uint8_t Volt);



uint8_t IO_Change_Volt( VOLT_ENUM volt);

uint8_t CH224_initial(void);
#endif