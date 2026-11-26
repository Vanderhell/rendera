#include "rendera/rendera_hsl_to_rgb_q.h"
#include <stddef.h>
static uint32_t re(uint64_t n,uint64_t d){uint64_t q=n/d,r=n%d;return (uint32_t)(q+(r>d-r||(r==d-r&&(q&1u))));}
bool rendera_hsl_to_rgb_q(uint16_t hue,uint32_t s,uint32_t l,rendera_hsl_rgb_u8_t *rgb)
{
    uint32_t p,sector,rem,fac,xf; uint64_t chroma,base,x,n[3]; rendera_hsl_rgb_u8_t o;
    if(rgb==NULL||s>65536u||l>65536u)return false;
    p=(uint32_t)hue*6u;sector=p>>16;rem=p&65535u;
    fac=65536u-(l>32768u?2u*l-65536u:65536u-2u*l);
    xf=(sector&1u)?65536u-rem:rem;
    chroma=(uint64_t)s*fac;
    base=(uint64_t)l*131072u-(uint64_t)s*fac;
    x=(uint64_t)2u*s*fac*xf;
    /* Common normalized denominator 2^49; multiply by 255 for byte codes. */
    switch(sector){
    case 0:n[0]=((base*65536u+2u*chroma*65536u)*255u);n[1]=((base*65536u+x)*255u);n[2]=base*65536u*255u;break;
    case 1:n[0]=((base*65536u+x)*255u);n[1]=((base*65536u+2u*chroma*65536u)*255u);n[2]=base*65536u*255u;break;
    case 2:n[0]=base*65536u*255u;n[1]=((base*65536u+2u*chroma*65536u)*255u);n[2]=((base*65536u+x)*255u);break;
    case 3:n[0]=base*65536u*255u;n[1]=((base*65536u+x)*255u);n[2]=((base*65536u+2u*chroma*65536u)*255u);break;
    case 4:n[0]=((base*65536u+x)*255u);n[1]=base*65536u*255u;n[2]=((base*65536u+2u*chroma*65536u)*255u);break;
    default:n[0]=((base*65536u+2u*chroma*65536u)*255u);n[1]=base*65536u*255u;n[2]=((base*65536u+x)*255u);break;
    }
    o.red=re(n[0],562949953421312ULL);o.green=re(n[1],562949953421312ULL);o.blue=re(n[2],562949953421312ULL);*rgb=o;return true;
}
