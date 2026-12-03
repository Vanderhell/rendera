#include "rendera/rendera.h"
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x);return 1;} } while(0)
static uint32_t pingpong_reference(uint32_t elapsed, uint32_t duration)
{
 uint64_t period=(uint64_t)duration*UINT64_C(2);
 uint64_t phase=(uint64_t)elapsed%period;
 uint64_t folded=phase<=duration?phase:period-phase;
 uint64_t numerator=folded*UINT64_C(65536);
 uint64_t quotient=numerator/duration, remainder=numerator%duration;
 if(remainder>(uint64_t)duration-remainder ||
    (remainder==(uint64_t)duration-remainder && (quotient&1u)!=0u)) ++quotient;
 return (uint32_t)quotient;
}
static uint32_t rng=0x91e10da5u; static uint32_t next(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
int main(void){uint32_t u; int32_t s,s2; size_t z; rendera_rgb_u8_t rgb; rendera_hsl_rgb_u8_t hsl; rendera_layout_rect_i32_t rect; int32_t a[4]={4,5,-2,3}; uint32_t b[4]={3,4,9,2}; uint8_t image[12]={0,1,0,0,0,1,0,0,0,1,0,0};
 CHECK(rendera_anim_ease_cubic_in_q(0,&u)&&u==0); CHECK(rendera_anim_ease_cubic_in_q(65536,&u)&&u==65536); CHECK(!rendera_anim_ease_cubic_in_q(65537,&u)); u=0x12345678u; CHECK(!rendera_anim_ease_cubic_in_q(65537,&u)&&u==0x12345678u);
 CHECK(rendera_anim_ease_cubic_inout_q(32768,&u)&&u==32768); CHECK(rendera_anim_ease_cubic_inout_q(65536,&u)&&u==65536);
 CHECK(rendera_anim_pingpong_progress_q(0,10,&u)&&u==0); CHECK(rendera_anim_pingpong_progress_q(10,10,&u)&&u==65536); CHECK(rendera_anim_pingpong_progress_q(20,10,&u)&&u==0); u=77u; CHECK(!rendera_anim_pingpong_progress_q(1,0,&u)&&u==77u);
 CHECK(rendera_binary_run_vertical_u32(image,4,3,1,0,&u)&&u==3); CHECK(rendera_binary_run_vertical_u32(image,4,3,1,3,&u)&&u==0); u=77u; CHECK(!rendera_binary_run_vertical_u32(image,4,3,4,0,&u)&&u==77u);
 CHECK(rendera_font_pixel_size_u32(10,65536,&u)&&u==10); CHECK(rendera_font_pixel_size_u32(1,32768,&u)==1&&u==0); CHECK(rendera_glyph_row_bytes_u32(9,1,&u)&&u==2); u=77u; CHECK(!rendera_glyph_row_bytes_u32(1,0,&u)&&u==77u);
 CHECK(rendera_hsv_to_rgb_q(0,65536,65536,&rgb)&&rgb.red==255&&rgb.green==0&&rgb.blue==0); CHECK(rendera_hsv_to_rgb_q(10923,65536,65536,&rgb)); rgb.red=7u; rgb.green=8u; rgb.blue=9u; CHECK(!rendera_hsv_to_rgb_q(0,65537,0,&rgb)&&rgb.red==7u&&rgb.green==8u&&rgb.blue==9u);
 CHECK(rendera_hsl_to_rgb_q(0,65536,32768,&hsl)&&hsl.red==255&&hsl.green==0&&hsl.blue==0); hsl.red=7u; hsl.green=8u; hsl.blue=9u; CHECK(!rendera_hsl_to_rgb_q(0,0,65537,&hsl)&&hsl.red==7u&&hsl.green==8u&&hsl.blue==9u);
 CHECK(rendera_layout_center_i32(10,100,20,&s)&&s==50); s=123; CHECK(!rendera_layout_center_i32(0,-1,0,&s)&&s==123);
 CHECK(rendera_layout_fit_aspect_i32(16,9,100,100,&s,&s2)&&s==16&&s2==9);
 CHECK(rendera_layout_cover_aspect_i32(16,9,100,100,&s,&s2)&&s==178&&s2==100);
 CHECK(rendera_layout_letterbox_i32(16,9,100,100,&rect)&&rect.width==100&&rect.height==56&&rect.top==22);
 {int32_t x,y,w,h; CHECK(rendera_layout_margin_apply_i32(1,2,20,30,1,2,3,4,&x,&y,&w,&h)&&x==2&&y==4&&w==16&&h==24); CHECK(rendera_layout_padding_apply_i32(2,4,16,24,1,2,3,4,&x,&y,&w,&h)&&x==1&&y==2&&w==20&&h==30); x=11;y=12;w=13;h=14; CHECK(!rendera_layout_margin_apply_i32(0,0,1,1,1,0,1,0,&x,&y,&w,&h)&&x==11&&y==12&&w==13&&h==14); CHECK(!rendera_layout_padding_apply_i32(INT32_MIN,0,1,1,1,0,0,0,&x,&y,&w,&h)&&x==11&&y==12&&w==13&&h==14);}
 CHECK(rendera_text_cursor_x_i32(10,a,4,3,&s)&&s==17); s=123; CHECK(!rendera_text_cursor_x_i32(0,NULL,1,1,&s)&&s==123);
 CHECK(rendera_text_width_sum_i32(a,4,&u)&&u==10); u=123u; CHECK(!rendera_text_width_sum_i32(a,4,NULL)); CHECK(!rendera_text_width_sum_i32((int32_t[]){INT32_MIN},1,&u)&&u==123u);
 CHECK(rendera_text_line_count_u32(b,4,7,&u)&&u==3); u=123u; CHECK(!rendera_text_line_count_u32(b,4,0,&u)&&u==123u);
 CHECK(rendera_text_wrap_index_u32(b,4,7,1,&z)&&z==2); z=123u; CHECK(!rendera_text_wrap_index_u32(b,4,7,9,&z)&&z==123u);
 /* Fixed-seed differential identities/bounds over 100,000 samples. */
 for(u=0;u<100000u;++u){uint32_t p=next()%65537u, dur=(next()%UINT32_MAX)+1u, t=next(); uint32_t e1,e2; CHECK(rendera_anim_ease_cubic_in_q(p,&e1)); CHECK(e1<=p); CHECK(rendera_anim_ease_cubic_inout_q(p,&e2)); CHECK(e2<=65536u); CHECK(rendera_anim_pingpong_progress_q(t,dur,&e1)); CHECK(e1==pingpong_reference(t,dur)); {uint32_t w=next()&0x00ffffffu,bpp=1u+(next()%32u); CHECK(rendera_glyph_row_bytes_u32(w,bpp,&e1)); CHECK(e1==((uint64_t)w*bpp+7u)/8u);} }
 return 0;}
