#include <rendera/rendera_anim_ease_cubic_in_q.h>
#include <stdint.h>
int main(void){uint32_t y=0;return rendera_anim_ease_cubic_in_q(32768u,&y)&&y==8192u?0:1;}
