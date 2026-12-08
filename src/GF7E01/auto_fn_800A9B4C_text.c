#include "types.h"

typedef struct S_auto_fn_800A9B4C_text_0 {
    u8 pad_000[0x4];
    s32 f_004;
    u8 pad_008[0x24];
    s32 f_02C;
    u8 pad_030[0x10];
    u8 f_040;
    u8 pad_041[0xB];
    s32 f_04C;
    s32 f_050;
    f32 f_054;
    u8 pad_058[0x150];
    u8 f_1A8;
} S_auto_fn_800A9B4C_text_0;

extern void *fn_8003D1D4(u8 *arg0, u32 arg1, s32 arg2, s32 arg3);
extern M2C_UNK fn_800A9E18();
extern void fn_800AAEF0(s32);
extern void fn_800ACD5C(void);
extern void fn_8015D1C4(void);
extern f32 lbl_80385B00;
extern s32 lbl_80386040;
extern s32 lbl_80386044;
extern s32 lbl_80386068;
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_8038604C;
extern u8 lbl_8038604D;
extern void fn_800A9C90(void);

void fn_800A9B4C(S_auto_fn_800A9B4C_text_0 *arg0, f32 farg0) {
    void *temp_r3;

    arg0->f_054 += lbl_80385B00;
    if ((s8) lbl_8038604C != 0) {
        fn_8015D1C4();
        fn_800ACD5C();
        if ((s8) lbl_8038604D != 0) {
            fn_800AAEF0(lbl_80386040);
        }
    }
    if ((s32) arg0->f_04C != 0) {
        M2C_FIELD(lbl_80386068, s8 *, 0x40) = 1;
        fn_800A9E18(M2C_FIELD(&lbl_80386044, s32 *, 0), arg0->f_04C);
        if (((u32) M2C_FIELD(&lbl_80386044, u32 *, 4) != 0U) && ((s32) arg0->f_04C >= 0)) {
            temp_r3 = fn_8003D1D4(lbl_802B2900, M2C_FIELD(&lbl_80386044, u32 *, 4), -1, 0x400);
            if (temp_r3 != NULL) {
                M2C_FIELD(temp_r3, void (**)(), 0x2C) = fn_800A9C90;
                M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
            }
        }
        arg0->f_050 = arg0->f_04C;
        arg0->f_04C = 0;
        M2C_FIELD(lbl_802A2B60, s8 *, 0x1A8) = 1;
    }
}
