#include "types.h"

M2C_UNK fn_12_5648(void *, M2C_UNK);                /* extern */
__declspec(section ".data") extern const f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_238;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern const f32 lbl_12_rodata_2CC;
__declspec(section ".data") extern const f32 lbl_12_rodata_2D8;
__declspec(section ".data") extern f32 lbl_12_rodata_2DC;
__declspec(section ".data") extern const f32 lbl_12_rodata_2E4;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;

    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp1C;
void fn_12_45A8(void * __restrict arg0, u32 arg2, void * __restrict arg_sp0, s16 arg_sp10, s16 arg_sp18, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, M2C_UNK arg_sp50, M2C_UNK arg_sp74) {
    void *self = arg0;
    s32 temp_r3;
    s32 temp_r3_2;
    u32 *temp_r4;
    u8 temp_r4_2;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0xF0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    temp_r4 = M2C_FIELD(self, u32 **, 0x10);
    if (((u32) M2C_FIELD((u32) self, u32 *, 0x368) != (u32) temp_r4) || ((u32) M2C_FIELD(self, u32 *, 0x36C) != (u32) *temp_r4)) {
        if ((u16) M2C_FIELD(self, u16 *, 8) != 0) {
            fn_8003CE84((u32) &lbl_802B2900, (u32) self);
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
    if (((u8) M2C_FIELD(self, u8 *, 0xB1) >> 2U) & 1) {
        temp_r3 = M2C_FIELD(self, s32 *, 0x34);
        if (temp_r3 >= 0) {
            temp_r4_2 = M2C_FIELD(self, u8 *, 0x378);
            if ((s8) temp_r4_2 != (s8) M2C_FIELD(self, u8 *, 0x379)) {
                fn_800679D4((u32) temp_r3, (u32) (s8) temp_r4_2, arg2);
            }
        }
    } else {
        temp_r3_2 = M2C_FIELD(self, s32 *, 0x34);
        if (temp_r3_2 >= 0) {
            fn_80067A14((u32) temp_r3_2, (u32) temp_r4, arg2);
        }
    }
    fn_12_5648(self, 4);
    if ((s8) M2C_FIELD(self, u8 *, 0x378) == (s8) M2C_FIELD(self, u8 *, 0x379)) {
        *((s32 *) &arg_sp44) = lbl_12_rodata_240;
        arg_sp40 = lbl_12_rodata_234;
        arg_sp48 = lbl_12_rodata_234;
        arg_sp18 = (s16) M2C_FIELD(self, s32 *, 0x90);
        arg_sp18 = (s16) M2C_FIELD(self, s32 *, 0x94);
        arg_sp1C = (s16) M2C_FIELD(self, s32 *, 0x98);
        fn_8001295C((s32) &arg_sp74, (s32) &arg_sp18, 4);
        arg_sp2C = arg_sp40;
        arg_sp30 = arg_sp44;
        arg_sp34 = arg_sp48;
        fn_800131C4(&arg_sp2C, &arg_sp2C, &arg_sp74);
        arg_sp40 = arg_sp2C;
        arg_sp44 = arg_sp30;
        arg_sp48 = arg_sp34;
        fn_8015E8DC(&arg_sp40, &arg_sp40, ((s32)0));
        M2C_FIELD(self, f32 *, 0x80) = (f32) (M2C_FIELD(self, f32 *, 0x80) + arg_sp40);
        M2C_FIELD(self, f32 *, 0x84) = (f32) (M2C_FIELD(self, f32 *, 0x84) + arg_sp44);
        M2C_FIELD(self, f32 *, 0x88) = (f32) (M2C_FIELD(self, f32 *, 0x88) + arg_sp48);
        M2C_FIELD(self, s32 *, 0x90) = (s32) -((lbl_12_rodata_2DC * lbl_80385B08) - (f32) M2C_FIELD(self, s32 *, 0x90));
        M2C_FIELD(self, s32 *, 0x94) = (s32) -((lbl_12_rodata_2D8 * lbl_80385B08) - (f32) M2C_FIELD(self, s32 *, 0x94));
        arg_sp40 = lbl_12_rodata_238;
        arg_sp44 = lbl_12_rodata_240;
        arg_sp48 = lbl_12_rodata_234;
        arg_sp10 = (s16) M2C_FIELD(self, s32 *, 0x150);
        arg_sp10 = (s16) M2C_FIELD(self, s32 *, 0x154);
        arg_sp14 = M2C_FIELD(self, s32 *, 0x158);
        fn_8001295C((s32) &arg_sp50, (s32) &arg_sp10, 4);
        arg_sp20 = arg_sp40;
        arg_sp24 = arg_sp44;
        arg_sp28 = arg_sp48;
        fn_800131C4(&arg_sp20, &arg_sp20, &arg_sp50);
        arg_sp40 = arg_sp20;
        arg_sp44 = arg_sp24;
        arg_sp48 = arg_sp28;
        fn_8015E8DC(&arg_sp40, &arg_sp40, ((s32)0));
        M2C_FIELD(self, f32 *, 0x140) = (f32) (M2C_FIELD(self, f32 *, 0x140) + arg_sp40);
        M2C_FIELD(self, f32 *, 0x144) = (f32) (M2C_FIELD(self, f32 *, 0x144) + arg_sp44);
        M2C_FIELD(self, f32 *, 0x148) = (f32) (M2C_FIELD(self, f32 *, 0x148) + arg_sp48);
        M2C_FIELD(self, s32 *, 0x150) = (s32) ((lbl_12_rodata_2E4 * lbl_80385B08) + (f32) M2C_FIELD(self, s32 *, 0x150));
        M2C_FIELD(self, s32 *, 0x154) = (s32) ((lbl_12_rodata_2CC * lbl_80385B08) + (f32) M2C_FIELD(self, s32 *, 0x154));
    }
}
