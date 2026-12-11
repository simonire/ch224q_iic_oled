#ifndef __CH512_H__
#define __CH512_H__

#include "debug.h"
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

void IIC_ReadSrcCap(void);



uint8_t checkVoltReq(uint8_t Volt);



uint8_t IO_Change_Volt( VOLT_ENUM volt);

void CH224_initial(void);
#endif