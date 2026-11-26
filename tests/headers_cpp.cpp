#include <rendera/rendera.h>
int main(){ unsigned int out=0; return rendera_anim_ease_cubic_in_q(0,&out) && out==0 ? 0 : 1; }
