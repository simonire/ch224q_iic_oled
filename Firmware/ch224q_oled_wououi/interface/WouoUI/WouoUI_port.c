#include "WouoUI_port.h"
#include "WouoUI.h"
#include "debug.h"
#include "pd_induce.h"
#include "WouoUI_pd.h"
#include <string.h>
extern void OLED_Init(void);
static volatile uint32_t milliseconds;
static struct { uint8_t raw, stable; uint32_t changed, down, repeat; bool held; } keys[3];
void TIM6_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void TIM6_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM6,TIM_IT_Update)!=RESET){
        TIM_ClearITPendingBit(TIM6,TIM_IT_Update); ++milliseconds;
    }
}
uint32_t WouoUI_PortMillis(void){return milliseconds;}
void WouoUI_PortInit(void)
{
    GPIO_InitTypeDef gpio={0}; TIM_TimeBaseInitTypeDef timer={0}; RCC_ClocksTypeDef clocks;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
    gpio.GPIO_Pin=GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7; gpio.GPIO_Mode=GPIO_Mode_IPU;
    GPIO_Init(GPIOA,&gpio);
    memset(keys,0,sizeof(keys)); milliseconds=0;
    RCC_GetClocksFreq(&clocks);
    /* APB1 timer clock is doubled whenever APB1 is prescaled. */
    uint32_t hz=clocks.PCLK1_Frequency;
    if(clocks.PCLK1_Frequency!=clocks.HCLK_Frequency)hz*=2;
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6,ENABLE);
    TIM_Cmd(TIM6,DISABLE);
    timer.TIM_Prescaler=hz/1000000u-1; timer.TIM_Period=1000-1;
    timer.TIM_CounterMode=TIM_CounterMode_Up; timer.TIM_ClockDivision=TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM6,&timer); TIM_ClearITPendingBit(TIM6,TIM_IT_Update);
    TIM_ITConfig(TIM6,TIM_IT_Update,ENABLE); NVIC_EnableIRQ(TIM6_IRQn); TIM_Cmd(TIM6,ENABLE);
    OLED_Init();
    WouoUI_PDStartup(CH224_initial());
}
uint8_t WouoUI_PortPollKeys(uint32_t now,uint16_t debounce,uint16_t hold)
{
    static const uint16_t pins[3]={GPIO_Pin_7,GPIO_Pin_6,GPIO_Pin_5};
    uint8_t event=WOUOUI_NONE;
    if(debounce<10)debounce=10;
    if(hold<100)hold=100;
    for(unsigned i=0;i<3;++i){
        uint8_t down=GPIO_ReadInputDataBit(GPIOA,pins[i])==Bit_RESET;
        if(down!=keys[i].raw){keys[i].raw=down;keys[i].changed=now;}
        if(down!=keys[i].stable && (uint32_t)(now-keys[i].changed)>=debounce){
            keys[i].stable=down;
            if(down){keys[i].down=now;keys[i].repeat=now;keys[i].held=false;if(i<2)event=i;}
            else if(i==2&&!keys[i].held)event=WOUOUI_CLICK;
        }
        /* Hold a direction for 400 ms, then repeat every 100 ms. Raw release
         * stops repeats immediately; the next press still requires debounce.
         * Unsigned elapsed time also works across the millisecond wrap. */
        if(i<2 && down && keys[i].stable &&
           (uint32_t)(now-keys[i].down)>=400u &&
           (uint32_t)(now-keys[i].repeat)>=100u) {
            keys[i].repeat=now; event=i;
        }
        if(i==2&&keys[i].stable&&!keys[i].held&&(uint32_t)(now-keys[i].down)>=hold){
            keys[i].held=true;event=WOUOUI_BACK;
        }
    }
    return event;
}
__attribute__((weak)) bool WouoUI_PortLoad(uint8_t *data,uint16_t n){(void)data;(void)n;return false;}
__attribute__((weak)) bool WouoUI_PortSave(const uint8_t *data,uint16_t n){(void)data;(void)n;return false;}
__attribute__((weak)) bool WouoUI_PortReadADC(uint8_t channel,uint16_t *raw){(void)channel;(void)raw;return false;}
__attribute__((weak)) void WouoUI_PortHID(uint8_t function,bool increase,uint8_t keycode){(void)function;(void)increase;(void)keycode;}

uint8_t WouoUI_PortReadSrcCap(uint32_t raw[CH224_PDO_MAX], uint8_t *count)
{
    IIC_ReadSrcCap();
    *count=rxSrcCapCnt;
    memcpy(raw,rxSrcCap,sizeof(rxSrcCap));
    return IIC_SrcCapStatus();
}
bool WouoUI_PortRequestPDO(uint8_t index) { return IIC_RequestFixedPDO(index)!=0; }
__attribute__((weak)) bool WouoUI_PortReadVBUS(uint16_t *mv) { (void)mv; return false; }

bool WouoUI_PortRequestAPDO(uint8_t index, uint16_t target_mv) { return IIC_RequestAPDO(index,target_mv)!=0; }
