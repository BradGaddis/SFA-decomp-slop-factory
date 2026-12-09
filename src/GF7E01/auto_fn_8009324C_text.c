#include "types.h"

extern u8 lbl_802CAFF0[];
extern void fn_80014538(u8 *, u8 *, u8 *);
extern void fn_80011CCC(u8 *, u8 *);
extern void fn_8015D214(s32);
extern void fn_80162418(void *, u8 *, f32);

s32 fn_8009324C(void *a0, s32 a1, s32 a2, u8 *a3, u8 *a4, f32 f1) {
    u8 buf[0x30];
    u8 *p3;
    u8 *p4;
    s32 i;

    for (i = 0; i < a2; i++) {
        u8 *p3 = a3 + i * 0x30;
        u8 *p4 = a4 + i * 0x30;
        fn_80014538(buf, p4, p3);
        fn_80011CCC((u8 *)(lbl_802CAFF0 + i * 0x40), buf);
    }
    fn_8015D214(a1);
    fn_80162418(a0, lbl_802CAFF0, f1);
    return 0;
}
