#include "types.h"

typedef struct UnkStruct {
    u8 pad_00[0x4];
    u8 unk_04;
    u8 pad_05;
    u16 unk_06;
    u8 pad_08[0x6];
    s16 unk_0E;
    u8 pad_10[0x10];
    u32 unk_20;
    u8 pad_24[0x4];
    u32 unk_28;
    u32 unk_2C;
    u8 pad_30[0x50];
    u8 unk_80[0x14];
    s32 unk_94;
    u8 pad_98[0x10];
    s32 unk_A8;
    u8 unk_AC;
    u8 pad_AD[0x17];
    u32 unk_C4;
    u16 unk_C8;
    u8 pad_CA[0x2A];
    s16 unk_F4;
    u8 pad_F6[0xA];
    u32 unk_100;
    u8 pad_104[0x18];
    s32 unk_11C;
    s16 unk_120;
    s16 unk_122;
    s32 unk_124;
    f32 unk_128;
    f32 unk_12C;
    u8 pad_130[0x20];
    s32 unk_150;
    s32 unk_154;
    u32 unk_158;
    u8 unk_15C[0x24];
    u32 unk_180;
    u32 unk_184;
    s32 unk_188;
    u8 pad_18C[0x28];
    s16 unk_1B4;
} UnkStruct;

s16 fn_11_3D8E0(s32);
u32 fn_11_353D4(s32);
f32 fn_11_38D38(s32, s32);
s32 fn_11_352E4(s32);
void fn_11_3C238(void *, s32);
void fn_11_3C9B4(s32, void *);
void fn_11_41ED4(void *, s32);
void fn_11_1B6D0();
void fn_11_1CE48();
void fn_11_1CE6C();
void fn_11_1CEF8();
void fn_11_1D5A8();
void fn_80127D0C(void *, void *, void *);
void fn_801278A0(u32);
s32 fn_80015AB8(s32);
void fn_8003D75C(void *);
void *fn_8003D1D4(void *, void *, s32, u32);
void fn_800950A4(void *, u32, void *, void *);

extern f32 lbl_11_rodata_F74;
extern f32 lbl_11_rodata_F8C;
extern f32 lbl_11_rodata_F90;
extern f32 lbl_11_rodata_FA8;
extern u8 lbl_80230734_AC;
extern u8 lbl_802B2900[];
extern u8 lbl_80232E38_B10;

void fn_11_1CBB8(UnkStruct *arg0, s32 arg1) {
    f32 temp_f1;
    void *temp_r3;

    arg0->unk_11C = arg1;
    arg0->unk_F4 = fn_11_3D8E0(arg0->unk_11C);
    arg0->unk_180 = fn_11_353D4(arg0->unk_11C);
    arg0->unk_158 = 0;
    arg0->unk_184 = 0;
    arg0->unk_1B4 = 0;
    arg0->unk_188 = 0;
    arg0->unk_124 = 0;
    switch (arg0->unk_F4) {
    case 0x41:
        fn_11_41ED4(arg0, 0x3C);
        arg0->unk_A8 = 0x564;
        arg0->unk_158 = (u32) &lbl_80230734_AC;
        if (fn_11_352E4(arg0->unk_11C) > 8) {
            temp_r3 = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (temp_r3 != NULL) {
                *(s16 *) ((u8 *) temp_r3 + 0xE) = 0x3F8;
                arg0->unk_184 = (u32) temp_r3;
            }
        }
        fn_800950A4(arg0->unk_15C, arg0->unk_180, (void *) arg0->unk_158, &lbl_80232E38_B10);
        arg0->unk_120 = 0x2CD;
        arg0->unk_12C = lbl_11_rodata_FA8;
        break;
    }
    arg0->unk_C8 |= 0xC000;
    arg0->unk_C4 = (u32) fn_11_1D5A8;
    fn_11_3C238(arg0, arg0->unk_11C);
    temp_f1 = lbl_11_rodata_F8C * fn_11_38D38(arg0->unk_11C, 0xC);
    arg0->unk_150 = (s32) (temp_f1 / lbl_11_rodata_F90);
    temp_f1 = lbl_11_rodata_F8C * fn_11_38D38(arg0->unk_11C, 0xB);
    arg0->unk_154 = (s32) (temp_f1 / lbl_11_rodata_F90);
    arg0->unk_128 = lbl_11_rodata_F74;
    arg0->unk_122 = 0;
    arg0->unk_0E = 0x380;
    arg0->unk_20 = (u32) fn_11_1CEF8;
    arg0->unk_28 = (u32) fn_11_1CE48;
    arg0->unk_2C = (u32) fn_11_1CE6C;
    arg0->unk_06 |= 1;
    arg0->unk_06 &= ~2;
    arg0->unk_04 = 4;
    fn_80127D0C((void *) ((u8 *) arg0 + 0x100), arg0, (void *) fn_11_1B6D0);
    fn_801278A0(arg0->unk_100);
    arg0->unk_AC = 2;
    arg0->unk_94 = fn_80015AB8(3);
    fn_11_3C9B4(arg0->unk_11C, arg0->unk_80);
    fn_8003D75C(arg0);
}
