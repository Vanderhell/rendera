#include "rendera/rendera_layout_cover_aspect_i32.h"
#include <limits.h>
#include <stddef.h>
static int64_t ceil_ratio(int64_t n,int64_t d){return n/d+(n%d!=0);}
bool rendera_layout_cover_aspect_i32(int32_t sw,int32_t sh,int32_t bw,int32_t bh,int32_t *ow,int32_t *oh)
{
    int64_t lhs,rhs; int64_t w,h;
    if(ow==NULL||oh==NULL||ow==oh||sw<=0||sh<=0||bw<=0||bh<=0)return false;
    lhs=(int64_t)bw*sh;rhs=(int64_t)bh*sw;
    if(lhs>=rhs){w=bw;h=ceil_ratio((int64_t)bw*sh,sw);}
    else{h=bh;w=ceil_ratio((int64_t)bh*sw,sh);}
    if(w<=0||h<=0||w>INT32_MAX||h>INT32_MAX)return false;
    *ow=(int32_t)w;*oh=(int32_t)h;return true;
}
