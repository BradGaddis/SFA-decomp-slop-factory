#include "types.h"

void *fn_12_19E70(u32, void *);                     /* extern */
extern void fn_12_19CB4();
extern void fn_12_19CB8();
extern void fn_12_19D68();
extern void fn_12_19DCC();
extern void fn_80020288(void *, s32, void *);
extern void fn_80123D10(void *, void *, void *, f32, f32, f32);
__declspec(section ".data") extern f32 lbl_12_rodata_AA0[];
__declspec(section ".data") extern f32 lbl_12_rodata_AA4[];
__declspec(section ".data") extern f32 lbl_12_rodata_AA8;
extern M2C_UNK lbl_802B2900;

u32 fn_12_19B18(u32 arg0, void * __restrict arg1) {
    void *self = arg1;
    u32 temp_r3;
    u8 temp_r0;
    f32 aa0;
    f32 aa4;
    f32 aa8;
    f32 *p0;
    f32 *p4;
    void *temp_r3_2;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_12_19DCC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *)(&fn_12_19D68);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *)(&fn_12_19CB8);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_12_19CB4);
        fn_80020288((void *) temp_r3, 4, (void *) fn_12_19CB8);
        M2C_FIELD(temp_r3, u16 *, 0x100) = 0x9000;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x667;
        fn_8001F4C0((void *) temp_r3, 0xC8);
        p0 = lbl_12_rodata_AA0;
        p4 = lbl_12_rodata_AA4;
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 0x10);
        aa0 = p0[0];
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 0x14);
        aa4 = *(volatile f32 *) p4;
        aa8 = lbl_12_rodata_AA8;
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 0x18);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(self, s32 *, 0x20);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(self, s32 *, 0x24);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(self, s32 *, 0x28);
        M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) M2C_FIELD(self, f32 *, 0x10);
        M2C_FIELD(temp_r3, f32 *, 0x174) = (f32) M2C_FIELD(self, f32 *, 0x14);
        M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) M2C_FIELD(self, f32 *, 0x18);
        M2C_FIELD(temp_r3, s32 *, 0x180) = (s32) M2C_FIELD(self, s32 *, 0x20);
        M2C_FIELD(temp_r3, s32 *, 0x184) = (s32) M2C_FIELD(self, s32 *, 0x24);
        M2C_FIELD(temp_r3, s32 *, 0x188) = (s32) M2C_FIELD(self, s32 *, 0x28);
        M2C_FIELD(temp_r3, f32 *, 0x194) = aa0;
        M2C_FIELD(temp_r3, f32 *, 0x190) = aa0;
        M2C_FIELD(temp_r3, f32 *, 0x198) = aa4;
        M2C_FIELD(temp_r3, f32 *, 0x160) = aa8;
        temp_r0 = M2C_FIELD(self, u8 *, 0x32);
        if (temp_r0 != 0) {
            M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) (temp_r0 * 0x64);
        } else {
            M2C_FIELD(temp_r3, s16 *, 0xE4) = 1;
        }
        M2C_FIELD(temp_r3, s8 *, 0x1F1) = (s8) (M2C_FIELD(self, u8 *, 0x31) & 0xF);
        fn_80123D10((void *) temp_r3, (void *) p4, (void *) p0,
                    aa4, aa0, (f32) M2C_FIELD(self, f32 *, 0x18));
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        temp_r3_2 = fn_12_19E70(temp_r3, self);
        if (temp_r3_2 != NULL) {
            M2C_FIELD(temp_r3_2, s32 *, 0x150) = (s32) (temp_r3 + 0x40);
        }
    }
    return temp_r3;
}
