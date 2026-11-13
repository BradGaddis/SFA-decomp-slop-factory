#include "types.h"

extern M2C_UNK fn_11_3607C(); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_3A0;
__declspec(section ".data") extern const f32 lbl_11_rodata_3BC;
__declspec(section ".data") extern f32 lbl_11_rodata_3E8;
__declspec(section ".data") extern f32 lbl_11_rodata_3F8;
__declspec(section ".data") extern f32 lbl_11_rodata_410;
__declspec(section ".data") extern f32 lbl_11_rodata_414;
__declspec(section ".data") extern f32 lbl_11_rodata_418;
__declspec(section ".data") extern f32 lbl_11_rodata_41C;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_1F88(u8 * __restrict arg0) {
    u16 s0;
    u8 *self = arg0;
    u8 sp_frame[44] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    M2C_UNK (*temp_r12)(void *);
    M2C_UNK (*temp_r12_2)(void *);
    s32 temp_r0;

    fn_8001FDE0(self);
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_13;
    }
    if ((temp_r0 >= 2) != 0) {
        goto block_5;
    }
    if (temp_r0 == 0) {
        goto block_7;
    }
    if ((temp_r0 >= 0) != 0) {
        goto block_9;
    }
    goto block_20;
block_5:
    if ((temp_r0 >= 4) != 0) {
        goto block_20;
    }
    goto block_18;
block_7:
    temp_r12 = M2C_FIELD(self, M2C_UNK (**)(void *), 0x190);
    if (temp_r12 == NULL) {
        goto block_20;
    }
    temp_r12(self + 0x120);
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
block_9:
    fn_800208FC((u32) self, (u32) (self + 0x120), (u32) (self + 0x140), (u32) &arg_sp20, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    if (!(arg_sp20 < lbl_11_rodata_410)) {
        goto block_20;
    }
    temp_r12_2 = M2C_FIELD(self, M2C_UNK (**)(void *), 0x194);
    if (temp_r12_2 == NULL) {
        goto block_12;
    }
    temp_r12_2(self + 0x120);
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    goto block_20;
block_12:
    M2C_FIELD(self, s32 *, 0x34) = 0;
    goto block_20;
block_13:
    fn_800208FC((u32) self, (u32) (self + 0x120), (u32) (self + 0x140), (u32) &arg_sp18, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    if (!(arg_sp18 < lbl_11_rodata_410)) {
        goto block_15;
    }
    fn_8015E8DC(&arg_sp30, self + 0x160, (s32) &lbl_11_rodata_3A0);
    arg_sp34 += lbl_11_rodata_3BC;
    M2C_FIELD(self, f32 *, 0x120) = (f32) (M2C_FIELD(self, f32 *, 0x120) + arg_sp30);
    M2C_FIELD(self, f32 *, 0x124) = (f32) (M2C_FIELD(self, f32 *, 0x124) + arg_sp34);
    M2C_FIELD(self, f32 *, 0x128) = (f32) (M2C_FIELD(self, f32 *, 0x128) + arg_sp38);
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    goto block_20;
block_15:
    if (!(arg_sp18 < lbl_11_rodata_3E8)) {
        goto block_20;
    }
    M2C_FIELD(self, f32 *, 0x130) = (f32) (M2C_FIELD(self, f32 *, 0x130) - lbl_80385B08);
    if (!(M2C_FIELD(self, f32 *, 0x130) < lbl_11_rodata_3F8)) {
        goto block_20;
    }
    fn_800284DC((u32) self, (u32) (self + 0x80), (u32) (self + 0x160), 0x89U);
    M2C_FIELD(self, f32 *, 0x130) = (f32) lbl_11_rodata_414;
    goto block_20;
block_18:
    fn_800208FC((u32) self, (u32) (self + 0x120), (u32) (self + 0x140), (u32) &arg_sp10, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    if (!(arg_sp10 < lbl_11_rodata_410)) {
        goto block_20;
    }
    M2C_FIELD(self, s32 *, 0x34) = 0;
block_20:
    fn_8001F770((u32) self);
    if ((u16) M2C_FIELD(self, u16 *, 0xE2) == 0) {
        goto block_24;
    }
    if ((s16) M2C_FIELD(self, s16 *, 0xDE) > 0) {
        goto block_23;
    }
    fn_11_3607C(M2C_FIELD(self, s32 *, 0x10), M2C_FIELD(self, s16 *, 0xF4), self + 0x80, self + 0x90, 0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    return;
block_23:
    fn_8009145C(0x36U, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_418, lbl_11_rodata_3F8);
    M2C_FIELD(self, u16 *, 0xE2) = 0U;
    M2C_FIELD(self, f32 *, 0x134) = (f32) lbl_11_rodata_41C;
block_24:
    M2C_FIELD(self, f32 *, 0x134) = (f32) (M2C_FIELD(self, f32 *, 0x134) - lbl_80385B08);
    fn_800FE83C(M2C_FIELD(self, s32 *, 0x94), 2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    return;
}
