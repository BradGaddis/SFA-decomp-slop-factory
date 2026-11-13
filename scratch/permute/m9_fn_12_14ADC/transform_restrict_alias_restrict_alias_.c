#include "types.h"

extern M2C_UNK fn_12_14FCC();                   /* extern */
extern void fn_12_14D24();
extern void fn_12_14DFC();
extern void fn_12_14EA4();
extern void fn_12_15434();
extern void fn_12_154A4();
extern void fn_12_15530();
extern void fn_12_156AC();
__declspec(section ".data") extern const f32 lbl_12_rodata_93C;
__declspec(section ".data") extern const f32 lbl_12_rodata_940;
__declspec(section ".data") extern f32 lbl_12_rodata_944;
extern M2C_UNK lbl_80230734;
extern M2C_UNK lbl_80232E38;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_801239BC;
u32 fn_12_14ADC(s32 arg0, void * __restrict arg1) {
    void *self = arg1;
    u32 temp_r3;
    u32 temp_ret;
    u8 temp_r0;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_12;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s16 *, 0xC8) = 0xC100;
    M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) (fn_801239BC);
    if (!(M2C_FIELD(self, u8 *, 0x31) & 0xF)) {
        goto block_8;
    }
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_14EA4);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_14DFC);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_14D24);
    fn_80020288((s32) temp_r3, 4);
    M2C_FIELD(temp_r3, s16 *, 0x100) = 0x9000;
    if ((u16) M2C_FIELD(self, u16 *, 2) != 0x1E) {
        goto block_4;
    }
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x5E8;
    M2C_FIELD(temp_r3, s32 *, 0x30C) = 0x40;
    M2C_FIELD(temp_r3, s16 *, 0xE0) = 0x1388;
    M2C_FIELD(temp_r3, s16 *, 0xDE) = 0x1388;
    goto block_5;
block_4:
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x15D9;
    M2C_FIELD(temp_r3, s32 *, 0x30C) = 0x41;
    M2C_FIELD(temp_r3, s16 *, 0xE0) = 0x1F40;
    M2C_FIELD(temp_r3, s16 *, 0xDE) = 0x1F40;
block_5:
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 0x10);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 0x14);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 0x18);
    M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(self, s32 *, 0x20);
    M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(self, s32 *, 0x24);
    M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(self, s32 *, 0x28);
    M2C_FIELD(temp_r3, f32 *, 0x1A0) = (f32) M2C_FIELD(self, f32 *, 0x10);
    M2C_FIELD(temp_r3, f32 *, 0x1A4) = (f32) M2C_FIELD(self, f32 *, 0x14);
    M2C_FIELD(temp_r3, f32 *, 0x1A8) = (f32) M2C_FIELD(self, f32 *, 0x18);
    M2C_FIELD(temp_r3, f32 *, 0x1C4) = (f32) lbl_12_rodata_93C;
    M2C_FIELD(temp_r3, f32 *, 0x1C0) = (f32) lbl_12_rodata_93C;
    M2C_FIELD(temp_r3, f32 *, 0x1C8) = (f32) lbl_12_rodata_940;
    M2C_FIELD(temp_r3, u8 *, 0xAC) = 2U;
    fn_80123974(temp_r3 + 0x120, temp_r3 + 0x90, (s32) M2C_FIELD(temp_r3, u8 *, 0xAC));
    M2C_FIELD(temp_r3, f32 *, 0x19C) = (f32) lbl_12_rodata_944;
    temp_r0 = M2C_FIELD(self, u8 *, 0x32);
    if (temp_r0 == 0) {
        goto block_7;
    }
    M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) (temp_r0 * 0x64);
    goto block_11;
block_7:
    M2C_FIELD(temp_r3, s16 *, 0xE4) = 8;
    goto block_11;
block_8:
    M2C_FIELD(temp_r3, u32 *, 0x150) = fn_80094DE8((u32) (&lbl_80230734 + 0x9C), (u32) (&lbl_80232E38 + 0xA50));
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x150) != 0) {
        goto block_10;
    }
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
    return 0U;
block_10:
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_156AC);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_15530);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_154A4);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_15434);
    fn_80020288((s32) temp_r3, 4);
    fn_12_14FCC(temp_r3, self);
block_11:
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
block_12:
    return temp_r3;
}
