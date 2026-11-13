#include "types.h"

typedef struct S_auto_fn_800B0340_text_3 {
    u8 pad_000[0x2];
    u16 f_002;
} S_auto_fn_800B0340_text_3;
extern s32 fn_8015D214(s32);
extern s32 fn_8015DE64(s32);
extern s32 fn_80179A94(s32, s32, s32, s32);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D25C(void *);
extern void fn_80177F4C(s32, s32);
extern M2C_UNK fn_8017A544();
extern void memcpy(s32, s32, s32);
extern const f32 lbl_80388F78;

void fn_800B0340(s32 arg0, s32 arg1, s32 arg2, S_auto_fn_800B0340_text_3 * __restrict arg3) {
    S_auto_fn_800B0340_text_3 *self = arg3;
    f32 sp24;
    void *sp8;
    s32 temp_r28;
    s32 var_r30;
    s32 var_r30_2;
    s32 var_r31;
    s32 var_r31_2;
    u32 var_r29;
    u32 var_r29_2;

    fn_80177F4C((s32) &sp8, arg0);
    sp24 = lbl_80388F78;
    temp_r28 = (s32) M2C_FIELD(sp8, u16 *, 2) >> 1;
    fn_8017A544((u32) arg2, (u32) self, (u32) &sp8, M2C_BITWISE(f32, fn_80179A94((s32) self, (s32) &sp8, 0, (s32) sp8)));
    var_r31 = arg2;
    var_r30 = arg2;
    var_r29 = 0U;
loop_2:
    if (var_r29 < (u32) temp_r28) {
        memcpy(var_r30, var_r31 + 0x40, 0x40);
        var_r31 += 0x80;
        var_r30 += 0x40;
        var_r29 += 1;
        goto loop_2;
    }
    fn_8015CD34();
    var_r30_2 = arg2;
    var_r31_2 = arg1;
    var_r29_2 = 0U;
loop_5:
    if (var_r29_2 < (u32) temp_r28) {
        fn_8015DE64(fn_8015D214(var_r30_2));
        fn_8015D25C((void *) var_r31_2);
        var_r30_2 += 0x40;
        var_r31_2 += 0x40;
        var_r29_2 += 1;
        goto loop_5;
    }
    fn_8015CD98();
}
