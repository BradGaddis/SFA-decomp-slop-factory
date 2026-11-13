#include "types.h"

extern u8 *lbl_80386040;
extern s8 lbl_8038604C;
extern s8 lbl_8038604D;
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern const f32 lbl_80388E90;
extern const f32 lbl_80388E94;
extern const f64 lbl_80388E98;
extern void fn_801775E4();
extern void fn_8017703C();
extern void fn_8015D1C4();
extern void fn_800ACD5C();
extern void fn_800AAEF0();
extern void fn_80176098();
extern void fn_80176218();
extern void fn_8003CA20();
extern void fn_80177604();

void fn_800A9A38(u32 arg0)
{
    u8 *p;
    u32 v;
    u32 idx;
    u32 *q;

    if (lbl_8038604C != 0) {
        if (*(s8 *)(lbl_80386040 + 0x77) == 0) {
            fn_801775E4();
            fn_8017703C(lbl_80388E88, lbl_80388E88, lbl_80388E90, lbl_80388E94,
                        lbl_80388E88, lbl_80388E8C);
            fn_8015D1C4();
            fn_800ACD5C();
            if (lbl_8038604D != 0) {
                fn_800AAEF0(lbl_80386040);
            }
            if (*(u32 *)(arg0 + 0x38) != 0) {
                p = lbl_80386040;
                if (p != 0) {
                    idx = *(u32 *)(p + 0x120);
                    if (idx >= *(u32 *)(p + 0x124) - 1) {
                        q = (u32 *)(p + 0x130);
                        v = *(u32 *)(q[idx] + 0x14) - 2;
                        if (*(f32 *)(p + 0xA8) >= (f32)v) {
                            fn_80176098(lbl_80388E88, lbl_80388E88, lbl_80388E88,
                                        lbl_80388E88);
                            fn_80176218(1);
                            goto after;
                        }
                    }
                }
                fn_8003CA20();
            }
after:
            fn_80177604();
        }
    }
}
