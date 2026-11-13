#include "types.h"

extern M2C_UNK fn_80011CCC();                      /* extern */
extern void fn_11_2C114();
extern void fn_11_2C22C();
extern void fn_11_2C230();
extern void fn_11_2C354();
extern void fn_11_2C394();
__declspec(section ".data") extern const f32 lbl_11_rodata_1368;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_145C;
extern M2C_UNK lbl_802B2900;

void fn_11_2FB50(s16 arg0, s32 arg1, void * __restrict arg2, void const * __restrict arg3) {
    void *self = arg2;
    u32 temp_r3;
    u32 temp_ret;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg1, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x180;
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_11_rodata_145C;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x4000);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x8000);
        fn_8001F4C0((void *) temp_r3, 0x14);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_2C394);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_11_2C354);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_11_2C230);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_11_2C22C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_11_2C114);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x800);
        M2C_FIELD(temp_r3, s16 *, 0x174) = arg0;
        M2C_FIELD(temp_r3, s16 *, 0x17A) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(self, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(self, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(self, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x118) = (s16) M2C_FIELD(arg3, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x11A) = (s16) M2C_FIELD(arg3, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x11C) = (s16) M2C_FIELD(arg3, s16 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) lbl_11_rodata_1368;
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_11_rodata_1368;
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_11_rodata_1368;
        M2C_FIELD(temp_r3, s16 *, 0x11E) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x120) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x122) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x160) = (s16) M2C_FIELD(arg3, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x162) = (s16) M2C_FIELD(arg3, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x164) = (s16) M2C_FIELD(arg3, s16 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) lbl_11_rodata_1368;
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_11_rodata_1368;
        M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_11_rodata_1368;
        fn_800139B8(temp_r3 + 0x124, temp_r3 + 0x118, 4, temp_r3 + 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x104);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x108);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(temp_r3, s16 *, 0x118);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(temp_r3, s16 *, 0x11A);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(temp_r3, s16 *, 0x11C);
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0x124);
        M2C_FIELD(temp_r3, s16 *, 0x176) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x178) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x16C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x170) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x170) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x170) + (fn_80015AFC(3) << 8));
        M2C_FIELD(temp_r3, s16 *, 0x17C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x17E) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x166) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x167) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x168) = 0;
    }
}
