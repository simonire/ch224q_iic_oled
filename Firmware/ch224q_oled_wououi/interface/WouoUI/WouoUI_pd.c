#include "WouoUI_pd.h"
#include "WouoUI.h"
#include "WouoUI_port.h"
#include "WouoUI_gfx.h"
#include <string.h>
#include <stdio.h>
static WouoUI_PDO caps[CH224_PDO_MAX];
static uint8_t count, selection, first_row;
static const char *notice;
static uint32_t sample_at;
static uint16_t vbus_mv;
static bool vbus_valid;
/* Temporary display fallback until the board supplies an actual VBUS reading. */
static uint16_t target_mv;
static bool target_valid;
static bool editing;
static uint8_t edit_index;
static uint16_t edit_mv, edit_lo, edit_hi;
static uint32_t edit_raw;
static uint16_t sent_mv[CH224_PDO_MAX];
static uint32_t sent_raw[CH224_PDO_MAX];

bool WouoUI_PDDecode(uint32_t raw, WouoUI_PDO *p)
{
    if(!p) return false;
    memset(p,0,sizeof(*p)); p->raw=raw; p->type=raw>>30;
    if(p->type==0) {
        p->min_mv=p->max_mv=((raw>>10)&1023u)*50u;
        p->max_ma=(raw&1023u)*10u;
        p->requestable=p->max_mv==5000 || p->max_mv==9000 || p->max_mv==12000 ||
                       p->max_mv==15000 || p->max_mv==20000 || p->max_mv==28000;
        if(!p->max_mv || !p->max_ma) { p->requestable=false; return false; }
    } else if(p->type==1 || p->type==2) {
        p->min_mv=((raw>>10)&1023u)*50u;
        p->max_mv=((raw>>20)&1023u)*50u;
        if(p->type==2) p->max_ma=(raw&1023u)*10u;
        return p->min_mv>0 && p->max_mv>=p->min_mv;
    } else if(p->type==3) {
        if(((raw>>28)&3u)==0) {
            p->min_mv=((raw>>8)&255u)*100u;
            p->max_mv=((raw>>17)&255u)*100u;
            p->max_ma=(raw&127u)*50u;
            uint16_t lo,hi; uint8_t mode;
            p->requestable=CH224_APDORange(raw,&lo,&hi,&mode);
            return p->min_mv>0 && p->max_mv>=p->min_mv && p->max_ma>0;
        }
        if(((raw>>28)&3u)==1) {
            p->type=4;
            p->min_mv=((raw>>8)&255u)*100u;
            p->max_mv=((raw>>17)&511u)*100u;
            uint16_t lo,hi; uint8_t mode;
            p->requestable=CH224_APDORange(raw,&lo,&hi,&mode);
            return p->min_mv>0 && p->max_mv>=p->min_mv && (raw&255u)>0;
        }
        if(((raw>>28)&3u)==2) {
            p->type=6; /* SPR AVS: 9..15 V, or 9..20 V if the upper band exists. */
            p->min_mv=9000; p->max_mv=(raw&1023u)?20000:15000;
            p->max_ma=((raw>>10)&1023u)*10u;
            uint16_t lo,hi; uint8_t mode;
            p->requestable=CH224_APDORange(raw,&lo,&hi,&mode);
            return p->max_ma>0;
        }
        p->type=5; /* Unknown APDO: do not interpret as PPS or request it. */
    }
    return true;
}
static void refresh(void)
{
    uint32_t raw[CH224_PDO_MAX]={0};
    uint8_t n=0;
    uint8_t result=WouoUI_PortReadSrcCap(raw,&n);
    memset(caps,0,sizeof(caps)); count=0;
    notice=result==WOUOUI_PD_IO_ERROR ? "I2C ERROR" :
           result==WOUOUI_PD_EMPTY ? "NO SRC CAP" : "INVALID CAP";
    if(result==WOUOUI_PD_OK && n>0 && n<=CH224_PDO_MAX) {
        for(uint8_t i=0;i<n;++i) {
            if(!WouoUI_PDDecode(raw[i],&caps[i])) {
                memset(caps,0,sizeof(caps)); selection=first_row=0; return;
            }
        }
        count=n; notice="";
        for(uint8_t i=0;i<count;++i) if(sent_raw[i]!=caps[i].raw) sent_mv[i]=0;
    }
    if(selection>count) selection=count;
    if(first_row>selection) first_row=selection;
}
void WouoUI_PDStartup(uint8_t acknowledged)
{
    target_valid=acknowledged!=0;
    target_mv=target_valid ? 5000u : 0u;
}
void WouoUI_PDEnter(void)
{
    selection=first_row=0; vbus_valid=false; editing=false;
    memset(sent_mv,0,sizeof(sent_mv)); memset(sent_raw,0,sizeof(sent_raw));
    sample_at=WouoUI_PortMillis()-200u;
    refresh();
    if(count) selection=first_row=1;
}
static void format_voltage(char *s, size_t size, uint16_t mv)
{
    /* Round millivolts to 0.01 V without float printf. */
    unsigned cv=((unsigned)mv+5u)/10u;
    snprintf(s,size,"%u.%02u V",cv/100u,cv%100u);
}
static void confirm(void)
{
    if(editing) {
        editing=false;
        uint8_t index=edit_index;
        refresh();
        if(index>=count || caps[index].raw!=edit_raw) {
            if(count) notice="CAP CHANGED";
            return;
        }
        uint16_t lo,hi; uint8_t mode;
        if(!CH224_APDORange(caps[index].raw,&lo,&hi,&mode) || edit_mv<lo || edit_mv>hi) {
            notice="OUT OF RANGE"; return;
        }
        if(WouoUI_PortRequestAPDO(index,edit_mv)) {
            sent_mv[index]=edit_mv; sent_raw[index]=caps[index].raw; notice="SENT";
            target_mv=edit_mv; target_valid=true; sample_at=WouoUI_PortMillis()-200u;
        } else { notice="I2C ERROR"; target_valid=false; sample_at=WouoUI_PortMillis()-200u; }
        return;
    }
    if(selection==0) { refresh(); return; }
    uint8_t index=selection-1;
    if(!caps[index].requestable) { notice="VIEW ONLY"; return; }
    uint32_t expected=caps[index].raw;
    refresh();
    if(index>=count || caps[index].raw!=expected) {
        if(count) notice="CAP CHANGED";
        return;
    }
    if(caps[index].type==0) {
        target_valid=WouoUI_PortRequestPDO(index);
        if(target_valid) target_mv=caps[index].max_mv;
        notice=target_valid ? "SENT" : "I2C ERROR";
        sample_at=WouoUI_PortMillis()-200u;
    } else {
        uint8_t mode;
        if(!CH224_APDORange(expected,&edit_lo,&edit_hi,&mode)) { notice="VIEW ONLY"; return; }
        edit_mv=sent_mv[index] ? sent_mv[index] : edit_lo;
        if(edit_mv<edit_lo || edit_mv>edit_hi) edit_mv=edit_lo;
        edit_raw=expected; edit_index=index; editing=true; notice="";
    }
}
bool WouoUI_PDProcess(uint8_t event, bool dark)
{
    char text[40], voltage[16];
    if(event==WOUOUI_BACK) {
        if(editing) { editing=false; notice="CANCELLED"; event=WOUOUI_NONE; }
        else return true;
    }
    if(editing && event==WOUOUI_PREV) {
        if(edit_mv>edit_lo) edit_mv-=CH224_TARGET_STEP_MV;
        event=WOUOUI_NONE;
    }
    if(editing && event==WOUOUI_NEXT) {
        if(edit_mv<edit_hi) edit_mv+=CH224_TARGET_STEP_MV;
        event=WOUOUI_NONE;
    }
    if(event==WOUOUI_PREV && selection>0) { --selection; if(count)notice=""; }
    if(event==WOUOUI_NEXT && selection<count) { ++selection; if(count)notice=""; }
    if(event==WOUOUI_CLICK) confirm();
    if(selection<first_row) first_row=selection;
    enum { visible_rows=3, row_height=12 };
    if(selection && !first_row) first_row=1;
    if(selection>=first_row+visible_rows) first_row=selection-visible_rows+1;
    uint32_t now=WouoUI_PortMillis();
    if((uint32_t)(now-sample_at)>=200u) {
        sample_at=now; vbus_valid=WouoUI_PortReadVBUS(&vbus_mv);
        if(!vbus_valid && target_valid) { vbus_mv=target_mv; vbus_valid=true; }
    }
    WG_setFont(0); WG_setDrawColor(1);
    WG_drawStr(0,12,"CH224A/Q 诱骗");
    snprintf(text,sizeof(text),"%u/%u",selection,count); WG_drawStr(128-WG_getStrWidth(text),12,text);
    WG_drawHLine(0,14,128);
    for(uint8_t visible=0;visible<visible_rows;++visible) {
        uint8_t row=first_row+visible;
        if(row>count) break;
        int top=16+visible*row_height;
        if(row==0) snprintf(text,sizeof(text),"[ Refresh SrcCap ]");
        else {
            const WouoUI_PDO *p=&caps[row-1];
            if(p->type==0) {
                snprintf(text,sizeof(text),"%u FIX %u.%02uV %u.%02uA",row,
                    p->max_mv/1000,(p->max_mv%1000)/10,p->max_ma/1000,(p->max_ma%1000)/10);
            } else if(p->max_mv) {
                const char *kind=p->type==1?"BAT":p->type==2?"VAR":p->type==3?"PPS":"AVS";
                snprintf(text,sizeof(text),"%u %s %u.%02u-%u.%02uV",row,kind,
                    p->min_mv/1000,(p->min_mv%1000)/10,p->max_mv/1000,(p->max_mv%1000)/10);
            } else snprintf(text,sizeof(text),"%u %s (view only)",row,
                p->type==1?"BAT":p->type==2?"VAR":"APDO");
        }
        WG_drawStr(2,top+10,text);
        if(row==selection) {WG_setDrawColor(2);WG_drawRBox(0,top,128,row_height,1);WG_setDrawColor(1);}
    }
    WG_drawHLine(0,53,128);
    if(*notice && strcmp(notice,"SENT")) {
        WG_drawStr(0,64,notice);
    } else {
        if(vbus_valid) {
            format_voltage(voltage,sizeof(voltage),vbus_mv);
            snprintf(text,sizeof(text),"VBUS:%s",voltage);
        } else snprintf(text,sizeof(text),"VBUS:--.-- V");
        WG_drawStr(0,64,text);
        if(*notice) WG_drawStr(128-WG_getStrWidth(notice),64,notice);
    }
    if(editing) {
        /* Keep the source list behind a modal card. Navigation is consumed
         * above, so only the voltage changes until confirm or cancel. */
        WG_setDrawColor(0);
        for(int y=0;y<64;++y) for(int x=y&1;x<128;x+=2) WG_drawBox(x,y,1,1);
        /* Match settings: 102x32 card, 92x7 track, 2 px inner inset. */
        WG_drawRBox(13,16,102,32,2);
        WG_setDrawColor(1); WG_drawRFrame(13,16,102,32,2);
        WG_setFont(0);
        /* Number matches the selected entry in the source-capability list. */
        if(caps[edit_index].type==3) snprintf(text,sizeof(text),"PPS #%u",(unsigned)edit_index+1u);
        else snprintf(text,sizeof(text),"AVS");
        WG_drawStr(18,30,text);
        format_voltage(voltage,sizeof(voltage),edit_mv);
        WG_drawStr(110-WG_getStrWidth(voltage),30,voltage);
        unsigned width=edit_hi>edit_lo ?
            (uint32_t)(edit_mv-edit_lo)*88u/(edit_hi-edit_lo) : 88u;
        WG_drawRFrame(18,36,92,7,1);
        WG_drawBox(20,38,(int)width,3);

    }
    if(!dark){WG_setDrawColor(2);WG_drawBox(0,0,128,64);}
    return false;
}
