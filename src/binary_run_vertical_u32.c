#include "rendera/rendera_binary_run_vertical_u32.h"
#include <stddef.h>

bool rendera_binary_run_vertical_u32(const uint8_t *image, uint32_t width,
                                uint32_t height, uint32_t x,
                                uint32_t start_y, uint32_t *run_length)
{
    uint32_t n=0u;
    if(image==NULL||run_length==NULL||width==0u||height==0u||x>=width||start_y>height)return false;
    while(start_y+n<height&&image[(size_t)(start_y+n)*(size_t)width+x]!=0u)++n;
    *run_length=n;
    return true;
}
