#include "WouoUI_gfx.h"
#include "WouoUI_font.h"
#include <string.h>
#include <stdlib.h>
/* Shared with the existing OLED driver, page-major, least significant bit at top. */
extern uint8_t OLED_DisplayBuf[8][128];
extern const uint8_t OLED_F6x8[][6];
extern const uint8_t OLED_F10x20[][30];
extern void OLED_Update(void);
extern void OLED_Brightness(int16_t brightness);
extern void OLED_WriteCommand(uint8_t command);
static uint8_t color=1, font;
static int cursor_x, cursor_y;
uint8_t *WG_buffer(void) { return &OLED_DisplayBuf[0][0]; }
void WG_setDrawColor(uint8_t c) { color=c; }
void WG_setFont(uint8_t f) { font=f; }
void WG_setCursor(int x,int y) { cursor_x=x; cursor_y=y; }
static void pixel(int x,int y)
{
    if((unsigned)x>=128 || (unsigned)y>=64) return;
    uint8_t *p=&OLED_DisplayBuf[y/8][x], mask=(uint8_t)(1u<<(y%8));
    if(color==2) *p^=mask; else if(color) *p|=mask; else *p&=(uint8_t)~mask;
}
void WG_drawBox(int x,int y,int w,int h)
{
    int right=x+w, bottom=y+h;
    if(x<0)x=0;
    if(y<0)y=0;
    if(right>128)right=128;
    if(bottom>64)bottom=64;
    for(int j=y;j<bottom;++j) for(int i=x;i<right;++i) pixel(i,j);
}
void WG_drawHLine(int x,int y,int w) { WG_drawBox(x,y,w,1); }
void WG_drawVLine(int x,int y,int h) { WG_drawBox(x,y,1,h); }
void WG_drawFrame(int x,int y,int w,int h)
{
    if(w<=0 || h<=0)return;
    WG_drawHLine(x,y,w);
    if(h>1)WG_drawHLine(x,y+h-1,w);
    if(h>2){ WG_drawVLine(x,y+1,h-2);
    if(w>1)WG_drawVLine(x+w-1,y+1,h-2); }
}
/* Small integer radii used by upstream (0..2); each pixel is touched once for XOR. */
static int inside(int x,int y,int w,int h,int r)
{
    if(x<0||y<0||x>=w||y>=h)return 0;
    if(r<=0)return 1;
    int dx=x<r?r-x-1:(x>=w-r?x-(w-r):0);
    int dy=y<r?r-y-1:(y>=h-r?y-(h-r):0);
    return dx*dx+dy*dy<r*r;
}
static void rounded(int x,int y,int w,int h,int r,int filled)
{
    if(w<=0||h<=0)return;
    if(r>w/2)r=w/2;
    if(r>h/2)r=h/2;
    for(int j=0;j<h;++j)for(int i=0;i<w;++i)
        if(inside(i,j,w,h,r) && (filled || !inside(i-1,j-1,w-2,h-2,r>0?r-1:0)))pixel(x+i,y+j);
}
void WG_drawRBox(int x,int y,int w,int h,int r){rounded(x,y,w,h,r,1);}
void WG_drawRFrame(int x,int y,int w,int h,int r){rounded(x,y,w,h,r,0);}
void WG_drawLine(int x,int y,int x2,int y2)
{
    int dx=abs(x2-x), sx=x<x2?1:-1, dy=-abs(y2-y), sy=y<y2?1:-1, e=dx+dy;
    for(;;){pixel(x,y);
    if(x==x2&&y==y2)break;
        int e2=2*e;
        if(e2>=dy){e+=dy;x+=sx;} if(e2<=dx){e+=dx;y+=sy;}}
}
void WG_drawXBMP(int x,int y,int w,int h,const uint8_t *bits)
{
    for(int j=0;j<h;++j)for(int i=0;i<w;++i)
        if(bits[j*((w+7)/8)+i/8] & (1u<<(i%8)))pixel(x+i,y+j);
}
static uint16_t decode(const char **text)
{
    const uint8_t *p=(const uint8_t*)*text;
    uint16_t c=*p++;
    if(c>=0xE0&&c<0xF0&&p[0]&&p[1]&&(p[0]&0xC0)==0x80&&(p[1]&0xC0)==0x80)
        {c=((c&15)<<12)|((p[0]&63)<<6)|(p[1]&63); p+=2;}
    else if(c>=128)c='?';
    *text=(const char*)p; return c;
}
int WG_getStrWidth(const char *s)
{
    int width=0; while(*s)width+=decode(&s)>127?12:(font?10:6); return width;
}
static void glyph(int x,int baseline,uint16_t c)
{
    const uint8_t *data=0; int w=font?10:6,h=font?20:8;
    if(c>127){w=h=12;
        for(unsigned i=0;i<sizeof(wg_chinese)/sizeof(wg_chinese[0]);++i)
            if(wg_chinese[i].code==c){data=wg_chinese[i].data;break;}
    }else if(c>=32&&c<=126)data=font?OLED_F10x20[c-32]:OLED_F6x8[c-32];
    if(!data){WG_drawFrame(x+1,baseline-h,w-2,h);return;}
    for(int j=0;j<h;++j)for(int i=0;i<w;++i)
        if(data[(j/8)*w+i]&(1u<<(j%8)))pixel(x+i,baseline-h+j);
}
void WG_drawStr(int x,int baseline,const char *s)
{
    while(*s){uint16_t c=decode(&s);glyph(x,baseline,c);x+=c>127?12:(font?10:6);}
}
void WG_printText(const char *s){WG_drawStr(cursor_x,cursor_y,s);cursor_x+=WG_getStrWidth(s);}
void WG_printNumber(unsigned v){char s[12];snprintf(s,sizeof(s),"%u",v);WG_printText(s);}
void WG_printChar(char v){char s[2]={v,0};WG_printText(s);}
void WG_printFloat(float v){char s[16];unsigned n=(unsigned)(v*100+0.5f);snprintf(s,sizeof(s),"%u.%02u",n/100,n%100);WG_printText(s);}
void WG_clearBuffer(void){memset(OLED_DisplayBuf,0,1024);}
void WG_sendBuffer(void){OLED_Update();}
void WG_setPowerSave(uint8_t sleep){OLED_WriteCommand(sleep?0xAE:0xAF);}
void WG_setContrast(uint8_t c){OLED_Brightness(c);}

