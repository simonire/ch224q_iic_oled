#ifndef CH224_PD_APDO_H
#define CH224_PD_APDO_H
#include <stdint.h>
#include <stdbool.h>
/* CH224DS1 V2.1: both target registers use 100 mV. Chip input/request ceiling 30 V. */
#define CH224_PDO_MAX 11
#define CH224_TARGET_STEP_MV 100u
#define CH224_TARGET_MIN_MV 5000u
#define CH224_TARGET_MAX_MV 30000u
/* Returns the intersection of the advertised APDO range and CH224 limits.
 * mode: 6=PPS, 7=AVS. SPR AVS is subtype 2, EPR AVS subtype 1.
 */
static inline bool CH224_APDORange(uint32_t raw, uint16_t *low, uint16_t *high, uint8_t *mode)
{
    uint32_t lo,hi;
    if((raw>>30)!=3) return false;
    switch((raw>>28)&3u) {
    case 0:
        if(!(raw&127u)) return false;
        lo=((raw>>8)&255u)*100u; hi=((raw>>17)&255u)*100u;
        *mode=6;
        if(hi>25500u) hi=25500u;
        break;
    case 1:
        if(!(raw&255u)) return false;
        lo=((raw>>8)&255u)*100u; hi=((raw>>17)&511u)*100u;
        *mode=7;
        break;
    case 2:
        if(!((raw>>10)&1023u)) return false;
        lo=9000u; hi=(raw&1023u)?20000u:15000u;
        *mode=7;
        break;
    default: return false;
    }
    if(!lo || hi<lo) return false;
    if(lo<CH224_TARGET_MIN_MV) lo=CH224_TARGET_MIN_MV;
    if(hi>CH224_TARGET_MAX_MV) hi=CH224_TARGET_MAX_MV;
    if(lo>hi) return false;
    *low=(uint16_t)lo; *high=(uint16_t)hi; return true;
}
#endif
