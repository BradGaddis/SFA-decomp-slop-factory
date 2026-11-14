#include "types.h"



extern "C" M2C_UNK memcpy(M2C_UNK, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80066520(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802152B0;
__declspec(section ".data") extern s8 lbl_802D3010;
extern "C" const f32 lbl_80389864;
extern "C" const f32 lbl_80389868;
extern "C" const f32 lbl_8038986C;

extern "C" u32 fn_800ED048(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    M2C_UNK sp20;
    u16 sp1C;
    s32 sp18;
    s32 sp14;
    f32 sp10;
    s32 spC;
    f32 sp8;
    M2C_UNK *var_r9;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f28;
    s32 *var_r30;
    s32 temp_r5_3;
    s32 var_ctr;
    s32 var_r25;
    s32 var_r26;
    s32 var_r27;
    s8 *temp_r3;
    s8 *var_r28;
    s8 *var_r29;
    s8 temp_r7;
    u8 temp_r0;
    u8 *temp_r5;
    void *__restrict temp_r5_2;
    void *__restrict temp_r6;
    u32 b0;

    var_r28 = &lbl_802D3010;
    temp_f30 = lbl_80389868;
    *((s32 *) &temp_f31) = lbl_80389864;
    var_r27 = -0x60;
    do {
        var_r26 = -0x48;
        var_r29 = var_r28;
loop_2:
        var_r30 = &sp14;
        var_r25 = 0;
        sp14 = M2C_FIELD(&lbl_802152B0, s32 *, 0x160);
        var_f28 = lbl_80389864;
        sp18 = M2C_FIELD(&lbl_802152B0, s32 *, 0x164);
        sp1C = M2C_FIELD(&lbl_802152B0, u16 *, 0x168);
loop_3:
        temp_f1 = (f32) (var_r26 + (s8) M2C_FIELD(var_r30, u8 *, 0));
        sp8 = M2C_FIELD(&lbl_802152B0, f32 *, 0x16C);
        sp10 = M2C_FIELD(&lbl_802152B0, f32 *, 0x174);
        spC = M2C_FIELD(&lbl_802152B0, s32 *, 0x170);
        sp8 = temp_f1;
        sp10 = (f32) (var_r27 + (s8) M2C_FIELD(var_r30, u8 *, 1));
        temp_f1_2 = M2C_BITWISE(f32, fn_80066520((u32) &sp8, 0U, 0U, 0x7FFU, temp_f1));
        if (temp_f1_2 > var_f28) {
            var_f28 = temp_f1_2;
        }
        var_r25 += 1;
        var_r30 += 2;
        if ((var_r25 < 5) != 0) {
            goto loop_3;
        }
        if (var_f28 < temp_f31) {
            var_f0 = temp_f31;
        } else {
            var_f0 = lbl_8038986C;
            if (var_f0 < var_f28) {

            } else {
                var_f0 = var_f28;
            }
        }
        var_r26 += 3;
        *var_r29 = (s8) (temp_f30 * var_f0);
        var_r29 += 1;
        if (0x48 > var_r26) {
            goto loop_2;
        }
        var_r27 += 3;
        var_r28 += 0x30;
    } while (var_r27 < 0x3F);
    temp_r5 = (u8 *)&lbl_802152B0 + 0x174;
    M2C_STRUCT_COPY((s32) &sp1C + 4, (s32) temp_r5 + 4, 0x160);
    temp_r6 = &sp1C + 0x160;
    temp_r5_2 = temp_r5 + 0x160;
    var_r9 = &sp20;
    M2C_FIELD(temp_r6, s32 *, 4) = (s32) M2C_FIELD(temp_r5_2, s32 *, 4);
    if (M2C_FIELD(temp_r6, s32 *, 4)) M2C_FIELD(temp_r6, u8 *, 8) = (u8) M2C_FIELD(temp_r5_2, u8 *, 8);
    var_ctr = 0x11;
    do {
        *((u8 *)&lbl_802D3010 + (M2C_FIELD(var_r9, u8 *, 0) * 0x30) + M2C_FIELD(var_r9, u8 *, 1)) = (M2C_FIELD(var_r9, u8 *, 2) * 4) & 0xFC;
        *((u8 *)&lbl_802D3010 + (M2C_FIELD(var_r9, u8 *, 3) * 0x30) + M2C_FIELD(var_r9, u8 *, 4)) = (M2C_FIELD(var_r9, u8 *, 5) * 4) & 0xFC;
        *((u8 *)&lbl_802D3010 + (M2C_FIELD(var_r9, u8 *, 6) * 0x30) + M2C_FIELD(var_r9, u8 *, 7)) = (M2C_FIELD(var_r9, u8 *, 8) * 4) & 0xFC;
        *((u8 *)&lbl_802D3010 + (M2C_FIELD(var_r9, u8 *, 9) * 0x30) + M2C_FIELD(var_r9, u8 *, 0xA)) = (M2C_FIELD(var_r9, u8 *, 0xB) * 4) & 0xFC;
        *((u8 *)&lbl_802D3010 + (M2C_FIELD(var_r9, u8 *, 0xC) * 0x30) + M2C_FIELD(var_r9, u8 *, 0xD)) = (M2C_FIELD(var_r9, u8 *, 0xE) * 4) & 0xFC;
        *((u8 *)&lbl_802D3010 + (M2C_FIELD(var_r9, u8 *, 0xF) * 0x30) + M2C_FIELD(var_r9, u8 *, 0x10)) = (M2C_FIELD(var_r9, u8 *, 0x11) * 4) & 0xFC;
        temp_r5_3 = M2C_FIELD(var_r9, u8 *, 0x12) * 0x30;
        temp_r0 = M2C_FIELD(var_r9, u8 *, 0x13);
        temp_r7 = (M2C_FIELD(var_r9, u8 *, 0x14) * 4) & 0xFC;
        var_r9 += 0x15;
        temp_r3 = &(&lbl_802D3010)[temp_r5_3];
        temp_r3[temp_r0] = temp_r7;
        var_ctr -= 1;
    } while (var_ctr != 0);
    return (u32) temp_r3;
}
