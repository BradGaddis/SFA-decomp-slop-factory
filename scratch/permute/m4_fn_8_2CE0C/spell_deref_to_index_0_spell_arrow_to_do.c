#include "types.h"

typedef struct S_fn_8_2CE0C_0 {
    u8 * f_000;
    s32 f_004;
    s32 f_008;
    s32 f_00C;
} S_fn_8_2CE0C_0;
typedef struct S_fn_8_2CE0C_1 {
    u8 * f_000;
} S_fn_8_2CE0C_1;
typedef struct S_fn_8_2CE0C_3 {
    u8 pad_000[0x4];
    s32 f_004;
} S_fn_8_2CE0C_3;
extern s32 fn_8_2BB0(u8*);
extern s32 fn_8_39DA8(u8 *);
extern s32 fn_8_420C0(s32, s32, s32);
extern void fn_8_39BB0(void *, s16);

void fn_8_2CE0C(S_fn_8_2CE0C_0 arg0[0], S_fn_8_2CE0C_1 *arg1, s32 arg2, S_fn_8_2CE0C_3 *arg3) {
    u32 sp14;
    u8 sp18;
    s32 sp10;
    u8 spC;
    s32 sp8;
    u8 *temp_r31;

    M2C_FIELD((*arg1).f_000, M2C_UNK (**)(u8 *), 0x58)(&sp18);
    arg0->f_000 = (u8 *) arg2;
    arg0->f_008 = 0;
    arg0->f_00C = 0;
    fn_8_39DA8(&sp18);
    arg0->f_004 = fn_8_2BB0(M2C_FIELD(arg0->f_000, u8 **, 4));
    if ((s32) arg0->f_004 == -1) {
        temp_r31 = arg0->f_000 + 8;
        fn_8_420C0((s32) &sp10, (s32) temp_r31, (s32) &sp18);
        sp8 = sp10;
        arg0->f_008 = (s32) temp_r31;
        spC = sp14;
        arg0->f_00C = sp10 + 0xC;
    }
    fn_8_39BB0(&sp18, -1);
}
