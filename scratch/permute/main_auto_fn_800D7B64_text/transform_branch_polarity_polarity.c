#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern s32 lbl_803861D0;
extern void *lbl_803861D8;
extern u32 lbl_803861DC;
extern void *lbl_803861E0;
extern M2C_UNK *lbl_803861E4;

u32 fn_800D7B64(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    M2C_UNK *temp_r5_4;
    M2C_UNK *temp_r5_5;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r4_4;
    M2C_UNK *var_r4_6;
    M2C_UNK *var_r4_8;
    u32 var_r3;
    u32 var_r4;
    u32 var_r4_3;
    u32 var_r4_5;
    u32 var_r4_7;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r6_3;
    u8 temp_r6_4;
    void *temp_r4;
    void *temp_r5_3;
    void *var_r3_2;
    void *var_r3_3;

    var_r3 = arg0;
    if ((s32) M2C_FIELD(var_r3, s32 *, 0x28) > 0) {
        if (M2C_FIELD(var_r3, s32 *, 0x1C) & 0x20000) {
            return var_r3;
        }
        if ((s16) M2C_FIELD(var_r3, s16 *, 0x22) >= 0) {
            if (M2C_FIELD(M2C_FIELD(var_r3, void **, 0), u32 (**)(), 0x10)() != 0U) {
                M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C) = (f32) (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C) * M2C_FIELD(var_r3, f32 *, 0xC));
            }
            lbl_803861D0 = 0;
            M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) (var_r3 + 0x2C);
            M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
            lbl_803861D8 = M2C_FIELD(var_r3, void **, 4);
            lbl_803861DC = var_r3;
            lbl_803861E0 = M2C_FIELD(var_r3, void **, 0x10);
loop_19:
            temp_r5 = (int *)(*M2C_FIELD(var_r3, M2C_UNK **, 0x30));
            if (!(temp_r5 == NULL)) {
        return var_r3;
    }
        var_r3_2 = NULL;
        } else {
        loop_14:
        temp_r6 = M2C_FIELD(var_r3, u8 *, 0x34);
        if (temp_r6 >= (u8) M2C_FIELD(temp_r5, u8 *, 4)) {
        var_r4 = 0U;
        loop_17:
        if (var_r4 < (u8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0x76)) {
        var_r4 += 1;
        M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(var_r3, M2C_UNK **, 0x30);
        goto loop_17;
        }
        M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
        goto loop_19;
        }
        if (M2C_FIELD(temp_r5, u8 *, 5) & (1 << temp_r6)) {
        var_r4_2 = M2C_FIELD(temp_r5, M2C_UNK **, 0);
        var_r3_2 = temp_r5 + ((M2C_FIELD(var_r3, u8 *, 0x35) * temp_r6) + 8);
        if (var_r4_2 != NULL) {
        } else {
        var_r4_2 = NULL;
        }
        lbl_803861E4 = var_r4_2;
        } else {
        M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
        goto loop_14;
        }
        }
        loop_36:
        if (var_r3_2 != NULL) {
        fn_800D9D58((u32) var_r3_2);
        M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
        loop_34:
        temp_r5_2 = (int *)(*M2C_FIELD(var_r3, M2C_UNK **, 0x30));
        if (temp_r5_2 == NULL) {
        var_r3_2 = NULL;
        } else {
        loop_29:
        temp_r6_2 = M2C_FIELD(var_r3, u8 *, 0x34);
        if (temp_r6_2 >= (u8) M2C_FIELD(temp_r5_2, u8 *, 4)) {
        var_r4_3 = 0U;
        loop_32:
        if (var_r4_3 < (u8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0x76)) {
        var_r4_3 += 1;
        M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(var_r3, M2C_UNK **, 0x30);
        goto loop_32;
        }
        M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
        goto loop_34;
        }
        if (M2C_FIELD(temp_r5_2, u8 *, 5) & (1 << temp_r6_2)) {
        var_r4_4 = M2C_FIELD(temp_r5_2, M2C_UNK **, 0);
        var_r3_2 = temp_r5_2 + ((M2C_FIELD(var_r3, u8 *, 0x35) * temp_r6_2) + 8);
        if (var_r4_4 != NULL) {
        } else {
        var_r4_4 = NULL;
        }
        lbl_803861E4 = var_r4_4;
        } else {
        M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
        goto loop_29;
        }
        }
        goto loop_36;
        }
        return (u32) var_r3_2;
        }
        temp_r4 = M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), void **, 0x64);
        if ((s32) M2C_FIELD(temp_r4, s32 *, 0x2C) == 0) {
        fn_800D6DB4();
        temp_r5_3 = M2C_FIELD(var_r3, void **, 0x10);
        fn_800D6D7C((s32) var_r3, M2C_FIELD(temp_r5_3, s32 *, 0xE8), (s32) M2C_FIELD(temp_r5_3, u16 *, 0xEC));
        fn_800D6CA0(var_r3, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        fn_800D6C24();
        fn_800D6CA0(var_r3, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        fn_8018898C((s32) &lbl_802FA2B0, 0);
        lbl_803861D0 = 0;
        M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) (var_r3 + 0x2C);
        M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
        lbl_803861D8 = M2C_FIELD(var_r3, void **, 4);
        lbl_803861DC = var_r3;
        lbl_803861E0 = M2C_FIELD(var_r3, void **, 0x10);
        loop_52:
        temp_r5_4 = (int *)(*M2C_FIELD(var_r3, M2C_UNK **, 0x30));
        if (temp_r5_4 == NULL) {
        var_r3_3 = NULL;
        } else {
        loop_47:
        temp_r6_3 = M2C_FIELD(var_r3, u8 *, 0x34);
        if (temp_r6_3 >= (u8) M2C_FIELD(temp_r5_4, u8 *, 4)) {
        var_r4_5 = 0U;
        loop_50:
        if (var_r4_5 < (u8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0x76)) {
        var_r4_5 += 1;
        M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(var_r3, M2C_UNK **, 0x30);
        goto loop_50;
        }
        M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
        goto loop_52;
        }
        if (M2C_FIELD(temp_r5_4, u8 *, 5) & (1 << temp_r6_3)) {
        var_r4_6 = M2C_FIELD(temp_r5_4, M2C_UNK **, 0);
        var_r3_3 = temp_r5_4 + ((M2C_FIELD(var_r3, u8 *, 0x35) * temp_r6_3) + 8);
        if (var_r4_6 != NULL) {
        } else {
        var_r4_6 = NULL;
        }
        lbl_803861E4 = var_r4_6;
        } else {
        M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
        goto loop_47;
        }
        }
        loop_69:
        if (var_r3_3 != NULL) {
        fn_800DEEF0((u32) var_r3_3, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
        loop_67:
        temp_r5_5 = (int *)(*M2C_FIELD(var_r3, M2C_UNK **, 0x30));
        if (temp_r5_5 == NULL) {
        var_r3_3 = NULL;
        } else {
        loop_62:
        temp_r6_4 = M2C_FIELD(var_r3, u8 *, 0x34);
        if (temp_r6_4 >= (u8) M2C_FIELD(temp_r5_5, u8 *, 4)) {
        var_r4_7 = 0U;
        loop_65:
        if (var_r4_7 < (u8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0x76)) {
        var_r4_7 += 1;
        M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(var_r3, M2C_UNK **, 0x30);
        goto loop_65;
        }
        M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
        goto loop_67;
        }
        if (M2C_FIELD(temp_r5_5, u8 *, 5) & (1 << temp_r6_4)) {
        var_r4_8 = M2C_FIELD(temp_r5_5, M2C_UNK **, 0);
        var_r3_3 = temp_r5_5 + ((M2C_FIELD(var_r3, u8 *, 0x35) * temp_r6_4) + 8);
        if (var_r4_8 != NULL) {
        } else {
        var_r4_8 = NULL;
        }
        lbl_803861E4 = var_r4_8;
        } else {
        M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
        goto loop_62;
        }
        }
        goto loop_69;
        }
        return fn_800D6B68(M2C_FIELD(M2C_FIELD(var_r3, void **, 4), f32 *, 0x188) + (f32) (s8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0xEF));
        }
        var_r3 = fn_800D7904(var_r3, (u32) temp_r4, arg2, arg3);
        /* Duplicate return node #72. Try simplifying control flow for better match */
        return var_r3;
}
