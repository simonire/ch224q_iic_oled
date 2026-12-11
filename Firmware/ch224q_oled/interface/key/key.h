#ifndef __KEY_H__
#define __KEY_H__




#define NDO_NUM     5







/* KEY°´¼ü */
//  #
#define KEYKick_PORT            GPIOA
#define KEYKick_PIN             GPIO_Pin_5
#define KEYKick_EXTI            EXTI_Line5

//  ¡ú
#define KEYR_PORT               GPIOA
#define KEYR_PIN                GPIO_Pin_6
#define KEYR_EXTI               EXTI_Line6

//  ¡û
#define KEYL_PORT               GPIOA
#define KEYL_PIN                GPIO_Pin_7
#define KEYKL_EXTI              EXTI_Line7







extern volatile uint8_t Req_Cnt;
extern volatile uint8_t fReq;




void key_initial(void);


#endif