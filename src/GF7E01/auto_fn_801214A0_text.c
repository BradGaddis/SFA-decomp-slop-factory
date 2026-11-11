#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385DCC;
extern f32 lbl_8038A6D8;
extern f32 lbl_8038A6DC;
extern f32 lbl_8038A7D4;

void fn_8007017C();
void fn_8015D214();
f32 fn_80070990();
void fn_801621B0();
void fn_8015D840();
void fn_8015D25C();
void fn_8006F3A0();

void fn_801214A0(u8 *arg0) {
    s32 var_r29;
    s32 var_r31;
    s32 var_r31_2;
    f32 var_f30;
    f32 var_f31;
    u8 *var_r30;
    u8 *var_r3;

    var_r3 = M2C_FIELD(arg0, u8 **, 0xC0);
    var_r29 = 1;
    var_r31 = 3;
    fn_8007017C(lbl_80385DCC, 0xCU, var_r3 + 0x40, lbl_8038A6DC);
    var_r30 = var_r3 + 0xC0;
    for (; var_r29 <= 2; var_r29++) {
        fn_8007017C(lbl_80385DCC, 0xDU, var_r30 + 0x40, lbl_8038A6DC);
        fn_8007017C(lbl_80385DCC, 0xEU, var_r30 + 0x40, lbl_8038A6DC);
        var_r30 += 0xC0;
    }
    for (; var_r31 <= 5; var_r31++) {
        fn_8007017C(lbl_80385DCC, 0xFU, var_r30 + 0x40, lbl_8038A6DC);
        var_r30 += 0xC0;
    }
    var_f31 = lbl_8038A6D8;
    for (var_r31_2 = 0; var_r31_2 <= 3; var_r31_2++) {
        var_f30 = fn_80070990(M2C_FIELD(var_r30, void **, 0xA8), var_r30 + 0x40, lbl_8038A6DC);
        if (var_f30 > var_f31) {
            fn_8015D214(var_r30 + 0x40);
            fn_801621B0(M2C_FIELD(var_r30, void **, 0xA8), var_f30);
            fn_801621B0(0x1F59, var_f30);
        }
        var_r30 += 0xC0;
    }
    var_r3 = (u8 *) &lbl_802A2B60;
    if (M2C_FIELD(var_r3, u8 *, 0x13D) != 1) {
        var_f31 = fn_80070990(M2C_FIELD(var_r30, void **, 0xA8), var_r30 + 0x40, lbl_8038A6DC);
        if (var_f31 > lbl_8038A6D8) {
            fn_8015D214(var_r30 + 0x40);
            fn_801621B0(M2C_FIELD(var_r30, void **, 0xA8), var_f31);
        }
    }
    if (M2C_FIELD(var_r3, u8 *, 0x13D) == 1) {
        fn_8007017C(lbl_80385DCC, 0x1EU, var_r30 + 0x100, lbl_8038A6DC);
        fn_8015D214(var_r30 + 0x100);
        fn_8015D840(lbl_8038A7D4, lbl_8038A6D8, lbl_8038A6D8);
        fn_8015D25C(var_r30 + 0x1C0);
        fn_8006F3A0(lbl_80385DCC, 4, var_r30 + 0x1C0, lbl_8038A6DC);
    }
}
