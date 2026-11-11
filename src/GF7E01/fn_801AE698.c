#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219DB0;

extern u32 fn_801AA628(u32 *, u32 *, u32 *, u32 *);
extern s32 fn_801F9520(u32, u32, ...);
extern u32 fn_801AE208(u8 *, u32, u32, u32);

u32 fn_801AE698(u8 *self, u32 arg1, u32 arg2) {
    u8 *base;
    u32 out1[2];
    u32 in1[2];
    u32 out2[2];
    u32 in2[2];
    u32 v14;
    u32 v10;
    u32 vC;
    s32 v8;
    u32 p;
    u32 q;
    u32 a;
    s32 best;

    base = (u8 *)&lbl_80219DB0;
    if (M2C_FIELD(self, s32 *, 0x28) != 1 || M2C_FIELD(self, u32 *, 0x2C) == 0) {
        p = 0;
    } else {
        in1[0] = M2C_FIELD(self, u32 *, 0x2C);
        in1[1] = M2C_FIELD(self, u32 *, 0x30);
        fn_801AA628(in1, (u32 *)(base + 0xF8), (u32 *)(base + 0x100), out1);
        p = out1[0];
    }
    if (p == 0) {
        a = 0;
        best = 0x7FFFFFFF;
    } else {
        fn_801F9520(p, (u32)(base + 0x108), &v8);
        if (M2C_FIELD(self, s32 *, 0x28) != 1 || M2C_FIELD(self, u32 *, 0x2C) == 0) {
            q = 0;
        } else {
            in2[0] = M2C_FIELD(self, u32 *, 0x2C);
            in2[1] = M2C_FIELD(self, u32 *, 0x30);
            fn_801AA628(in2, (u32 *)(base + 0x10C), (u32 *)(base + 0x100), out2);
            q = out2[0];
        }
        if (q == 0) {
            a = 0x7FFFFFFF;
        } else {
            fn_801F9520(q + (u32)(v8 * arg1), (u32)(base + 0x114), &vC, &v10, &v14);
            a = v10;
            best = v14;
        }
    }
    return fn_801AE208(self, a, best, arg2);
}
