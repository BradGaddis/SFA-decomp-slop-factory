#include "types.h"

extern f32 fn_80011CCC();                    /* extern */
__declspec(section ".data") extern f32 lbl_17_rodata_10C;
__declspec(section ".data") extern f32 lbl_17_rodata_144;
__declspec(section ".data") extern f32 lbl_17_rodata_17C;
__declspec(section ".data") extern f32 lbl_17_rodata_188;
__declspec(section ".data") extern f32 lbl_17_rodata_18C;
__declspec(section ".data") extern f32 lbl_17_rodata_190;
__declspec(section ".data") extern f32 lbl_17_rodata_194;
__declspec(section ".data") extern f32 lbl_17_rodata_198;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_C8;
__declspec(section ".data") extern f32 lbl_17_rodata_DC;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

void fn_17_4220(u8 * __restrict arg0) {
    u8 *self = arg0;
    u32 b0;
    u8 sp_frame[24] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    f32 temp_f0;
    f32 var_f3;
    s32 temp_r0;
    s32 temp_r7;
    u32 temp_ret;
    u8 *temp_r3;
    u8 *temp_r3_2;

    f32 __m2c_bw1;
    if ((s16) M2C_FIELD(self, s16 *, 0xDE) > 0) {
        goto block_2;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x27DU, (u32) (self + 0x70), 0U, 0U, 1U, lbl_17_rodata_10C);
    fn_8003CE84((u32) &lbl_802B2900, (u32) self);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    return;
block_2:
    fn_8001FDE0(self);
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_18;
    }
    if (temp_r0 >= 1) {
        goto block_6;
    }
    if (0 <= temp_r0) {
        goto block_8;
    }
    return;
block_6:
    if (temp_r0 >= 3) {
        goto block_22;
    }
    goto block_20;
block_8:
    var_f3 = lbl_17_rodata_C8;
    M2C_FIELD(self, f32 *, 0x138) = (f32) (M2C_FIELD(self, f32 *, 0x138) + (lbl_80385B08 / (lbl_17_rodata_DC + M2C_FIELD(self, f32 *, 0x134))));
    temp_f0 = M2C_FIELD(self, f32 *, 0x138);
    if (!(temp_f0 > var_f3)) {
        goto block_10;
    }
    goto block_11;
block_10:
    var_f3 = temp_f0;
block_11:
    M2C_FIELD(self, f32 *, 0x138) = var_f3;
    fn_8003B898(self + 0x80, self + 0x11C, self + 0x128, 0, ((s32)0));
    M2C_FIELD(self, s32 *, 0x90) = (s32) (M2C_FIELD(self, s32 *, 0x90) + ((s32) (M2C_FIELD(self, s32 *, 0x14C) * lbl_80385AFC) >> 8));
    ((s32)0);
    if (M2C_FIELD(self, f32 *, 0x138) != lbl_17_rodata_C8) {
        goto block_22;
    }
    M2C_FIELD(self, s32 *, 0x160) = (s32) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + (M2C_FIELD(self, s32 *, 0x108) * 4)), s32 *, 0x1BC);
    fn_8015D214(M2C_FIELD(self, s32 *, 0x160) + 0x40);
    temp_ret = fn_8015D974(fn_80011CCC(&arg_sp20, M2C_FIELD(self, s32 *, 0x160) + 0x1C8), ((s32)0));
    __m2c_bw1 = (fn_8015E050(temp_ret, (u32) (u64) temp_ret, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    fn_8015D974((*( f32 *)(void *)&__m2c_bw1), ((s32)0));
    fn_8015D25C(self + 0x170);
    M2C_FIELD(self, f32 *, 0x88) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x84) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x80) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, s32 *, 0x98) = 0;
    M2C_FIELD(self, s32 *, 0x94) = 0;
    M2C_FIELD(self, s32 *, 0x90) = 0;
    if ((M2C_FIELD(self, s32 *, 0x108) % 3) != 0) {
        goto block_16;
    }
    M2C_FIELD(self, f32 *, 0x134) = (f32) lbl_17_rodata_188;
    M2C_FIELD(self, f32 *, 0x13C) = (f32) lbl_17_rodata_17C;
    M2C_FIELD(self, s32 *, 0x150) = -0x480;
    M2C_FIELD(self, f32 *, 0x154) = (f32) lbl_17_rodata_C0;
    if ((s32) M2C_FIELD(self, s32 *, 0x108) != 0) {
        goto block_15;
    }
    M2C_FIELD(self, f32 *, 0x158) = (f32) lbl_17_rodata_18C;
    goto block_17;
block_15:
    M2C_FIELD(self, f32 *, 0x158) = (f32) lbl_17_rodata_144;
    goto block_17;
block_16:
    M2C_FIELD(self, f32 *, 0x134) = (f32) lbl_17_rodata_190;
    M2C_FIELD(self, f32 *, 0x13C) = (f32) lbl_17_rodata_194;
    M2C_FIELD(self, s32 *, 0x150) = 0x300;
    M2C_FIELD(self, f32 *, 0x154) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x158) = (f32) lbl_17_rodata_C0;
block_17:
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_18:
    M2C_FIELD(self, f32 *, 0x134) = (f32) (M2C_FIELD(self, f32 *, 0x134) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(self, f32 *, 0x134) != lbl_17_rodata_C0) {
        goto block_22;
    }
    fn_800159AC(self + 0x1B0, self + 0x40);
    temp_r3 = self + 0x140;
    M2C_FIELD(self, f32 *, 0x140) = (f32) ((M2C_FIELD(M2C_FIELD(self, void **, 0x100), f32 *, 0x140) + M2C_FIELD(self, f32 *, 0x154)) - M2C_FIELD(self, f32 *, 0x70));
    M2C_FIELD(self, f32 *, 0x144) = (f32) ((M2C_FIELD(M2C_FIELD(self, void **, 0x100), f32 *, 0x144) + M2C_FIELD(self, f32 *, 0x158)) - M2C_FIELD(self, f32 *, 0x74));
    M2C_FIELD(self, f32 *, 0x148) = (f32) (M2C_FIELD(M2C_FIELD(self, void **, 0x100), f32 *, 0x148) - M2C_FIELD(self, f32 *, 0x78));
    fn_8015E904(temp_r3, temp_r3);
    temp_r3_2 = self + 0x140;
    fn_8015E8DC(temp_r3_2, temp_r3_2, (s32) &lbl_80385B00);
    temp_r7 = (s32) (M2C_FIELD(self, s32 *, 0x150) * lbl_80385AFC) >> 8;
    M2C_FIELD(self, s32 *, 0x90) = (s32) (M2C_FIELD(self, s32 *, 0x90) - temp_r7);
    M2C_FIELD(self, f32 *, 0x1E0) = (f32) (M2C_FIELD(self, f32 *, 0x1E0) + M2C_FIELD(self, f32 *, 0x140));
    M2C_FIELD(self, f32 *, 0x1E4) = (f32) (M2C_FIELD(self, f32 *, 0x1E4) + M2C_FIELD(self, f32 *, 0x144));
    M2C_FIELD(self, f32 *, 0x1E8) = (f32) (M2C_FIELD(self, f32 *, 0x1E8) + M2C_FIELD(self, f32 *, 0x148));
    fn_800911D4(0x30U, (u32) (self + 0x70), 0U, (u32) self, (u32) temp_r7, ((s32)0), ((s32)0), lbl_17_rodata_C8, lbl_17_rodata_C0);
    M2C_FIELD(M2C_FIELD(self, void **, 0x100), s8 *, 0x23B) = 1;
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_20:
    M2C_FIELD(self, s8 *, 0x118) = 1;
    M2C_FIELD(self, s32 *, 0x90) = (s32) (M2C_FIELD(self, s32 *, 0x90) - ((s32) (M2C_FIELD(self, s32 *, 0x150) * lbl_80385AFC) >> 8));
    M2C_FIELD(self, f32 *, 0x1E0) = (f32) (M2C_FIELD(self, f32 *, 0x1E0) + M2C_FIELD(self, f32 *, 0x140));
    M2C_FIELD(self, f32 *, 0x1E4) = (f32) (M2C_FIELD(self, f32 *, 0x1E4) + M2C_FIELD(self, f32 *, 0x144));
    M2C_FIELD(self, f32 *, 0x1E8) = (f32) (M2C_FIELD(self, f32 *, 0x1E8) + M2C_FIELD(self, f32 *, 0x148));
    if (!(M2C_FIELD(self, f32 *, 0x1E8) < lbl_17_rodata_198)) {
        goto block_22;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) self);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
block_22:
    return;
}
