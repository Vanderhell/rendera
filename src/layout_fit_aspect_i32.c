#include "rendera/rendera_layout_fit_aspect_i32.h"
#include <stddef.h>
bool rendera_layout_fit_aspect_i32(int32_t sw,int32_t sh,int32_t bw,int32_t bh,int32_t *ow,int32_t *oh)
{
    int64_t lhs,rhs; int32_t w,h;
    if(ow==NULL||oh==NULL||ow==oh||sw<=0||sh<=0||bw<=0||bh<=0)return false;
    if(bw>=sw&&bh>=sh){w=sw;h=sh;}
    else {
        lhs=(int64_t)bw*sh;rhs=(int64_t)bh*sw;
        if(lhs<=rhs){w=bw;h=(int32_t)((int64_t)bw*sh/sw);}
        else{h=bh;w=(int32_t)((int64_t)bh*sw/sh);}
    }
    if(w<=0||h<=0)return false;
    *ow=w;*oh=h;return true;
}
