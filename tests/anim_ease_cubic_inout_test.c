#include <rendera/rendera_anim_ease_cubic_inout_q.h>
#include <rendera/rendera_anim_ease_cubic_in_q.h>

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t oracle(uint32_t p)
{
    uint32_t t=p<32768u?p:65536u-p;
    uint64_t n=(uint64_t)t*t*t;
    uint32_t q=(uint32_t)(n>>30),r=(uint32_t)(n&UINT64_C(0x3FFFFFFF));
    if(r>UINT32_C(0x20000000)||(r==UINT32_C(0x20000000)&&(q&1u)))++q;
    return p<32768u?q:65536u-q;
}

int main(void)
{
    uint32_t p,mismatches=0u;
    for(p=0;p<=65536u;++p){
        uint32_t out=UINT32_MAX,approx;
        assert(rendera_anim_ease_cubic_inout_q(p,&out));
        assert(out==oracle(p)&&out<=65536u);
        if(p>0u){uint32_t prev;assert(rendera_anim_ease_cubic_inout_q(p-1u,&prev));assert(prev<=out);}
        if(p<32768u){
            assert(rendera_anim_ease_cubic_in_q(p*2u,&approx));
            approx=(approx+1u)/2u;
        }else{
            assert(rendera_anim_ease_cubic_in_q((65536u-p)*2u,&approx));
            approx=65536u-(approx+1u)/2u;
        }
        if(approx!=out)++mismatches;
    }
    assert(mismatches!=0u);
    printf("remapped cubic-in mismatches: %lu / 65537\n",(unsigned long)mismatches);
    {uint32_t out=23u;assert(!rendera_anim_ease_cubic_inout_q(65537u,&out)&&out==23u);assert(!rendera_anim_ease_cubic_inout_q(0u,0));}
    return 0;
}
