#include "types.h"

/* Two chained 2x2 transforms over the object at p, results written to *o1/*o2:
 *   (s,t) = {{pBC,pC0},{pC4,pC8}} * (a,b)
 *   (P,Q) = {{p40,p48},{p44,p4C}} * (s,t)
 *   *o1 = p58*P + p60*Q      *o2 = p5C*P + p64*Q
 * Retail also copies the six words at lbl_8_data_2638+0 into a 24-byte local
 * and then stores a and b over its first two words.  The copy must be an
 * *integer* (u32) aggregate: a float struct copy is reduced to lfs/stfs or
 * eliminated, while a word aggregate survives as the 6 lwz + 6 stw retail has.
 */

typedef struct Word6 {
    u32 v[6];
} Word6;

extern "C" u8 lbl_8_data_2638[];

#define P(o) (*(f32 *)(p + (o)))

extern "C" void fn_8_4E788(u8 *p, f32 *o1, f32 *o2)
{
    f32 A, B, C, D;
    f32 u1, v1, u2, v2;
    f32 a, b;
    Word6 t;

    t = *(Word6 *)lbl_8_data_2638;
    A = P(0xC4) * P(0x44) + P(0xC8) * P(0x4C);
    B = P(0xBC) * P(0x44) + P(0xC0) * P(0x4C);
    C = P(0xC4) * P(0x40) + P(0xC8) * P(0x48);
    D = P(0xBC) * P(0x40) + P(0xC0) * P(0x48);
    u1 = A * P(0x60) + C * P(0x58);
    v1 = B * P(0x60) + D * P(0x58);
    u2 = A * P(0x64) + C * P(0x5C);
    v2 = B * P(0x64) + D * P(0x5C);
    a = *o1;
    b = *o2;
    *o1 = b * u1 + a * v1;
    *o2 = b * u2 + a * v2;
    ((f32 *)&t)[0] = a;
    ((f32 *)&t)[1] = b;
}
