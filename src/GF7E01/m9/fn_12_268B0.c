#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_12_data_E00[];
extern const f32 lbl_12_rodata_D54[];
extern const f32 lbl_12_rodata_D58[];

extern void fn_80162610(s32);
extern void fn_8015EFD0(s32);
extern void fn_800139B8(void *, void *, s32, void *);
extern void fn_800134B4(void *, void *, void *);
extern void fn_80016D70(s32, void *, f32);

void fn_12_268B0(u8 *self) {
    s16 buf1[4];
    s16 buf2[24];
    s32 i;

    if ((*(u16 *) (lbl_802A2B60 + 0x14A) & 0x100) == 0 &&
        *(s16 *) (self + 0x174) != 13) {
        fn_80162610(1);
        buf1[0] = 0;
        buf1[1] = 0;
        fn_8015EFD0(((s32) *(u32 *) (self + 0x188) >> 3) - 0x800);
        buf1[2] = (s16)(s32) lbl_12_rodata_D58[0];
        fn_800139B8(buf2, buf1, 0, lbl_12_data_E00);
        fn_800134B4(buf2, buf2, self + 0x144);
        fn_80016D70(0x164E, buf2, lbl_12_rodata_D54[0]);
        for (i = 0; i < 8; i++) {
            if ((s8) self[0x202 + i] != 0) {
                fn_800139B8(buf2, self + 0x1D0 + i * 6, 0, lbl_12_data_E00 + 0xC);
                fn_800134B4(buf2, buf2, self + 0x144);
                fn_80016D70(0x165F, buf2, lbl_12_rodata_D54[0]);
            }
        }
    }
}
