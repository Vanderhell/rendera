#include <rendera/rendera_glyph_row_bytes_u32.h>
#include <stdint.h>
int main(void){uint32_t n=0;return rendera_glyph_row_bytes_u32(9u,1u,&n)&&n==2u?0:1;}
