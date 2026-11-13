#include "types.h"

extern f32 fn_80011CCC();                    /* extern */
__declspec(section ".data") extern f32 lbl_17_rodata_108;
__declspec(section ".data") extern f32 lbl_17_rodata_1A8;
__declspec(section ".data") extern f32 lbl_17_rodata_214;
__declspec(section ".data") extern f32 lbl_17_rodata_218;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_C8;
__declspec(section ".data") extern f32 lbl_17_rodata_CC;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

void fn_17_AA04(u8 * __restrict arg0) {
    u8 *self = arg0;
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    s32 temp_r0;
    s32 temp_r30;
    s32 temp_r4;
    s32 temp_r5;
    u32 temp_ret;

    f32 __m2c_bw1;
    if (M2C_FIELD(self, s16 *, 0xDE) > 0) {
        goto block_4;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) (self + 0x70), 0U, 0U, 1U, lbl_17_rodata_1A8);
    if ((s32) M2C_FIELD(self, s32 *, 0x34) >= 2) {
        goto block_3;
    }
    M2C_FIELD((M2C_FIELD(self, s32 *, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x190) = 1;
block_3:
    fn_8003CE84((u32) &lbl_802B2900, (u32) self);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    return;
block_4:
    if ((u8) M2C_FIELD(self, u8 *, 0x118) == 0) {
        goto block_6;
    }
    M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_17_rodata_C8;
    M2C_FIELD(self, u8 *, 0x118) = 0U;
block_6:
    fn_8001FDE0(self);
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_20;
    }
    if ((temp_r0 >= 2) != 0) {
        goto block_11;
    }
    if (temp_r0 == 0) {
        goto block_13;
    }
    if ((temp_r0 >= 0) != 0) {
        goto block_15;
    }
    return;
block_11:
    if ((temp_r0 >= 4) != 0) {
        goto block_24;
    }
    goto block_22;
block_13:
    temp_r5 = M2C_FIELD(self, s32 *, 0x100);
    temp_r4 = M2C_FIELD(self, s32 *, 0x10C);
    if ((u8) M2C_FIELD((u8 *) temp_r4, u8 *, temp_r5 + 0x17E) != 3) {
        goto block_24;
    }
    M2C_FIELD(self, s32 *, 0x12C) = (s32) M2C_FIELD((temp_r5 + (temp_r4 * 4)), s32 *, 0x1BC);
    fn_8015D214(M2C_FIELD(self, s32 *, 0x12C) + 0x40);
    /* add `extern f32 fn_8015D974(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015D974(fn_80011CCC(&arg_sp30, M2C_FIELD(self, s32 *, 0x12C) + 0x318), M2C_ERROR(/* Read from unset register $f2 */));
    __m2c_bw1 = (fn_8015E050(temp_ret, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    fn_8015D974((*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */));
    fn_8015D25C(self + 0x130);
    M2C_FIELD(self, f32 *, 0x88) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x84) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x80) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, s32 *, 0x98) = 0;
    M2C_FIELD(self, s32 *, 0x94) = 0;
    M2C_FIELD(self, s32 *, 0x90) = 0;
    M2C_FIELD(self, s32 *, 0x114) = 1;
    M2C_FIELD(self, f32 *, 0x128) = (f32) lbl_17_rodata_108;
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_15:
    temp_f2 = M2C_FIELD(self, f32 *, 0x128);
    if (!(temp_f2 > lbl_17_rodata_C0)) {
        goto block_18;
    }
    M2C_FIELD(self, f32 *, 0x128) = (f32) (temp_f2 - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(self, f32 *, 0x128) != lbl_17_rodata_C0) {
        goto block_18;
    }
    M2C_FIELD(self, u16 *, 0xC8) = (u16) (M2C_FIELD(self, u16 *, 0xC8) | 0x8000);
block_18:
    if ((u8) M2C_FIELD((M2C_FIELD(self, s32 *, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x17E) != 8) {
        goto block_24;
    }
    M2C_FIELD(self, f32 *, 0x128) = (f32) lbl_17_rodata_214;
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_20:
    M2C_FIELD(self, f32 *, 0x128) = (f32) (M2C_FIELD(self, f32 *, 0x128) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(self, f32 *, 0x128) != lbl_17_rodata_C0) {
        goto block_24;
    }
    temp_r30 = M2C_FIELD(self, s32 *, 0x10C) * 0x2AAA;
    temp_f31 = lbl_17_rodata_218 * fn_8015F068(temp_r30);
    temp_f2_2 = lbl_17_rodata_218 * fn_8015EFD0(temp_r30);
    arg_sp18 = temp_f31 - M2C_FIELD(self, f32 *, 0x70);
    arg_sp1C = temp_f2_2 - M2C_FIELD(self, f32 *, 0x74);
    arg_sp20 = lbl_17_rodata_C0 - M2C_FIELD(self, f32 *, 0x78);
    fn_8015E904(&arg_sp18, &arg_sp18);
    fn_8015E8DC(self + 0x11C, &arg_sp18, (s32) &lbl_17_rodata_CC);
    M2C_FIELD(self, s32 *, 0x114) = 2;
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    return;
block_22:
    fn_8015D214((s32) (self + 0x40));
    fn_8015D2A4((u32) ((s32) -(lbl_80385AFC << 0xA) >> 8), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D25C(self + 0x40);
    M2C_FIELD(self, f32 *, 0x70) = (f32) (M2C_FIELD(self, f32 *, 0x70) + M2C_FIELD(self, f32 *, 0x11C));
    M2C_FIELD(self, f32 *, 0x74) = (f32) (M2C_FIELD(self, f32 *, 0x74) + M2C_FIELD(self, f32 *, 0x120));
    M2C_FIELD(self, f32 *, 0x78) = (f32) (M2C_FIELD(self, f32 *, 0x78) + M2C_FIELD(self, f32 *, 0x124));
    if (!(M2C_FIELD(self, f32 *, 0x78) < lbl_17_rodata_C0)) {
        goto block_24;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) self);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
block_24:
    return;
}
