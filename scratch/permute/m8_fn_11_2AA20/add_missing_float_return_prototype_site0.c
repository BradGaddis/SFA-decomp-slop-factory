#include "types.h"

M2C_UNK fn_11_3607C(s32, s16, void *, void *, M2C_UNK); /* extern */
M2C_UNK fn_11_3B74C(void *, s32);                   /* extern */
s32 fn_11_3BD3C(void *, s32);                       /* extern */
s32 fn_11_3D610(s32);                               /* extern */
M2C_UNK fn_11_41E04(M2C_UNK *, s32, void *);        /* extern */
f32 fn_8015D214(void *);                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_1288;
__declspec(section ".data") extern const f32 lbl_11_rodata_12A4;
__declspec(section ".data") extern f32 lbl_11_rodata_12A8;
__declspec(section ".data") extern const f32 lbl_11_rodata_12AC;
__declspec(section ".data") extern const f32 lbl_11_rodata_12B4;
__declspec(section ".data") extern f32 lbl_11_rodata_12C0;
__declspec(section ".data") extern const f32 lbl_11_rodata_12D0;
__declspec(section ".data") extern const f32 lbl_11_rodata_12E0;
__declspec(section ".data") extern const f32 lbl_11_rodata_12E4;
__declspec(section ".data") extern f32 lbl_11_rodata_12E8;
__declspec(section ".data") extern f32 lbl_11_rodata_12EC;
__declspec(section ".data") extern f32 lbl_11_rodata_12F0;
__declspec(section ".data") extern f32 lbl_11_rodata_12F4;
__declspec(section ".data") extern f32 lbl_11_rodata_1300;
__declspec(section ".data") extern f32 lbl_11_rodata_1308;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

    extern M2C_UNK arg_sp74;
    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_sp80;
    extern M2C_UNK arg_sp7C;
    extern M2C_UNK arg_sp78;
void fn_11_2AA20(u8 * __restrict arg0, void * __restrict arg_sp0, f32 * __restrict arg_sp10, f32 * __restrict arg_sp18, M2C_UNK arg_sp20, M2C_UNK arg_sp30, M2C_UNK arg_sp40, M2C_UNK arg_sp50, f32 arg_sp60, f32 arg_sp64, f32 arg_sp68, s32 arg_sp70, M2C_UNK arg_sp88) {
    u8 *self = arg0;
    u16 s0;
    f32 *temp_ret;
    f32 *temp_ret_2;
    f32 *var_r3;
    f32 *var_r9;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f1;
    s32 temp_r23;
    s32 var_r24;
    u8 var_r4;
    u8 var_r4_2;
    void **temp_r23_2;
    u8 *var_r26;
    u8 *var_r27;
    u32 b0;

    u8 *sp;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x140 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    temp_r23 = fn_11_3D610(M2C_FIELD(self, s32 *, 0x128));
    if (M2C_FIELD(self, s16 *, 0xDE) > 0) {
        fn_800FE83C(0, temp_r23, ((s32)0), ((s32)0), ((s32)0));
    }
    if ((temp_r23 == 1) || (temp_r23 == 3)) {
        fn_11_41E04(&arg_sp50, M2C_FIELD(self, s32 *, 0xC0), self + 0x40);
        fn_8010A61C((s32) &arg_sp50, (s32) self, ((s32)0));
    }
    fn_8001FDE0(self);
    arg_sp60 = M2C_FIELD(self, f32 *, 0x80);
    arg_sp64 = M2C_FIELD(self, f32 *, 0x84);
    arg_sp68 = M2C_FIELD(self, f32 *, 0x88);
    M2C_FIELD(self, f32 *, 0x80) = (f32) (M2C_FIELD(self, f32 *, 0x80) + M2C_FIELD(self, f32 *, 0xD0));
    M2C_FIELD(self, f32 *, 0x84) = (f32) (M2C_FIELD(self, f32 *, 0x84) + M2C_FIELD(self, f32 *, 0xD4));
    temp_f2 = M2C_FIELD(self, f32 *, 0x88);
    temp_f1 = temp_f2 + M2C_FIELD(self, f32 *, 0xD8);
    M2C_FIELD(self, f32 *, 0x88) = temp_f1;
    M2C_FIELD(self, f32 *, 0xD0) = (f32) lbl_11_rodata_12A8;
    M2C_FIELD(self, f32 *, 0xD4) = (f32) lbl_11_rodata_12A8;
    M2C_FIELD(self, f32 *, 0xD8) = (f32) lbl_11_rodata_12A8;
    fn_80024194((u32) self, (u32) &arg_sp40, temp_f1, temp_f2, ((s32)0));
    M2C_FIELD(self, f32 *, 0x80) = arg_sp60;
    M2C_FIELD(self, f32 *, 0x84) = arg_sp64;
    M2C_FIELD(self, f32 *, 0x88) = arg_sp68;
    M2C_FIELD(self, s32 *, 0x1C0) = (s32) (M2C_FIELD(self, s32 *, 0x1C0) + ((s32) (lbl_80385AFC << 8) / 256));
    extern f32 fn_8015F068(s32);  /* declare once at file scope; the implicit int return forces an int->float conversion */

    M2C_FIELD(...) = (f32) ((lbl_80385B08 * fn_8015F068(M2C_FIELD(self, s32 *, 0x1C0))) + M2C_FIELD(self, f32 *, 0x84));
    fn_80067828(M2C_FIELD(self, f32 *, 0x80), M2C_FIELD(self, f32 *, 0x88), lbl_11_rodata_12E0);
    *((s32 *) &temp_f30) = lbl_11_rodata_12A8;
    var_r27 = self;
    temp_f31 = lbl_11_rodata_12EC;
    var_r26 = self;
    var_r24 = 0;
    do {
        fn_8015EA1C(M2C_BITWISE(f32, fn_8015EA1C(fn_8015D214(self + 0x40), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015E8A8(&arg_sp30, &arg_sp30, &arg_sp60);
        fn_8015E904(&arg_sp30, &arg_sp30);
        var_f1 = M2C_BITWISE(f32, fn_80061F84((u32) &arg_sp60, (u32) &arg_sp30, (u32) &arg_sp88, 0U, 0x20U, lbl_11_rodata_12E4, lbl_11_rodata_12E8, ((s32)0), ((s32)0), ((s32)0)));
        var_r4 = 1 << var_r24;
        M2C_FIELD(self, u16 *, 0x12E) = (u16) (M2C_FIELD(self, u16 *, 0x12E) & ~var_r4);
        if ((var_f1 < temp_f30) || (var_r3 = &lbl_11_rodata_12E8, ((s32)0), ((var_f1 == lbl_11_rodata_12E8) != 0))) {
            var_r3 = &lbl_11_rodata_12A8;
            var_f1 = lbl_11_rodata_12A8;
        } else {
            M2C_FIELD(self, u16 *, 0x12E) = (u16) (M2C_FIELD(self, u16 *, 0x12E) | var_r4);
        }
        M2C_FIELD(var_r26, f32 *, 0x254) = (f32) (temp_f31 - var_f1);
        M2C_FIELD(var_r26, f32 *, 0x264) = (f32) (M2C_FIELD(var_r26, f32 *, 0x264) - lbl_80385B08);
        if (M2C_FIELD(var_r26, f32 *, 0x264) < temp_f30) {
            fn_800D335C((u32) &arg_sp20, (u32) &lbl_80386170, (u32) self, 0x2A0U, 0U, 0U, 0U, 1U, lbl_11_rodata_12B4);
            var_r4 = 0;
            var_r3 = M2C_FIELD(&lbl_80386170, f32 **, 0);
            if (var_r3 != NULL) {
                var_r3 = M2C_BITWISE(f32 *, (u32) ( *var_r3));
                if ((u32) var_r3 == (u32) M2C_FIELD(&lbl_80386170, u32 *, 4)) {
                    var_r4 = 1;
                }
            }
            if (var_r4 != 0) {
                arg_sp18 = M2C_FIELD(&lbl_80386170, f32 **, 0);
                arg_sp1C = M2C_FIELD(&lbl_80386170, u32 *, 4);
                fn_800D214C(&arg_sp18, 0);
                arg_sp10 = M2C_FIELD(&lbl_80386170, f32 **, 0);
                arg_sp14 = M2C_FIELD(&lbl_80386170, u32 *, 4);
                fn_800D2EF8(&arg_sp10, (s32) (self + 0x40));
                var_r4_2 = 0;
                arg_sp70 = M2C_FIELD(&lbl_11_rodata_1288, s32 *, 0);
                var_r9 = M2C_FIELD(&lbl_80386170, f32 **, 0);
                arg_sp74 = M2C_FIELD(&lbl_11_rodata_1288, s32 *, 4);
                arg_sp78 = M2C_FIELD(&lbl_11_rodata_1288, s32 *, 8);
                arg_sp7C = M2C_FIELD(&lbl_11_rodata_1288, s32 *, 0xC);
                arg_sp80 = M2C_FIELD(&lbl_11_rodata_1288, s32 *, 0x10);
                arg_sp84 = M2C_FIELD(&lbl_11_rodata_1288, s32 *, 0x14);
                arg_sp70 = M2C_FIELD(var_r27, s32 *, 0x1D4);
                arg_sp74 = M2C_FIELD(var_r27, s32 *, 0x1D8);
                arg_sp78 = M2C_FIELD(var_r27, s32 *, 0x1DC);
                arg_sp7C = M2C_FIELD(var_r27, s32 *, 0x1E0);
                arg_sp80 = M2C_FIELD(var_r27, s32 *, 0x1E4);
                arg_sp84 = M2C_FIELD(var_r27, s32 *, 0x1E8);
                if ((var_r9 != NULL) && (M2C_BITWISE(u32, *var_r9) == (u32) M2C_FIELD(&lbl_80386170, u32 *, 4))) {
                    var_r4_2 = 1;
                }
                if (var_r4_2 != 0) {

                } else {
                    var_r9 = NULL;
                }
                temp_r23_2 = M2C_FIELD(var_r9, void ***, 0x1D8);
                if ((u32) M2C_FIELD(self, u32 *, 0x274) != 0U) {
                    M2C_FIELD(var_r26, f32 *, 0x264) = (f32) (M2C_FIELD(var_r26, f32 *, 0x264) + (lbl_11_rodata_12C0 + ((lbl_11_rodata_12F0 * (f32) fn_801F9500()) / lbl_11_rodata_12F4)));
                    temp_f29 = lbl_11_rodata_12A8 + ((lbl_11_rodata_12B4 * (f32) fn_801F9500()) / lbl_11_rodata_12F4);
                    fn_800EFBD0(temp_r23_2, 2, (s32) &lbl_11_rodata_12C0, (s32) &lbl_11_rodata_12A8);
                    fn_800EF1A0((u32) temp_r23_2, 2U, (u32) &arg_sp70, 4U, 1U, lbl_11_rodata_12AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800EF830((u32) temp_r23_2, lbl_11_rodata_12C0, lbl_11_rodata_1300);
                    temp_ret = M2C_FIELD(temp_r23_2[16], f32 *(**)(void **, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x1C)(temp_r23_2, 0x80, 0xA0, 0xFF, 0xFF);
                    var_r3 = temp_ret;
                    var_r4 = (u8) (u32) (u64) temp_ret;
                } else {
                    M2C_FIELD(var_r26, f32 *, 0x264) = (f32) (M2C_FIELD(var_r26, f32 *, 0x264) + (lbl_11_rodata_12C0 + ((lbl_11_rodata_12C0 * (f32) fn_801F9500()) / lbl_11_rodata_12F4)));
                    temp_f29_2 = lbl_11_rodata_12A8 + ((lbl_11_rodata_12B4 * (f32) fn_801F9500()) / lbl_11_rodata_12F4);
                    fn_800EFBD0(temp_r23_2, 2, (s32) &lbl_11_rodata_12A4, (s32) &lbl_11_rodata_12A8);
                    fn_800EF1A0((u32) temp_r23_2, 2U, (u32) &arg_sp70, 4U, 1U, lbl_11_rodata_12AC, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800EF830((u32) temp_r23_2, lbl_11_rodata_12C0, lbl_11_rodata_12D0);
                    temp_ret_2 = M2C_FIELD(*temp_r23_2, f32 *(**)(void **, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x1C)(temp_r23_2, 0x80, 0xA0, 0xFF, 0xFF);
                    var_r3 = temp_ret_2;
                    var_r4 = (u8) (u32) (u64) temp_ret_2;
                }
            }
        }
        var_r24 += 1;
        var_r26 += 4;
        var_r27 += 0x18;
    } while (var_r24 < 4);
    fn_80067728((u32) var_r3, (u32) var_r4, ((s32)0), ((s32)0));
    if (M2C_FIELD(self, s16 *, 0xDE) <= 0) {
        fn_11_3607C(M2C_FIELD(self, s32 *, 0x10), M2C_FIELD(self, s16 *, 0xF4), self + 0x80, self + 0x90, 0);
        M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFE);
        fn_11_3B74C(self, M2C_FIELD(self, s32 *, 0x128));
        fn_8003CE84((u32) &lbl_802B2900, (u32) self);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
    if (fn_11_3BD3C(self, M2C_FIELD(self, s32 *, 0x128)) < 0) {
        fn_11_3B74C(self, M2C_FIELD(self, s32 *, 0x128));
        fn_8003CE84((u32) &lbl_802B2900, (u32) self);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
    if (M2C_FIELD(self, f32 *, 0x84) < lbl_11_rodata_1308) {
        fn_11_3B74C(self, M2C_FIELD(self, s32 *, 0x128));
        fn_8003CE84((u32) &lbl_802B2900, (u32) self);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    }
}
