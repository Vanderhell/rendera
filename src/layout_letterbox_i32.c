#include "rendera/rendera_layout_letterbox_i32.h"
#include <stddef.h>
bool rendera_layout_letterbox_i32(int32_t sw,int32_t sh,int32_t bw,int32_t bh,rendera_layout_rect_i32_t *out)
{
    int64_t lhs,rhs; rendera_layout_rect_i32_t r;
    if(out==NULL||sw<=0||sh<=0||bw<=0||bh<=0)return false;
    lhs=(int64_t)bw*sh;rhs=(int64_t)bh*sw;
    if(lhs<=rhs){r.width=bw;r.height=(int32_t)((int64_t)bw*sh/sw);}
    else{r.height=bh;r.width=(int32_t)((int64_t)bh*sw/sh);}
    if(r.width<=0||r.height<=0)return false;
    r.left=(bw-r.width)/2;r.top=(bh-r.height)/2;
    *out=r;return true;
}
