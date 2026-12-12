#ifndef WOUOUI_PORT_H
#define WOUOUI_PORT_H
#include <stdint.h>
#include <stdbool.h>
#include "../pd_induce/pd_apdo.h"
void WouoUI_PortInit(void);
uint32_t WouoUI_PortMillis(void);
uint8_t WouoUI_PortPollKeys(uint32_t now, uint16_t debounce_ms, uint16_t hold_ms);
/* Optional hooks: override weak definitions in WouoUI_port.c.
 * Load/save must validate/store the complete blob atomically, with CRC/version.
 * ADC channels 0..9 correspond to A0..A7,B0,B1 in the upstream demo.
 * Default ADC is unavailable: never reconfigure pins shared by keys/PD.
 */
bool WouoUI_PortLoad(uint8_t *data, uint16_t length);
bool WouoUI_PortSave(const uint8_t *data, uint16_t length);
bool WouoUI_PortReadADC(uint8_t channel, uint16_t *raw12);
void WouoUI_PortHID(uint8_t function, bool increase, uint8_t keycode);
/* ReadSrcCap status values match pd_induce.h. */
enum { WOUOUI_PD_OK, WOUOUI_PD_EMPTY, WOUOUI_PD_IO_ERROR, WOUOUI_PD_INVALID };
uint8_t WouoUI_PortReadSrcCap(uint32_t raw[CH224_PDO_MAX], uint8_t *count);
bool WouoUI_PortRequestPDO(uint8_t zero_based_index);
bool WouoUI_PortRequestAPDO(uint8_t index, uint16_t target_mv);
/* Return true only for a valid, calibrated VBUS measurement, in millivolts.
 * Default returns false; the UI displays --.-- V. Do not return requested PDO voltage here.
 */
bool WouoUI_PortReadVBUS(uint16_t *millivolts);
#endif
