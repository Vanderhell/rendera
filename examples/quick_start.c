#include <rendera/rendera_anim_ease_cubic_in_q.h>
#include <stdint.h>
int main(void) { uint32_t eased; return rendera_anim_ease_cubic_in_q(32768u, &eased) ? 0 : 1; }
