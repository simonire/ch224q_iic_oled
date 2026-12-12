#ifndef WOUOUI_PD_H
#define WOUOUI_PD_H
#include <stdint.h>
#include <stdbool.h>
typedef struct {
    uint32_t raw;
    uint16_t min_mv, max_mv, max_ma;
    uint8_t type; /* 0=fixed, 1=battery, 2=variable, 3=PPS, 4=EPR AVS, 5=other APDO, 6=SPR AVS */
    bool requestable;
} WouoUI_PDO;
bool WouoUI_PDDecode(uint32_t raw, WouoUI_PDO *pdo);
void WouoUI_PDStartup(uint8_t acknowledged);
void WouoUI_PDEnter(void);
/* Returns true on back. Called once per UI frame; event uses WouoUI_Event values. */
bool WouoUI_PDProcess(uint8_t event, bool dark_mode);
#endif
