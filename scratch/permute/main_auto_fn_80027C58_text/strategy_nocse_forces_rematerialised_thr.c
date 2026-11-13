#include "types.h"

void *memset(void *, u32, u32);
extern u8 lbl_802A2B60[];
extern u8 lbl_802A3050[];
extern u8 lbl_802B2900[];
extern const f32 lbl_803870B8;
extern const f64 lbl_803870C0;
extern f32 lbl_803870C8;
extern const f32 lbl_803870D8;

void fn_800264B8(void);

void *fn_8003D1D4(void *, u32, u32, u32);
void *fn_8001F194(u32, void *);
void fn_800D335C(void *, void *, u32, u32, void *, u32, u32, u32, f32);
void fn_8009145C(u32, void *, u32, u32, f32, f32);
void fn_800CDEF4(u32, s32, u32, void *, u32, u32, f32);
void fn_80025264(void *, f64);

void fn_80027C58(u32 arg0, u8 * __restrict arg1, s32 arg2, u32 arg3, u32 arg4) {
    u8 *self = arg1;
    u8 sp10[0x2C];
    u8 sp8[8];

    if (arg2 >= 0) {
    keep the source, add -opt nocse so 0xA8 is reloaded per chain {
        return;
    }
    if ((arg2 == 0x17) || (arg2 == 0x20)) {
        u8 *temp_r3;
        u8 *temp_r3_2;

        temp_r3 = fn_8003D1D4(lbl_802B2900, M2C_FIELD(lbl_802A2B60, u32 *, 0x18C), -1U, 0x400U);
        if (temp_r3 != NULL) {
            temp_r3_2 = fn_8001F194((u32) (u16) arg2, temp_r3);
            M2C_FIELD(temp_r3, void **, 0x20) = (void *) fn_800264B8;
            M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
            M2C_FIELD(temp_r3, u32 *, 0xC0) = arg2;
            M2C_FIELD(temp_r3, s16 *, 0xD4) = (s16) arg4;
            M2C_FIELD(temp_r3, f32 *, 0xC4) = lbl_803870B8;
            M2C_FIELD(temp_r3, f32 *, 0xC8) = lbl_803870D8;
            M2C_FIELD(temp_r3, f32 *, 0xCC) = lbl_803870B8;
            M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_2, s16 *, 6);
            M2C_FIELD(temp_r3, f32 *, 0x80) = M2C_FIELD(self, f32 *, 0);
            M2C_FIELD(temp_r3, f32 *, 0x84) = M2C_FIELD(self, f32 *, 4);
            M2C_FIELD(temp_r3, f32 *, 0x88) = M2C_FIELD(self, f32 *, 8);
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
            fn_800D335C(sp8, temp_r3 + 0xD8, 0U, 0x2A2U, self, 0U, 0U, 1U, lbl_803870C8);
        }
        fn_8009145C(0x85U, self, 0U, 0U, lbl_803870C8, lbl_803870B8);
        return;
    }
    {
        u8 *temp_r28;

        temp_r28 = lbl_802A3050 + (arg2 * 0x28);
        if (M2C_FIELD(temp_r28, s16 *, 6) >= 0) {
            fn_8009145C(0x82U, self, 0U, 0U, lbl_803870C8, lbl_803870B8);
            fn_800CDEF4(0U, arg2, (u32) (u16) arg3, self, 0U, 1U, lbl_803870C8);
            memset(sp10, 0, 0x2C);
            M2C_FIELD(sp10, u32 *, 0) = arg0;
            M2C_FIELD(sp10, u32 *, 0x24) = 0xF70;
            M2C_FIELD(sp10, u8 *, 0x20) = 1;
            M2C_FIELD(sp10, f32 *, 4) = M2C_FIELD(self, f32 *, 0);
            M2C_FIELD(sp10, f32 *, 8) = M2C_FIELD(self, f32 *, 4);
            M2C_FIELD(sp10, f32 *, 0xC) = M2C_FIELD(self, f32 *, 8);
            M2C_FIELD(sp10, f32 *, 0x10) = (f32) M2C_FIELD(temp_r28, s16 *, 0);
            M2C_FIELD(sp10, s16 *, 0x28) = (s16) arg2;
            M2C_FIELD(sp10, s8 *, 0x2A) = (s8) arg4;
            fn_80025264(sp10, lbl_803870C0);
        }
    }
    }
}
