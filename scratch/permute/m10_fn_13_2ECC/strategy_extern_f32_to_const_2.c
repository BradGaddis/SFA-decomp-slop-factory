#include "types.h"

extern void fn_13_2B50();
__declspec(section ".data") extern M2C_UNK lbl_13_data_80;
__declspec(section ".data") extern s16 lbl_13_rodata_1B8;
__declspec(section ".data") extern f32 lbl_13_rodata_1C0;
__declspec(section ".data") extern f32 lbl_13_rodata_1C4;
__declspec(section ".data") extern const f32 lbl_13_rodata_1E8;
__declspec(section ".data") extern const f32 lbl_13_rodata_1EC;
__declspec(section ".data") extern f32 lbl_13_rodata_1F0;
extern M2C_UNK lbl_802B2900;

u32 fn_13_2ECC(s32 arg0, void * __restrict arg1, s16 arg2) {
    u16 s0;
    void *self = arg1;
    s16 temp_r6;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 b0;

    if (self == NULL) {
        return 0U;
    }
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), ((s32)0));
        M2C_FIELD(temp_r3, s16 *, 0x178) = arg2;
        if ((s16) M2C_FIELD(temp_r3, s16 *, 0x178) != 0) {
            M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) lbl_13_rodata_1B8;
        } else {
            temp_r6 = M2C_FIELD(self, s16 *, 0x14);
            temp_r3_2 = fn_800554C8(temp_r3, 0U, temp_r6 >= 5, (u32) temp_r6);
            M2C_FIELD(temp_r3, u32 *, 0x17C) = temp_r3_2;
            if (temp_r3_2 != 0) {
                M2C_FIELD(temp_r3, u8 ***, 0x180) = (unsigned char **) ((s32) M2C_FIELD(temp_r3_2, M2C_UNK *, 0));
            }
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
        }
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_13_2B50);
        M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_13_rodata_1E8;
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_13_rodata_1C4;
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 0xC);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 0x10);
        M2C_FIELD(temp_r3, s16 *, 0x176) = (s16) (s8) *((u8 *)&lbl_13_data_80 + M2C_FIELD(self, s16 *, 0x14));
        M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) M2C_FIELD(self, s16 *, 2);
        M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
        M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) M2C_FIELD(self, s16 *, 0x16);
        M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) M2C_FIELD(self, s16 *, 0x18);
        fn_80020BC4(temp_r3 + 0x100);
        if ((s16) M2C_FIELD(temp_r3, s16 *, 0x178) != 0) {
            M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_13_rodata_1EC;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_13_rodata_1C0;
        } else {
            M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_13_rodata_1F0;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_13_rodata_1EC;
        }
    }
    return temp_r3;
}
