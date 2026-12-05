#include "types.h"

typedef struct S_fn_801A43EC_0 {
    u8 pad_000[0x4];
    s32 f_004;
    u8 pad_008[0x4];
    s32 f_00C;
    u8 pad_010[0x32];
    s16 f_042;
    s16 f_044;
} S_fn_801A43EC_0;
extern s32 fn_80197F5C();
extern s32 fn_8019815C();
extern void fn_801A550C();

void fn_801A43EC(S_fn_801A43EC_0 *arg0) {
    s16 a;
    s32 sp8[2];
    s32 v;
    s32 i;

    v = fn_8019815C(arg0->f_004);
    for (i = 0; i < 2; i++) {
        sp8[i] = (s16) fn_80197F5C((u32) arg0->f_004, i);
    }
    if (v == 1) {
        a = arg0->f_042;
        if ((a == -0x80) && (sp8[0] == -0x80)) {
            fn_801A550C((u32) arg0->f_00C, 0U, 0U);
            return;
        }
        if ((a != -0x80) && (sp8[0] == -0x80)) {
            fn_801A550C((u32) arg0->f_00C, 0U);
            return;
        }
        if ((a == -0x80) && (sp8[0] != -0x80)) {
            fn_801A550C((u32) arg0->f_00C, 0U, (u32) sp8[0]);
            return;
        }
        fn_801A550C((u32) arg0->f_00C, 0U, a + sp8[0]);
        return;
    }
    a = arg0->f_042;
    if ((a == -0x80) && (sp8[0] == -0x80)) {
        fn_801A550C((u32) arg0->f_00C, 0U, -0xFU);
    } else if ((a != -0x80) && (sp8[0] == -0x80)) {
        fn_801A550C((u32) arg0->f_00C, 0U);
    } else if ((a == -0x80) && (sp8[0] != -0x80)) {
        fn_801A550C((u32) arg0->f_00C, 0U, (u32) sp8[0]);
    } else {
        fn_801A550C((u32) arg0->f_00C, 0U, a + sp8[0]);
    }
    a = arg0->f_044;
    if ((a == -0x80) && (sp8[1] == -0x80)) {
        fn_801A550C((u32) arg0->f_00C, 1U, 0xFU);
        return;
    }
    if ((a != -0x80) && (sp8[1] == -0x80)) {
        fn_801A550C((u32) arg0->f_00C, 1U);
        return;
    }
    if ((a == -0x80) && (sp8[1] != -0x80)) {
        fn_801A550C((u32) arg0->f_00C, 1U, (u32) sp8[1]);
        return;
    }
    fn_801A550C((u32) arg0->f_00C, 1U, a + sp8[1]);
}
