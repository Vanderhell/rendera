#include "rendera/rendera_layout_center_i32.h"
#include <limits.h>
#include <stddef.h>
bool rendera_layout_center_i32(int32_t start,int32_t parent,int32_t child,int32_t *out)
{
    int64_t d,pos;
    if(out==NULL||parent<0||child<0)return false;
    d=(int64_t)parent-child;
    pos=(int64_t)start+d/2;
    if(d<0&&(d%2)!=0) --pos;
    if(pos<INT32_MIN||pos>INT32_MAX)return false;
    *out=(int32_t)pos;return true;
}
