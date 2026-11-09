#include "types.h"

typedef struct S0 { u8 * f_000; s32 f_004; s32 f_008; s32 f_00C; } S0;
typedef struct Str { u32 v0; u32 v1; u8 *s; } Str;
typedef struct P8 { s32 a; u8 b; } P8;

extern u32 fn_8_2BB0(void *, s32, u32);
extern u8 *fn_8_39DA8(u8 *);
extern void fn_8_420C0(void *, void *, void *);
extern void fn_8_39BB0(void *, s32);

void fn_8_2CE0C(S0 *arg0, void **arg1, u8 *arg2) {
    Str sp18;
    P8 sp10;
    volatile P8 sp8;
    u8 *x;
    u8 *temp_r31;

    (*(M2C_UNK (**)(Str *, void **))((u8 *) *arg1 + 0x58))(&sp18, arg1);
    arg0->f_000 = (u8 *) arg2;
    arg0->f_008 = 0;
    arg0->f_00C = 0;
    arg0->f_004 = fn_8_2BB0(M2C_FIELD(arg0->f_000, void **, 4), 7, (u32) fn_8_39DA8((u8 *) &sp18));
    if ((s32) arg0->f_004 == -1) {
        temp_r31 = arg0->f_000 + 8;
        fn_8_420C0(&sp10, temp_r31, (u8 *) &sp18);
        x = (u8 *) sp10.a + 0xC;
        sp8.a = sp10.a;
        arg0->f_008 = (s32) temp_r31;
        sp8.b = sp10.b;
        arg0->f_00C = (s32) x;
    }
    fn_8_39BB0(&sp18, -1);
}
