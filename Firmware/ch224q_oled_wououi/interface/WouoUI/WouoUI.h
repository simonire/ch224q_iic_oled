#ifndef WOUOUI_H
#define WOUOUI_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {
    WOUOUI_PREV=0, WOUOUI_NEXT, WOUOUI_CLICK, WOUOUI_BACK, WOUOUI_NONE=255
} WouoUI_Event;
void WouoUI_Init(void);
/* Call repeatedly from the main loop with a monotonic millisecond clock. */
void WouoUI_Process(uint32_t now_ms);
void WouoUI_Input(WouoUI_Event event);
#ifdef __cplusplus
}
#endif
#endif
