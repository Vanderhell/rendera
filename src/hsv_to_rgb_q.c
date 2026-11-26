#include "rendera/rendera_hsv_to_rgb_q.h"
#include <stddef.h>

static uint32_t round_even_u64(uint64_t n, uint64_t d)
{
    uint64_t q=n/d, r=n%d;
    if(r>d-r || (r==d-r && (q&1u))) ++q;
    return (uint32_t)q;
}

bool rendera_hsv_to_rgb_q(uint16_t hue, uint32_t s, uint32_t v, rendera_rgb_u8_t *rgb)
{
    uint32_t phase, sector, rem, tri;
    uint64_t c, base, x, maxn;
    uint64_t n[3]; rendera_rgb_u8_t out;
    if(rgb==NULL || s>65536u || v>65536u) return false;
    phase=(uint32_t)hue*6u; sector=phase>>16; rem=phase&65535u;
    tri=(sector&1u) ? 65536u-rem : rem;
    c=(uint64_t)v*s;
    base=(uint64_t)v*(65536u-s)*65536u;
    x=c*tri;
    maxn=(uint64_t)v*65536u*65536u;
    switch(sector) {
    case 0: n[0]=maxn*255u; n[1]=(base+x)*255u; n[2]=base*255u; break;
    case 1: n[0]=(base+x)*255u; n[1]=maxn*255u; n[2]=base*255u; break;
    case 2: n[0]=base*255u; n[1]=maxn*255u; n[2]=(base+x)*255u; break;
    case 3: n[0]=base*255u; n[1]=(base+x)*255u; n[2]=maxn*255u; break;
    case 4: n[0]=(base+x)*255u; n[1]=base*255u; n[2]=maxn*255u; break;
    default: n[0]=maxn*255u; n[1]=base*255u; n[2]=(base+x)*255u; break;
    }
    out.red=round_even_u64(n[0],281474976710656ULL);
    out.green=round_even_u64(n[1],281474976710656ULL);
    out.blue=round_even_u64(n[2],281474976710656ULL);
    *rgb=out; return true;
}
