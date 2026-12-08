#include <rendera/rendera_anim_pingpong_progress_q.h>

#include <assert.h>
#include <stdint.h>

static uint32_t oracle(uint32_t elapsed,uint32_t duration)
{
    uint64_t period=(uint64_t)duration*2u,phase=(uint64_t)elapsed%period;
    uint32_t folded=(uint32_t)(phase<=duration?phase:period-phase);
    uint64_t n=(uint64_t)folded*65536u;
    uint32_t q=(uint32_t)(n/duration),r=(uint32_t)(n%duration);
    if((uint64_t)r*2u>duration||((uint64_t)r*2u==duration&&(q&1u)))++q;
    return q;
}

int main(void)
{
    uint32_t d,e,state=UINT32_C(0xF53719A1);
    unsigned i;
    for(d=1u;d<=128u;++d)for(e=0u;e<=4u*d;++e){
        uint32_t out=99u;
        assert(rendera_anim_pingpong_progress_q(e,d,&out));
        assert(out==oracle(e,d));
    }
    {uint32_t out=77u;assert(!rendera_anim_pingpong_progress_q(0u,0u,&out)&&out==77u);assert(!rendera_anim_pingpong_progress_q(0u,1u,0));}
    for(i=0;i<100000u;++i){
        uint32_t elapsed,duration,out;
        state=state*UINT32_C(1664525)+UINT32_C(1013904223);elapsed=state;
        state=state*UINT32_C(1664525)+UINT32_C(1013904223);duration=state|1u;
        assert(rendera_anim_pingpong_progress_q(elapsed,duration,&out));
        assert(out==oracle(elapsed,duration));
    }
    assert(rendera_anim_pingpong_progress_q(UINT32_MAX,UINT32_MAX,&d)&&d==65536u);
    assert(rendera_anim_pingpong_progress_q(UINT32_MAX-1u,UINT32_C(0x7FFFFFFF),&d)&&d==0u);
    return 0;
}
