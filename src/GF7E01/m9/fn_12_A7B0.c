#include "types.h"

extern const f32 lbl_12_rodata_3C4[];
extern f32 fn_80070990(u32, void*, f32);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D2A4(s32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_801621B0(s32, f32);
extern void fn_8015D660(s32);

__declspec(section ".data") extern f32 lbl_12_rodata_4D0;
__declspec(section ".data") extern f32 lbl_12_rodata_4D4;
__declspec(section ".data") extern f32 lbl_12_rodata_4D8;
__declspec(section ".data") extern f32 lbl_12_rodata_4DC;
__declspec(section ".data") extern f32 lbl_12_rodata_4E0;

void fn_12_A7B0(u8 *arg0) {
    f32 temp_f0;
    f32 var_f31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;

    var_f31 = fn_80070990(M2C_FIELD(arg0, u32 *, 0xA8), arg0 + 0x40, *lbl_12_rodata_3C4);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x184);
    if (temp_f0 < var_f31) {
        var_f31 = temp_f0;
    }
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_4D0, lbl_12_rodata_4D4, lbl_12_rodata_4D8);
    fn_8015D660(0xBEE);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x1F4);
    if (temp_r3 != 0) {
        fn_8015D2A4(temp_r3);
    }
    fn_801621B0(0x577, var_f31);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_4DC, lbl_12_rodata_4E0, lbl_12_rodata_4D8);
    fn_8015D660(0x8BEE);
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x1F4);
    if (temp_r3_2 != 0) {
        fn_8015D2A4(temp_r3_2);
    }
    fn_801621B0(0x577, var_f31);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_4DC, lbl_12_rodata_4D4, lbl_12_rodata_4D8);
    fn_8015D660(-0xBEE);
    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x1F4);
    if (temp_r3_3 != 0) {
        fn_8015D2A4(temp_r3_3);
    }
    fn_801621B0(0x575, var_f31);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_4D0, lbl_12_rodata_4E0, lbl_12_rodata_4D8);
    fn_8015D660(0x7411);
    temp_r3_4 = M2C_FIELD(arg0, s32 *, 0x1F4);
    if (temp_r3_4 != 0) {
        fn_8015D2A4(temp_r3_4);
    }
    fn_801621B0(0x575, var_f31);
    fn_8015CD98();
}
