#include "types.h"

typedef struct S_fn_8_3034C_0 {
    u8 pad_000[0x4];
    s32 f_004;
} S_fn_8_3034C_0;
typedef struct S_fn_8_3034C_1 {
    u8 * f_000;
    u8 pad_004[0x4];
    s32 f_008;
    u8 pad_00C[0x20];
    s32 f_02C;
    s32 f_030;
    s32 f_034;
} S_fn_8_3034C_1;
extern s32 fn_8_7634(s32, s32);
extern void fn_8_3B174(void *, u8 *, void *);
extern u8 lbl_8_rodata_65C[];
extern u8 lbl_8_rodata_6C0[];

s32 fn_8_3034C(S_fn_8_3034C_0 * __restrict arg0, S_fn_8_3034C_1 * __restrict arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    S_fn_8_3034C_0 *self = arg0;
    u16 s0;
    void *sp8;
    s32 temp_r6;
    s32 temp_r5;
    u32 b0;

    fn_8_3B174(&sp8, &arg1->pad_00C[0xC], (void *) arg3);
    if ((sp8 != &arg1->pad_00C[0x10]) && ((s32) M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 4) == 2)) {
        arg1->f_02C = arg2;
        arg1->f_030 = arg4;
        arg1->f_034 = arg5;
        temp_r6 = arg1->f_030;
        temp_r5 = M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 8);
        if ((temp_r5 < 0) != 0) {
            if (temp_r6 < (s32) -temp_r5) {
                fn_801F75F0((u32) lbl_8_rodata_65C);
            }
        } else if (temp_r5 != temp_r6) {
            fn_801F75F0((u32) lbl_8_rodata_6C0);
        }
        return M2C_FIELD(arg1->f_000, s32 (**)(S_fn_8_3034C_0 *, S_fn_8_3034C_1 *, M2C_UNK, void *), 0xB0)(self, arg1, 2, M2C_FIELD(sp8, void **, 0x1C));
    }
    return fn_8_7634((s32) self, 0);
}
