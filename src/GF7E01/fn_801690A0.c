#include "types.h"
extern void fn_8015CD34(void);
extern void fn_8015D1C4(void);
extern void fn_8015D25C(void *);
extern void fn_8015CD98(void);

void fn_801690A0(u32 dst, u32 base, s32 count, s8 *idx) {
    s32 i;
    u32 out = dst;
    s8 *p = idx;

    fn_8015CD34();
    fn_8015D1C4();
    for (i = 0; i < count; i++) {
        s8 k = *p;
        if (k < 0) {
            fn_8015D25C((void *) out);
        } else {
            u32 *d = (u32 *) out;
            u32 *s = (u32 *) (base + (k << 6));
            s8 j;
            for (j = 15; j >= 0; j -= 8) {
                d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
                d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7];
                d += 8; s += 8;
            }
        }
        out += 0x40;
        p++;
    }
    fn_8015CD98();
}
