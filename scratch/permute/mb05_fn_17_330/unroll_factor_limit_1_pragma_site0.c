#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_17_4684(); /* extern */
extern M2C_UNK fn_17_55BC();                         /* extern */
extern M2C_UNK fn_17_87C();                          /* extern */
extern M2C_UNK fn_17_99F8();                         /* extern */
extern M2C_UNK fn_800C29C4();                              /* extern */
extern void fn_17_3B50();
extern void fn_17_820();
extern void fn_17_B4B4();
extern void fn_17_B500();
extern void fn_17_B548();
__declspec(section ".data") extern M2C_UNK lbl_17_data_E8;
__declspec(section ".data") extern const f32 lbl_17_rodata_C0;
__declspec(section ".data") extern const f32 lbl_17_rodata_C4;
__declspec(section ".data") extern const f32 lbl_17_rodata_C8;
__declspec(section ".data") extern f32 lbl_17_rodata_CC;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8003D75C;
void fn_17_330(void * __restrict arg0) {
    void *self = arg0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 b0;

    temp_r3 = fn_8001DB04((u32) M2C_FIELD(self, u8 *, 0x14C));
    if (temp_r3 == 0) {
        goto block_18;
    }
    fn_800C29C4();
    M2C_FIELD(self, f32 *, 0xC4) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, s32 *, 0xC8) = 0;
    M2C_FIELD(self, s32 *, 0xCC) = (s32) M2C_FIELD(self, s32 *, 0xC8);
    M2C_FIELD(self, s32 *, 0xC0) = 0;
    M2C_FIELD(self, s8 *, 0xD0) = 0;
    M2C_FIELD(self, f32 *, 0x100) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x108) = (f32) lbl_17_rodata_C4;
    M2C_FIELD(self, f32 *, 0x10C) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x114) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x11C) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x120) = (f32) lbl_17_rodata_C8;
    M2C_FIELD(self, f32 *, 0x128) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, f32 *, 0x124) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, u32 *, 0x12C) = temp_r3;
    M2C_FIELD(self, u8 ***, 0x130) = (unsigned char **) ((s32) M2C_FIELD(temp_r3, M2C_UNK *, 0));
    M2C_FIELD(self, s32 *, 0x150) = 0;
    M2C_FIELD(self, s32 *, 0x154) = 0;
    M2C_FIELD(self, f32 *, 0x158) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, s16 *, 0x15C) = -1;
    M2C_FIELD(self, s8 *, 0x15E) = 0;
    M2C_FIELD(self, f32 *, 0x160) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, s16 *, 0x164) = -1;
    M2C_FIELD(self, s8 *, 0x166) = 0;
    M2C_FIELD(self, s8 *, 0x168) = 0;
    M2C_FIELD(self, s8 *, 0x178) = 0;
    M2C_FIELD(self, s8 *, 0x17E) = 0;
    M2C_FIELD(self, s8 *, 0x184) = 0;
    M2C_FIELD(self, s8 *, 0x18A) = 0;
    M2C_FIELD(self, s8 *, 0x190) = 0;
    M2C_FIELD(self, s8 *, 0x196) = 0;
    M2C_FIELD(self, s8 *, 0x21D) = 0;
    M2C_FIELD(self, s8 *, 0x169) = 0;
    M2C_FIELD(self, s8 *, 0x179) = 0;
    M2C_FIELD(self, s8 *, 0x17F) = 0;
    M2C_FIELD(self, s8 *, 0x185) = 0;
    M2C_FIELD(self, s8 *, 0x18B) = 0;
    M2C_FIELD(self, s8 *, 0x191) = 0;
    M2C_FIELD(self, s8 *, 0x197) = 0;
    M2C_FIELD(self, s8 *, 0x21E) = 0;
    M2C_FIELD(self, s8 *, 0x16A) = 0;
    M2C_FIELD(self, s8 *, 0x17A) = 0;
    M2C_FIELD(self, s8 *, 0x180) = 0;
    M2C_FIELD(self, s8 *, 0x186) = 0;
    M2C_FIELD(self, s8 *, 0x18C) = 0;
    M2C_FIELD(self, s8 *, 0x192) = 0;
    M2C_FIELD(self, s8 *, 0x198) = 0;
    M2C_FIELD(self, s8 *, 0x21F) = 0;
    M2C_FIELD(self, s8 *, 0x16B) = 0;
    M2C_FIELD(self, s8 *, 0x17B) = 0;
    M2C_FIELD(self, s8 *, 0x181) = 0;
    M2C_FIELD(self, s8 *, 0x187) = 0;
    M2C_FIELD(self, s8 *, 0x18D) = 0;
    M2C_FIELD(self, s8 *, 0x193) = 0;
    M2C_FIELD(self, s8 *, 0x199) = 0;
    M2C_FIELD(self, s8 *, 0x220) = 0;
    M2C_FIELD(self, s8 *, 0x16C) = 0;
    M2C_FIELD(self, s8 *, 0x17C) = 0;
    M2C_FIELD(self, s8 *, 0x182) = 0;
    M2C_FIELD(self, s8 *, 0x188) = 0;
    M2C_FIELD(self, s8 *, 0x18E) = 0;
    M2C_FIELD(self, s8 *, 0x194) = 0;
    M2C_FIELD(self, s8 *, 0x19A) = 0;
    M2C_FIELD(self, s8 *, 0x221) = 0;
    M2C_FIELD(self, s8 *, 0x16D) = 0;
    M2C_FIELD(self, s8 *, 0x17D) = 0;
    M2C_FIELD(self, s8 *, 0x183) = 0;
    M2C_FIELD(self, s8 *, 0x189) = 0;
    M2C_FIELD(self, s8 *, 0x18F) = 0;
    M2C_FIELD(self, s8 *, 0x195) = 0;
    M2C_FIELD(self, s8 *, 0x19B) = 0;
    M2C_FIELD(self, s8 *, 0x222) = 0;
    M2C_FIELD(self, s8 *, 0x14D) = 0;
    M2C_FIELD(self, s8 *, 0x170) = 0;
    M2C_FIELD(self, s8 *, 0x171) = 0;
    M2C_FIELD(self, s8 *, 0x172) = 0;
    M2C_FIELD(self, s8 *, 0x173) = 0;
    M2C_FIELD(self, s8 *, 0x174) = 0;
    M2C_FIELD(self, s8 *, 0x175) = 0;
    M2C_FIELD(self, s8 *, 0x176) = 0;
    M2C_FIELD(self, s8 *, 0x177) = 0;
    M2C_FIELD(self, s8 *, 0x19C) = 0;
    M2C_FIELD(self, s8 *, 0x19D) = 0;
    M2C_FIELD(self, f32 *, 0x1A0) = (f32) lbl_17_rodata_CC;
    M2C_FIELD(self, s8 *, 0x1FC) = 0;
    M2C_FIELD(self, s8 *, 0x1FD) = 1;
    M2C_FIELD(self, s8 *, 0x1FE) = 0;
    M2C_FIELD(self, s8 *, 0x1FF) = 0;
    M2C_FIELD(self, s32 *, 0x204) = 0;
    M2C_FIELD(self, s32 *, 0x208) = 0;
    M2C_FIELD(self, s8 *, 0x20C) = 0;
    M2C_FIELD(self, s8 *, 0x20D) = 0;
    M2C_FIELD(self, s8 *, 0x20E) = 0;
    M2C_FIELD(self, s8 *, 0x20F) = 0;
    M2C_FIELD(self, s32 *, 0x214) = 0;
    M2C_FIELD(self, s8 *, 0x21C) = 0;
    M2C_FIELD(self, s8 *, 0x22C) = 0;
    M2C_FIELD(self, s8 *, 0x22D) = 4;
    M2C_FIELD(self, s8 *, 0x22E) = 3;
    M2C_FIELD(self, s8 *, 0x22F) = 0;
    M2C_FIELD(self, s8 *, 0x230) = 0;
    M2C_FIELD(self, s32 *, 0x234) = -1;
    M2C_FIELD(self, s8 *, 0x238) = 0;
    M2C_FIELD(self, s8 *, 0x239) = 0;
    M2C_FIELD(self, s8 *, 0x23A) = 0;
    M2C_FIELD(self, s8 *, 0x23B) = 0;
    M2C_FIELD(self, s8 *, 0x23C) = 0;
    M2C_FIELD(self, s8 *, 0x23D) = 0;
    M2C_FIELD(self, s8 *, 0x23E) = 0;
    M2C_FIELD(self, s8 *, 0x23F) = 0;
    M2C_FIELD(self, s8 *, 0x240) = 0;
    M2C_FIELD(self, s8 *, 0x241) = 0;
    M2C_FIELD(self, s8 *, 0x242) = 0;
    M2C_FIELD(self, s32 *, 0x244) = 0;
    M2C_FIELD(self, s32 *, 0x248) = 0;
    M2C_FIELD(self, s32 *, 0x24C) = 0;
    M2C_FIELD(self, s32 *, 0x250) = 0;
    M2C_FIELD(self, s32 *, 0x254) = 0;
    M2C_FIELD(self, s32 *, 0x258) = 0;
    M2C_FIELD(self, s32 *, 0x25C) = 0;
    M2C_FIELD(self, s32 *, 0x260) = 0;
    M2C_FIELD(self, s32 *, 0x264) = 0;
    M2C_FIELD(self, s32 *, 0x268) = 0;
    M2C_FIELD(self, s32 *, 0x26C) = 0;
    M2C_FIELD(self, f32 *, 0x270) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(self, M2C_UNK (**)(void *), 0x20) = fn_17_87C;
    M2C_FIELD(self, M2C_UNK **, 0x24) = (int *) (&fn_17_820);
    fn_17_4684(self, fn_17_87C, 3, 4, -1, 0, lbl_17_rodata_C4, lbl_17_rodata_C0);
    fn_17_55BC(self);
    fn_17_99F8(self);
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x100);
    temp_r3_2 = temp_ret;
    if (temp_r3_2 == 0) {
        goto block_8;
    }
    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3_2, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_17_B500);
    M2C_FIELD(temp_r3_2, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_17_B4B4);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0) < 0) {
        goto block_4;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0);
    goto block_5;
block_4:
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
block_5:
    M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 8);
    M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0xC);
    M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x10);
    M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 4) < 0) {
        goto block_7;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_17_data_E8, s32 *, 4), temp_r3_2, 0U, temp_r3_2 + 0x40, 0x1801U);
    M2C_FIELD(temp_r3_2, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
block_7:
    M2C_FIELD(temp_r3_2, s8 *, 0xCC) = 7;
block_8:
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x100);
    *((s32 *) &temp_r3_3) = temp_ret_2;
    if (temp_r3_3 == 0) {
        goto block_15;
    }
    fn_8002010C(temp_r3_3, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_3, s16 *, 0xE4) = 0;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC4) = (int *) (&fn_17_B500);
    M2C_FIELD(temp_r3_3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = (int *) (&fn_17_B4B4);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x3C) < 0) {
        goto block_11;
    }
    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = (s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x3C);
    goto block_12;
block_11:
    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = NULL;
    M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) & 0xFFFE);
block_12:
    M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x44);
    M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x48);
    M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_17_data_E8, f32 *, 0x4C);
    M2C_FIELD(temp_r3_3, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3_3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 0xB0) | 0x80);
    if ((s32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x40) < 0) {
        goto block_14;
    }
    M2C_FIELD(temp_r3_3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(&lbl_17_data_E8, s32 *, 0x40), temp_r3_3, 0U, temp_r3_3 + 0x40, 0x1801U);
    M2C_FIELD(temp_r3_3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 0xC8) | 0x2000);
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (int *) (&fn_17_B548);
block_14:
    M2C_FIELD(temp_r3_3, s8 *, 0xCC) = 7;
block_15:
    temp_r3_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x3C);
    if (temp_r3_4 == 0) {
        goto block_17;
    }
    M2C_FIELD(temp_r3_4, void **, 0x38) = self;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = (int *) (&fn_17_3B50);
block_17:
    fn_17_87C(self);
block_18:
    return;
}
