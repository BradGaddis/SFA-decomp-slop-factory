#include "types.h"

typedef struct S0 { u8 * f_000; s32 f_004; s32 f_008; s32 f_00C; } S0;
typedef struct Str { u32 v0; u32 v1; u8 *s; } Str;
typedef struct S1 {
    u8 pad_000[0x8];
    u8 f_008;
    u8 pad_009[0x3];
    s32 f_00C;
    s32 f_010;
    s32 f_014;
    s32 f_018;
    Str f_01C;
} S1;
typedef struct P8 { s32 a; u8 b; } P8;

extern u32 fn_8_2BB0(void *, s32, u32);
extern u8 *fn_8_39DA8(u8 *);
extern void fn_8_420C0(void *, void *, void *);

void fn_8_37AB8(S0 *arg0, S1 *arg1, u8 *arg2) {
    P8 sp10;
    volatile P8 sp8;
    u8 *temp_r31;
    u8 *x;

    if ((u8) arg1->f_008 != 0) {
        arg0->f_000 = (u8 *) arg2;
        arg0->f_008 = 0;
        arg0->f_00C = 0;
        arg0->f_004 = fn_8_2BB0(M2C_FIELD(arg0->f_000, void **, 4), 7, (u32) fn_8_39DA8((u8 *) &arg1->f_01C));
        if ((s32) arg0->f_004 == -1) {
            temp_r31 = arg0->f_000 + 8;
            fn_8_420C0(&sp10, temp_r31, (u8 *) &arg1->f_01C);
            x = (u8 *) sp10.a + 0xC;
            sp8.a = sp10.a;
            arg0->f_008 = (s32) temp_r31;
            sp8.b = sp10.b;
            arg0->f_00C = (s32) x;
        }
    } else {
        arg0->f_000 = (u8 *) arg1->f_00C;
        arg0->f_004 = arg1->f_010;
        arg0->f_008 = arg1->f_014;
        arg0->f_00C = arg1->f_018;
    }
}
