#include "types.h"

M2C_UNK fn_11_3E51C(void *);                        /* extern */
M2C_UNK fn_11_3E554(void *);                        /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_9C8;
__declspec(section ".data") extern f32 lbl_11_rodata_9D0;
__declspec(section ".data") extern f32 lbl_11_rodata_9D4;
extern M2C_UNK lbl_802A2B50;

    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp100;
    extern M2C_UNK arg_sp98;
    extern M2C_UNK arg_sp94;
    extern M2C_UNK arg_sp90;
    extern M2C_UNK arg_sp114;
    extern M2C_UNK arg_sp110;
    extern M2C_UNK arg_spA8;
    extern M2C_UNK arg_spA4;
    extern M2C_UNK arg_spA0;
    extern M2C_UNK arg_sp174;
    extern M2C_UNK arg_sp178;
    extern M2C_UNK arg_sp104;
    extern M2C_UNK arg_sp170;
    extern M2C_UNK arg_sp108;
    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp188;
    extern M2C_UNK arg_sp184;
    extern M2C_UNK arg_sp180;
    extern M2C_UNK arg_sp118;
void fn_11_CE14(u8 * __restrict arg0, void const * __restrict arg_sp0, s16 arg_sp10, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, M2C_UNK arg_sp40, s32 arg_sp80, M2C_UNK arg_spB0, s32 arg_spF0, M2C_UNK arg_sp120, s32 arg_sp160, M2C_UNK arg_sp190) {
    u8 *self = arg0;
    f32 temp_f1;
    s32 *var_r30;
    s32 var_r28;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x1E0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x10) = (s32) saved_reg_r28;
    arg_sp80 = 0x65E;
    fn_80160E14(0x65EU, -1U, (u32) &arg_sp20);
    arg_sp30 = arg_sp20;
    arg_sp34 = arg_sp24;
    arg_sp38 = arg_sp28;
    arg_sp30 = arg_sp20 + M2C_FIELD(self, f32 *, 0x80);
    arg_sp34 = arg_sp24 + M2C_FIELD(self, f32 *, 0x84);
    arg_sp38 = arg_sp28 + M2C_FIELD(self, f32 *, 0x88);
    fn_80070C78(&arg_sp30, (s32) &lbl_11_rodata_9C8, ((s32)0));
    ((s32)0);
    if (((s32)0) != lbl_11_rodata_9D0) {
        fn_11_3E554(self);
        arg_sp90 = lbl_11_rodata_9D0;
        arg_sp94 = lbl_11_rodata_9D0;
        arg_sp98 = lbl_11_rodata_9D0;
        arg_sp100 = lbl_11_rodata_9D0;
        arg_sp108 = lbl_11_rodata_9D0;
        arg_sp170 = lbl_11_rodata_9D0;
        arg_sp104 = lbl_11_rodata_9D4 + M2C_FIELD(self, f32 *, 0x104);
        arg_sp178 = lbl_11_rodata_9D0;
        arg_sp174 = lbl_11_rodata_9D4 + M2C_FIELD(self, f32 *, 0x108);
        arg_spA0 = M2C_FIELD(self, s32 *, 0x90);
        arg_spA4 = M2C_FIELD(self, s32 *, 0x94);
        arg_spA8 = M2C_FIELD(self, s32 *, 0x98);
        arg_sp110 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp114 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp118 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp180 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp184 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp188 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp114 = (s32) (u16) M2C_FIELD(self, s32 *, 0x10C);
        arg_spF0 = 0x65F;
        arg_sp184 = (s32) (u16) M2C_FIELD(self, s32 *, 0x110);
        arg_sp160 = 0x660;
        arg_sp10 = (s16) M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp10 = (s16) M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp14 = (s16) M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        fn_80014E84((u32) &arg_sp40, (u32) &arg_sp10, (u32) M2C_FIELD(self, u8 *, 0xAC), (u32) (self + 0x80));
        var_r28 = 0;
        var_r30 = &arg_sp80;
        do {
            arg_sp10 = (s16) M2C_FIELD(var_r30, s32 *, 0x20);
            arg_sp10 = (s16) M2C_FIELD(var_r30, s32 *, 0x24);
            arg_sp14 = (s16) M2C_FIELD(var_r30, s32 *, 0x28);
            temp_f1 = M2C_BITWISE(f32, fn_80014E84((u32) (var_r30 + 0x30), (u32) &arg_sp10, (u32) M2C_FIELD(self, u8 *, 0xAC), (u32) (var_r30 + 0x10)));
            var_r28 += 1;
            var_r30 += 0x70;
        } while (var_r28 < 3);
        fn_800148BC(M2C_BITWISE(f32, fn_800148BC(M2C_BITWISE(f32, fn_800148BC(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015D214((s32) &arg_sp190);
        fn_80162108();
        fn_8015D214((s32) &arg_sp120);
        fn_80162108();
        fn_8008ABB4();
        fn_8015D214((s32) &arg_spB0);
        fn_80162108();
        fn_11_3E51C(self);
    }
}
