#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_12_rodata_39C;
__declspec(section ".data") extern f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern f32 lbl_12_rodata_3D8;
__declspec(section ".data") extern f32 lbl_12_rodata_3F0;
__declspec(section ".data") extern f32 lbl_12_rodata_408;
__declspec(section ".data") extern f32 lbl_12_rodata_418;
__declspec(section ".data") extern f32 lbl_12_rodata_41C;
__declspec(section ".data") extern f32 lbl_12_rodata_438;
__declspec(section ".data") extern f32 lbl_12_rodata_43C;
__declspec(section ".data") extern f32 lbl_12_rodata_440;
__declspec(section ".data") extern f32 lbl_12_rodata_444;
__declspec(section ".data") extern f32 lbl_12_rodata_458;
__declspec(section ".data") extern f32 lbl_12_rodata_448;
__declspec(section ".data") extern f32 lbl_12_rodata_44C;
__declspec(section ".data") extern f32 lbl_12_rodata_450;
__declspec(section ".data") extern f32 lbl_12_rodata_454;

extern f32 fn_80070990(void *a, void *b, s32 c, f32 d);
extern void fn_8015D214(void *a);
extern void fn_80019BE0();
extern void fn_80019A1C(s32 a);
extern void fn_80019C50(void *a);
extern void fn_80019808(void *a, void *b, void *c);
extern void fn_80019898(s32 a, s32 b);
extern void fn_8012427C(void *a, void *b);
extern void fn_801621B0(s32 a, f32 b);
extern void fn_8015CD34();
extern void fn_8015D840(f32 a, f32 b, f32 c);
extern void fn_8015D660(s32 a);
extern void fn_8015CD98();
extern void fn_80124254();
extern void fn_800198B8();
extern void fn_80019B90();

void fn_12_8520(u8 *arg0, s32 arg2) {
    f32 temp_f0;
    f32 var_f31;
    s32 temp_r3;
    s32 var_r25;
    s32 temp_r0;
    u8 *temp_r26;
    u8 *p;
    u8 *var_r26;
    u8 *var_r29;
    f32 temp_f1;

    p = arg0;
    temp_r26 = M2C_FIELD(arg0, u8 **, 0x150);
    var_f31 = fn_80070990(M2C_FIELD(arg0, void **, 0xA8), arg0 + 0x40, arg2, M2C_FIELD(arg0, f32 *, 0xF0));
    temp_f0 = M2C_FIELD(temp_r26, f32 *, 0x184);
    if (temp_f0 < var_f31) {
        var_f31 = temp_f0;
    }
    if (var_f31 <= lbl_12_rodata_3B8) {
        goto end;
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x1000)) {
        goto end;
    }
    fn_8015D214(arg0 + 0x40);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    if (lbl_12_rodata_3B8 != M2C_FIELD(arg0, f32 *, 0xE8)) {
        goto block_8;
    }
    if (lbl_12_rodata_3B8 != M2C_FIELD(temp_r26, f32 *, 0xE8)) {
        goto block_7;
    }
    fn_80019C50(temp_r26 + 0x190);
    fn_80019808(NULL, temp_r26 + 0x1B8, temp_r26 + 0x1A0);
    fn_80019898(0, 1);
    goto block_9;
block_7:
    fn_8012427C(temp_r26 + 0xE8, arg0 + 0x70);
    goto block_9;
block_8:
    fn_8012427C(arg0 + 0xE8, arg0 + 0x70);
block_9:
    fn_801621B0((s32) M2C_FIELD(arg0, void **, 0xA8), var_f31);
    temp_r0 = (s8) M2C_FIELD(p, u8 *, 0x161);
    if (temp_r0 == 2) {
        goto block_25;
    }
    if (temp_r0 >= 2) {
        goto block_14;
    }
    if (temp_r0 == 0) {
        goto block_16;
    }
    if (temp_r0 >= 0) {
        goto block_24;
    }
    goto block_16;
block_14:
    if (temp_r0 >= 4) {
        goto block_16;
    }
    goto block_33;
block_16:
    var_r29 = p;
    var_r25 = 0;
loop_17:
    fn_8015CD34();
    if (var_r25 & 1) {
        temp_f1 = lbl_12_rodata_3F0;
    } else {
        temp_f1 = lbl_12_rodata_3D8;
    }
    fn_8015D840(temp_f1, lbl_12_rodata_438, lbl_12_rodata_43C);
    temp_r3 = M2C_FIELD(var_r29, s32 *, 0x158);
    if (temp_r3 == 0) {
        goto block_22;
    }
    fn_8015D660(temp_r3);
block_22:
    fn_801621B0(0x16C0, var_f31);
    fn_8015CD98();
    var_r25 += 1;
    var_r29 += 4;
    if (var_r25 < 2) {
        goto loop_17;
    }
    goto block_36;
block_24:
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_408, lbl_12_rodata_440, lbl_12_rodata_444);
    fn_801621B0(0x586, var_f31);
    fn_8015CD98();
    goto block_36;
block_25:
    var_r26 = p;
    var_r25 = 0;
loop_26:
    fn_8015CD34();
    if (var_r25 & 1) {
        temp_f1 = lbl_12_rodata_418;
    } else {
        temp_f1 = lbl_12_rodata_41C;
    }
    fn_8015D840(temp_f1, lbl_12_rodata_448, lbl_12_rodata_44C);
    fn_801621B0(0x58B, var_f31);
    fn_8015D840(lbl_12_rodata_3B8, lbl_12_rodata_450, lbl_12_rodata_454);
    temp_r3 = M2C_FIELD(var_r26, s32 *, 0x158);
    if (temp_r3 == 0) {
        goto block_31;
    }
    fn_8015D660(temp_r3);
block_31:
    fn_801621B0(0x589, var_f31);
    fn_8015CD98();
    var_r25 += 1;
    var_r26 += 4;
    if (var_r25 < 2) {
        goto loop_26;
    }
    goto block_36;
block_33:
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_408, lbl_12_rodata_440, lbl_12_rodata_444);
    fn_801621B0(0x586, var_f31);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_3D8, lbl_12_rodata_438, lbl_12_rodata_43C);
    temp_r3 = M2C_FIELD(var_r26, s32 *, 0x158);
    if (temp_r3 == 0) {
        goto block_35;
    }
    fn_8015D660(temp_r3);
block_35:
    fn_801621B0(0x16C0, var_f31);
    fn_8015CD98();
    fn_8015CD34();
    fn_8015D840(lbl_12_rodata_3B8, lbl_12_rodata_39C, lbl_12_rodata_458);
    fn_801621B0(0x579, var_f31);
    fn_8015CD98();
block_36:
    fn_80124254();
    fn_800198B8();
    fn_800198B8();
    fn_80019B90();
end:
    return;
}
