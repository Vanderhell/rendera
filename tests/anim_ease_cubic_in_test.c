#include <rendera/rendera_anim_ease_cubic_in_q.h>
#include "test_support/q_mul_round_even.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t exact_oracle(uint32_t p)
{
    uint64_t n=(uint64_t)p*p*p;
    uint32_t q=(uint32_t)(n>>32),r=(uint32_t)n;
    if(r>UINT32_C(0x80000000)||(r==UINT32_C(0x80000000)&&(q&1u)))++q;
    return q;
}

int main(void)
{
    uint32_t p,differences=0u;
    for(p=0;p<=65536u;++p){
        uint32_t out=UINT32_MAX;
        int32_t square,twice;
        assert(rendera_anim_ease_cubic_in_q(p,&out));
        assert(out==exact_oracle(p)&&out<=p);
        if(p>0u)assert(out>=exact_oracle(p-1u));
        assert(rendera_test_q_mul_round_even((int32_t)p,(int32_t)p,16u,&square));
        assert(rendera_test_q_mul_round_even(square,(int32_t)p,16u,&twice));
        if((uint32_t)twice!=out)++differences;
    }
    assert(differences!=0u);
    printf("double-rounding mismatches: %lu / 65537\n",(unsigned long)differences);
    {uint32_t out=17u;assert(!rendera_anim_ease_cubic_in_q(65537u,&out)&&out==17u);assert(!rendera_anim_ease_cubic_in_q(0u,0));}
    return 0;
}
