#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    s32 f00;               /* 0x00 */
    s32 f04;               /* 0x04 */
    u8 pad08[0x40];        /* 0x08 */
    s32 f48;               /* 0x48 */
} G;

__declspec(section ".data") extern G lbl_80350B18[];
__declspec(section ".data") extern u8 lbl_8034AEB4[];
__declspec(section ".data") extern s32 lbl_8034AEB0;

extern "C" s32 fn_801A54CC(s32);
extern "C" void fn_8019DBD0(void);
extern "C" void fn_8019DBB0(void);
extern "C" void fn_80198204(void);
extern "C" void fn_801A3A1C(void *);
extern "C" void fn_801A558C(void);
extern "C" void fn_801A2934(void *, s32 *, s32 *);
extern "C" s32 fn_801EFB1C(f32);

extern "C" s32 fn_801A2280(u8 *arg0) {
    s32 spC;
    s32 sp8;
    s32 tmp;
    s32 ret;
    s32 i;
    u8 *p;
    G *g;

    g = lbl_80350B18;
    if ((s8)arg0[0x72] == 0) {
        return 0;
    }
    ret = fn_801A54CC(*(s32 *)(arg0 + 0x0C));
    fn_8019DBD0();
    if (g->f04 != 0) {
        fn_8019DBB0();
    } else {
        g->f04 = 1;
        fn_8019DBB0();
        fn_80198204();
        g->f04 = 2;
        p = lbl_8034AEB4;
        for (i = 0; i < 0x10; i++, p += 0xC0) {
            if ((s8)*p == 1) {
                fn_801A3A1C(p);
            }
        }
        g->f04 = 3;
        fn_801A558C();
        g->f04 = 0;
    }
    tmp = g->f00;
    g->f00 = 0;
    fn_801A2934(arg0, &spC, &sp8);
    g->f00 = tmp;
    *(s32 *)(arg0 + 0x9C) = fn_801EFB1C((f32)g->f48 *
                                        ((f32)spC / (f32)sp8));
    *(s32 *)(arg0 + 0xA0) = lbl_8034AEB0;
    return ret;
}
