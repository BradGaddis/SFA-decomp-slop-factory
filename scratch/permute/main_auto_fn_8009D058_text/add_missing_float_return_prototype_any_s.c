#include "types.h"

typedef struct S_auto_fn_8009D058_text_0 {
    u8 pad_000[0x13E];
    s16 f_13E;
} S_auto_fn_8009D058_text_0;
extern f32 fn_80070B80();
extern void fn_80011CCC();
extern void fn_80070C78();
extern void fn_8015D214();
extern void fn_80162250();
extern const f32 lbl_80388968;
extern const f32 lbl_8038896C;
extern const f32 lbl_80388970;
extern const f32 lbl_80388974;
extern const f32 lbl_80388978;
extern const f64 lbl_80388980;

void fn_8009D058(S_auto_fn_8009D058_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0x10))
#define arg_sp4 (*(f32 *)(sp_frame - 0xC))
#define arg_sp8 (*(f32 *)(sp_frame - 0x8))
#define arg_spC (*(f32 *)(sp_frame - 0x4))
#define arg_sp10 (*(f32 *)(sp_frame + 0x0))
#define arg_sp14 (*(f32 *)(sp_frame + 0x4))
#define arg_sp18 (*(f32 *)(sp_frame + 0x8))
#define arg_sp1C (*(f32 *)(sp_frame + 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))
#define arg_sp2C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(f32 *)(sp_frame + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))
#define arg_sp3C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x30))
#define arg_sp44 (*(f32 *)(sp_frame + 0x34))

    f32 temp_f1;
    f32 var_f30;
    s16 temp_r3;
    s32 temp_r0;
    u8 *var_r29;
    u8 *var_r30;

    fn_80070C78(&arg0->pad_000[0xC0], lbl_80388968, lbl_8038896C);
    /* add `extern f32 fn_80070B80(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1 = fn_80070B80();
    if ((temp_f1 > lbl_80388970) != 0) {
        temp_r3 = arg0->f_13E;
        temp_r0 = ((u32) temp_r3 >> 0xEU) & 3;
        if (temp_r0 != 2) {
            if (temp_r0 < 2) {
                if (temp_r0 != 0) {
                    if (temp_r0 < 0) {
                        goto block_11;
                    }
                    var_r30 = (void *)0x1454;
                    var_r29 = (void *)0x1455;
                    var_f30 = (f32) (temp_r3 & 0x3FFF) * __fres(lbl_80388974);
                } else {
                    goto block_11;
                }
            } else if (temp_r0 < 4) {
                var_r30 = (void *)0x1456;
                var_r29 = (void *)0x1457;
                var_f30 = (f32) (temp_r3 & 0x3FFF) * __fres(lbl_80388974);
            } else {
block_11:
                var_r30 = (void *)0x1454;
                var_r29 = (void *)0x1457;
                var_f30 = -(((f32) (arg0->f_13E & 0x3FFF) * __fres(lbl_80388974)) - lbl_80388978);
            }
        } else {
            var_r30 = (void *)0x1456;
            var_r29 = (void *)0x1455;
            var_f30 = -(((f32) (temp_r3 & 0x3FFF) * __fres(lbl_80388974)) - lbl_80388978);
        }
        fn_80011CCC(&arg_sp10, (f32 *) &arg0->pad_000[0xE4]);
        fn_8015D214((s32) &arg_sp10);
        fn_80162250(var_r30, var_r29, var_f30, temp_f1);
    }
}
