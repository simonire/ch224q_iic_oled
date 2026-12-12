#ifndef WOUOUI_GFX_H
#define WOUOUI_GFX_H
#include <stdint.h>
#include <stdio.h>
uint8_t *WG_buffer(void);
void WG_setDrawColor(uint8_t color);
void WG_setFont(uint8_t font);
void WG_setCursor(int x, int baseline);
int WG_getStrWidth(const char *s);
void WG_drawStr(int x, int baseline, const char *s);
void WG_printText(const char *s);
void WG_printNumber(unsigned value);
void WG_printChar(char value);
void WG_printFloat(float value);
void WG_drawBox(int x,int y,int w,int h);
void WG_drawFrame(int x,int y,int w,int h);
void WG_drawRBox(int x,int y,int w,int h,int radius);
void WG_drawRFrame(int x,int y,int w,int h,int radius);
void WG_drawHLine(int x,int y,int w);
void WG_drawVLine(int x,int y,int h);
void WG_drawLine(int x,int y,int x2,int y2);
void WG_drawXBMP(int x,int y,int w,int h,const uint8_t *bits);
void WG_sendBuffer(void);
void WG_clearBuffer(void);
void WG_setPowerSave(uint8_t sleep);
void WG_setContrast(uint8_t contrast);
#endif
