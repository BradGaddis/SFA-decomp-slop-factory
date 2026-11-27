#include "types.h"

typedef struct S_auto_fn_80072170_text_0 {
    s32 f_000;
    s32 f_004;
    s16 f_008;
    u8 pad_00A[0x2E];
    s16 f_038;
    s16 f_03A;
    s32 f_03C;
} S_auto_fn_80072170_text_0;

extern s32 fn_8015F4EC(s32, ...);
extern void fn_8015F49C();
extern const f32 lbl_80388070;
extern s16 lbl_80385E2C;
extern s32 lbl_803853B8[2];
extern s32 *lbl_80385DD0;
extern u8 lbl_8020B090[];

s32 fn_80072170(S_auto_fn_80072170_text_0 * __restrict arg0) {
    u8 *base = lbl_8020B090;
    S_auto_fn_80072170_text_0 *self = arg0;
    s32 var_r30 = 0;

    fn_8015F49C(0x28, 5);
    fn_8015F4EC((s32) &lbl_80388070, self->f_03A, self->f_03C);
    if ((u32) lbl_80385DD0 != 0U) {
        switch (self->f_038) {
        case 0:
        case 1:
            var_r30 = *(s16 *)((u8 *) ((s32 **) lbl_80385DD0)[0] + self->f_03A * 8 + 6);
            break;
        case 2:
            var_r30 = *(s16 *)((u8 *) ((s32 **) lbl_80385DD0)[1] + self->f_03A * 0x18 + 6);
            break;
        case 3:
            var_r30 = *(s16 *)((u8 *) ((s32 **) lbl_80385DD0)[2] + self->f_03A * 0x30 + 8);
            break;
        default:
            var_r30 = 0;
            break;
        }
    }
    fn_8015F49C(0x28, 7);
    fn_8015F4EC((s32) (base + 0x10C), (var_r30 & 1) ? lbl_803853B8[1] : lbl_803853B8[0]);
    fn_8015F49C(0x28, 8);
    fn_8015F4EC((s32) (base + 0x118), (var_r30 & 2) ? lbl_803853B8[1] : lbl_803853B8[0]);
    fn_8015F49C(0x28, 9);
    fn_8015F4EC((s32) (base + 0x124), (var_r30 & 8) ? lbl_803853B8[1] : lbl_803853B8[0]);
    switch (self->f_038) {
    case 2:
        fn_8015F49C(0x28, 0xB);
        fn_8015F4EC((s32) (base + 0x130), !(var_r30 & 0x20) ? lbl_803853B8[1] : lbl_803853B8[0]);
        break;
    case 3:
        fn_8015F49C(0x28, 0xB);
        fn_8015F4EC((s32) (base + 0x13C), !(var_r30 & 0x20) ? lbl_803853B8[1] : lbl_803853B8[0]);
        break;
    }
    fn_8015F49C(0x28, 0xC);
    fn_8015F4EC((s32) (base + 0x148), (var_r30 & 0x40) ? lbl_803853B8[1] : lbl_803853B8[0]);
    if (var_r30 & 0x80) {
        fn_8015F49C(0x28, 0xD);
        fn_8015F4EC((s32) (base + 0x154));
    }
    if (lbl_80385E2C & var_r30) {
        fn_8015F49C(0x28, 0x14);
        fn_8015F4EC((s32) (base + 0x164), lbl_80385E2C, var_r30);
    }
}
