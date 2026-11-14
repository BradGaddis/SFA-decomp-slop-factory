#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_E90;
__declspec(section ".data") extern f32 lbl_11_rodata_E98;
__declspec(section ".data") extern f32 lbl_11_rodata_EA4;
__declspec(section ".data") extern f32 lbl_11_rodata_EA8;
__declspec(section ".data") extern f32 lbl_11_rodata_EB4;
__declspec(section ".data") extern f32 lbl_11_rodata_ED8;
__declspec(section ".data") extern f32 lbl_11_rodata_EEC;
__declspec(section ".data") extern f32 lbl_11_rodata_F1C;
__declspec(section ".data") extern f32 lbl_11_rodata_F20;
__declspec(section ".data") extern f32 lbl_11_rodata_F28;
__declspec(section ".data") extern f32 lbl_11_rodata_F2C;
__declspec(section ".data") extern f32 lbl_11_rodata_F34;
__declspec(section ".data") extern f32 lbl_11_rodata_F44;
__declspec(section ".data") extern f32 lbl_11_rodata_F48;
__declspec(section ".data") extern f32 lbl_11_rodata_F4C;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

void fn_11_1B164(u8 * __restrict arg0, f32 farg3, f32 farg4, f32 farg5) {
    u8 *self = arg0;
    u32 b0;
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame + 0x10))
#define arg_sp10 (*(s16 *)(sp_frame + 0x20))
#define arg_sp14 (*(u16 *)(sp_frame + 0x24))
#define arg_sp18 (*(M2C_UNK *)(sp_frame + 0x28))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp28 (*(s32 *)(sp_frame + 0x38))
#define arg_sp2C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp30 (*(s32 *)(sp_frame + 0x40))
#define arg_sp34 (*(s32 *)(sp_frame + 0x44))
#define arg_sp38 (*(f32 *)(sp_frame + 0x48))
#define arg_sp3C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x50))
#define arg_sp44 (*(f32 *)(sp_frame + 0x54))
#define arg_sp48 (*(f32 *)(sp_frame + 0x58))
#define arg_sp4C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x60))
#define arg_sp54 (*(f32 *)(sp_frame + 0x64))
#define arg_sp58 (*(f32 *)(sp_frame + 0x68))
#define arg_sp60 (*(f32 *)(sp_frame + 0x70))
#define arg_sp64 (*(f32 *)(sp_frame + 0x74))
#define arg_sp68 (*(f32 *)(sp_frame + 0x78))
#define arg_sp70 (*(f32 *)(sp_frame + 0x80))
#define arg_sp74 (*(f32 *)(sp_frame + 0x84))
#define arg_sp78 (*(f32 *)(sp_frame + 0x88))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x90))

    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 temp_r0;
    s32 var_ctr;
    u8 *var_r5;

    var_r5 = self;
    var_ctr = 5;
loop_1:
    M2C_FIELD(var_r5, f32 *, 0x140) = (f32) (M2C_FIELD(var_r5, f32 *, 0x140) + M2C_FIELD(var_r5, f32 *, 0x190));
    M2C_FIELD(var_r5, f32 *, 0x144) = (f32) (M2C_FIELD(var_r5, f32 *, 0x144) + M2C_FIELD(var_r5, f32 *, 0x194));
    M2C_FIELD(var_r5, f32 *, 0x148) = (f32) (M2C_FIELD(var_r5, f32 *, 0x148) + M2C_FIELD(var_r5, f32 *, 0x198));
    M2C_FIELD(var_r5, s32 *, 0x1E0) = (s32) (M2C_FIELD(var_r5, s32 *, 0x1E0) + M2C_FIELD(var_r5, s32 *, 0x230));
    M2C_FIELD(var_r5, s32 *, 0x1E8) = (s32) (M2C_FIELD(var_r5, s32 *, 0x1E8) + M2C_FIELD(var_r5, s32 *, 0x238));
    temp_f2 = M2C_FIELD(var_r5, f32 *, 0x194);
    M2C_FIELD(var_r5, f32 *, 0x194) = (f32) (temp_f2 - (lbl_11_rodata_F44 * lbl_80385B08 * lbl_80385B08));
    var_r5 += 0xC;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
    fn_80093B80((u32) (self + 0x37C), (u32) (self + 0x2A4), (u32) (self + 0x27C), lbl_11_rodata_F44, temp_f2, lbl_80385B08, farg3, farg4, farg5);
    fn_80094654(lbl_11_rodata_EA4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    *((s32 *) &arg_sp74) = lbl_11_rodata_E98;
    arg_sp70 = lbl_11_rodata_E98;
    arg_sp78 = M2C_FIELD(self, f32 *, 0x128);
    fn_8015D214((s32) (self + 0x40));
    fn_8015EAE8(&arg_sp70, &arg_sp70);
    M2C_FIELD(self, f32 *, 0x110) = arg_sp70;
    M2C_FIELD(self, f32 *, 0x118) = arg_sp78;
    M2C_FIELD(self, f32 *, 0x80) = (f32) (M2C_FIELD(self, f32 *, 0x80) + M2C_FIELD(self, f32 *, 0x110));
    M2C_FIELD(self, f32 *, 0x88) = (f32) (M2C_FIELD(self, f32 *, 0x88) + M2C_FIELD(self, f32 *, 0x118));
    M2C_FIELD(self, s32 *, 0x130) = (s32) ((lbl_11_rodata_F28 * M2C_FIELD(self, f32 *, 0x128) * (f32) lbl_80385AFC * lbl_11_rodata_F2C) + (f32) M2C_FIELD(self, s32 *, 0x130));
    if (lbl_11_rodata_E98 != M2C_FIELD(self, f32 *, 0x11C)) {
        goto block_4;
    }
    arg_sp60 = M2C_FIELD(self, f32 *, 0x80);
    temp_f2_2 = M2C_FIELD(self, f32 *, 0x84);
    arg_sp64 = temp_f2_2;
    arg_sp68 = M2C_FIELD(self, f32 *, 0x88);
    arg_sp64 = temp_f2_2 + lbl_11_rodata_F20;
    fn_800D335C((u32) &arg_sp28, 0U, 0U, 0x231U, (u32) &arg_sp60, 0U, 0U, 1U, lbl_11_rodata_EA8);
    arg_sp30 = arg_sp28;
    arg_sp34 = arg_sp2C;
    fn_800D23DC(&arg_sp30);
    fn_8009145C(0x3AU, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_EA4, lbl_11_rodata_E98);
block_4:
    if (!(M2C_FIELD(self, f32 *, 0x11C) < lbl_11_rodata_EB4)) {
        goto block_7;
    }
    M2C_FIELD(self, f32 *, 0x120) = (f32) (M2C_FIELD(self, f32 *, 0x120) + lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(self, f32 *, 0x120) != lbl_11_rodata_F34) {
        goto block_7;
    }
    temp_r0 = (fn_80015AB8(0) % 100) + 1;
    arg_sp3C = lbl_11_rodata_E98;
    arg_sp38 = lbl_11_rodata_E98;
    arg_sp40 = (lbl_11_rodata_E90 * ((f32) temp_r0 / lbl_11_rodata_F48)) + lbl_11_rodata_F1C;
    arg_sp10 = fn_80015AB8(0);
    arg_sp10 = fn_80015AB8(0);
    arg_sp14 = 0;
    fn_8001295C((s32) &arg_sp80, (s32) &arg_sp10, 4);
    fn_800131C4(&arg_sp44, &arg_sp38, &arg_sp80);
    arg_sp50 = M2C_FIELD(self, f32 *, 0x80) + arg_sp44;
    arg_sp54 = M2C_FIELD(self, f32 *, 0x84) + arg_sp48;
    arg_sp58 = M2C_FIELD(self, f32 *, 0x88) + arg_sp4C;
    fn_800D335C((u32) &arg_sp20, 0U, 0U, 0x230U, (u32) &arg_sp50, 0U, 0U, 1U, (lbl_11_rodata_EA4 * ((f32) fn_80015AB8(0) / lbl_11_rodata_F4C)) + lbl_11_rodata_E90);
    fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x50U, (u32) (self + 0x80), 0U, 0U, 1U, lbl_11_rodata_EA8);
    M2C_FIELD(self, f32 *, 0x120) = (f32) lbl_11_rodata_E98;
block_7:
    if (!(M2C_FIELD(self, f32 *, 0x11C) < lbl_11_rodata_E90)) {
        goto block_10;
    }
    M2C_FIELD(self, f32 *, 0x124) = (f32) (M2C_FIELD(self, f32 *, 0x124) + lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(self, f32 *, 0x124) != lbl_11_rodata_ED8) {
        goto block_10;
    }
    fn_8009145C(0x39U, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_EA4, lbl_11_rodata_E98);
    M2C_FIELD(self, f32 *, 0x124) = (f32) lbl_11_rodata_E98;
block_10:
    M2C_FIELD(self, f32 *, 0x11C) = (f32) (M2C_FIELD(self, f32 *, 0x11C) + lbl_80385B08);
    M2C_FIELD(self, f32 *, 0x12C) = (f32) lbl_11_rodata_E90;
    temp_f1 = M2C_FIELD(self, f32 *, 0x11C);
    if (!(temp_f1 > lbl_11_rodata_E90)) {
        goto block_12;
    }
    M2C_FIELD(self, f32 *, 0x12C) = (f32) (lbl_11_rodata_E90 - fn_8015F068((s32) (lbl_11_rodata_EEC * (temp_f1 - lbl_11_rodata_E90))));
block_12:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(self, f32 *, 0x11C) != lbl_11_rodata_EA4) {
        goto block_14;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) self);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
block_14:
    return;
}
