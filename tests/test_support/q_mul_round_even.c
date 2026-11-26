#include <stdbool.h>
#include <stdint.h>
#include <limits.h>
bool rendera_test_q_mul_round_even(int32_t a,int32_t b,unsigned f,int32_t *out){int64_t z,r;uint64_t m,d,q,rem;if(!out||f>31u)return false;z=(int64_t)a*b;m=z<0?(uint64_t)(-z):(uint64_t)z;d=UINT64_C(1)<<f;q=m/d;rem=m%d;if(rem>d-rem||(rem==d-rem&&(q&1u)))++q;r=z<0?-(int64_t)q:(int64_t)q;if(r<INT32_MIN||r>INT32_MAX)return false;*out=(int32_t)r;return true;}
