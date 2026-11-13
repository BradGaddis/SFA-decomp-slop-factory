#include "types.h"

extern M2C_UNK fn_4_2A68();                                /* extern */
extern s32 fn_4_37E0();         /* extern */
__declspec(section ".data") extern const f32 lbl_4_rodata_118;
__declspec(section ".data") extern f32 lbl_4_rodata_11C;
__declspec(section ".data") extern f32 lbl_4_rodata_124;
__declspec(section ".data") extern f32 lbl_4_rodata_128;
extern M2C_UNK lbl_802A2B60;
extern u8 lbl_802A2E54;
extern f32 lbl_80385B08;

void fn_4_2C7C(u8 * __restrict arg0) {
    u8 *self = arg0;
    u8 sp_frame[92] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(s32 *)(sp_frame + 0x0))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp30 (*(f32 *)(sp_frame + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))
#define arg_sp40 (*(void* *)(sp_frame + 0x30))
#define arg_sp44 (*(f32 *)(sp_frame + 0x34))
#define arg_sp48 (*(f32 *)(sp_frame + 0x38))
#define arg_sp4C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x40))
#define arg_sp60 (*(u8 *)(sp_frame + 0x50))
#define arg_sp64 (*(s32 *)(sp_frame + 0x54))
#define arg_sp68 (*(u16 *)(sp_frame + 0x58))

    u16 temp_r4;
    u16 temp_r6;

    if (!(lbl_802A2E54 & 1)) {
        goto block_2;
    }
    fn_4_2A68();
block_2:
    if ((u16) M2C_FIELD(self, u16 *, 8) >= (u16) M2C_FIELD(self, u16 *, 0x9C)) {
        goto block_37;
    }
    M2C_FIELD(self, f32 *, 0x98) = (f32) (M2C_FIELD(self, f32 *, 0x98) - lbl_80385B08);
    if (M2C_FIELD(self, f32 *, 0x98) > lbl_4_rodata_118) {
        goto block_37;
    }
    temp_r4 = M2C_FIELD(self, u16 *, 0x9E);
    if ((u16) M2C_FIELD(self, u16 *, 0xA0) < temp_r4) {
        goto block_6;
    }
    fn_80031188(self + 0xA2, (s32) temp_r4);
    M2C_FIELD(self, u16 *, 0xA0) = 0U;
block_6:
    temp_r6 = M2C_FIELD(self, u16 *, 0xA0);
    M2C_FIELD(self, u16 *, 0xA0) = (u16) (temp_r6 + 1);
    if (fn_4_37E0(&arg_sp30, &arg_sp20, &arg_sp10, M2C_FIELD((self + temp_r6), u8 *, 0xA2)) != -1) {
        goto block_8;
    }
    M2C_FIELD(self, f32 *, 0x98) = (f32) lbl_4_rodata_124;
    return;
block_8:
    arg_sp40 = self;
    arg_sp64 = 0x70;
    arg_sp68 = 0xFFFF;
    arg_sp60 = 1;
    arg_sp44 = arg_sp30;
    arg_sp48 = arg_sp34;
    arg_sp4C = arg_sp38;
    arg_sp50 = lbl_4_rodata_128;
    if (fn_8002516C((u32) &arg_sp40, arg_sp38) == 0) {
        goto block_10;
    }
    M2C_FIELD(self, f32 *, 0x98) = (f32) lbl_4_rodata_11C;
    return;
block_10:
    if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188) == 0) {
        goto block_36;
    }
    if (arg_sp10 == 2) {
        goto block_27;
    }
    if (arg_sp10 >= 2) {
        goto block_16;
    }
    if (arg_sp10 == 0) {
        goto block_36;
    }
    if (arg_sp10 >= 0) {
        goto block_18;
    }
    goto block_36;
block_16:
    if (arg_sp10 >= 4) {
        goto block_36;
    }
    goto block_35;
block_18:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
        goto block_25;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 1) {
        goto block_22;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 0) {
        goto block_24;
    }
    goto block_36;
block_22:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 3) {
        goto block_36;
    }
    goto block_26;
block_24:
    fn_8004A790(M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), (u32) &arg_sp30, (u32) (s16) arg_sp24, 0U);
    goto block_36;
block_25:
    fn_80050F24(M2C_FIELD(&lbl_802A2B60, u32 *, 0x188));
    goto block_36;
block_26:
    fn_80055430((s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), 0);
    goto block_36;
block_27:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
        goto block_36;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 1) {
        goto block_31;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 0) {
        goto block_33;
    }
    goto block_36;
block_31:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) >= 3) {
        goto block_36;
    }
    goto block_34;
block_33:
    fn_8004A790(M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), (u32) &arg_sp30, (u32) (s16) arg_sp24, 1U);
    goto block_36;
block_34:
    fn_80055430((s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), 1);
    goto block_36;
block_35:
    fn_8002C0E8((s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), (s32) &arg_sp30, (s32) (s16) arg_sp24, 1);
block_36:
    M2C_FIELD(self, f32 *, 0x98) = (f32) lbl_4_rodata_11C;
block_37:
    return;
}
