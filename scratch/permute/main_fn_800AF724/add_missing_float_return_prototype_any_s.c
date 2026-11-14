#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D2340;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern void *lbl_80386070;
extern u8 *lbl_8038607C;
extern void *lbl_80386080;
extern u8 *lbl_80386084;
extern void *lbl_80386088;
extern s32 lbl_8038608C;
extern u8 lbl_80386090;
extern s32 lbl_80386094;
extern s32 lbl_80386098;
extern s32 lbl_8038609C;
extern s32 lbl_803860A0;
extern const f32 lbl_80388F70;

u32 fn_800AF724(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 temp_f0;
    f32 temp_f31;
    f32 var_f3;
    s32 temp_r25_2;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r6;
    s32 var_r0;
    s32 var_r24_2;
    s32 var_r26;
    s32 var_r3;
    u16 temp_r23_2;
    u32 *var_r24_3;
    u32 *var_r25;
    u32 temp_r0;
    u32 temp_r23_3;
    u32 temp_r3_5;
    u32 temp_ret;
    u32 var_r4;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r3_2;
    u8 temp_r5;
    void *temp_r23;
    void *temp_r24;
    void *temp_r25;
    void *temp_r26;
    void *temp_r26_2;
    void *temp_r30;
    void *temp_r31_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_6;
    void *var_r24;
    void *temp_r3_7;
            temp_r24 = lbl_8038607C;
        temp_r31_2 = lbl_80386070;

    if ((s8) lbl_80386090 == 0) {
        lbl_8038608C = 0xA;
        lbl_80386090 = 1;
    }
    if ((s32) arg0 == -1) {
        return -1U;
    }
    temp_r25 = lbl_80386070;
    temp_r23 = M2C_FIELD(temp_r25, void **, 0x94);
    temp_r0 = M2C_FIELD(temp_r23, u32 *, 0x10);
    if (arg0 >= temp_r0) {
loop_5:
        goto loop_5;
    }
    if (((s32) arg1 != -1) && (arg1 >= temp_r0)) {
loop_8:
        goto loop_8;
    }
    temp_r31 = arg0 * 0x30;
    temp_r3 = M2C_FIELD(temp_r23, s32 *, 0x20);
    temp_r30 = (void *) (temp_r3 + temp_r31);
    if ((s32) arg1 == -1) {
        var_r24 = NULL;
    } else {
        var_r24 = (void *) (temp_r3 + (arg1 * 0x30));
    }
    temp_r26 = M2C_FIELD(temp_r25, void **, 0x1C4);
    if (((temp_r26 == NULL) && (fn_801EFB1C(M2C_FIELD(temp_r25, f32 *, 0x98)) >= (u32) M2C_FIELD(temp_r23, u32 *, 0x14))) || ((temp_r26 != NULL) && (fn_801EFB1C(M2C_FIELD(temp_r25, f32 *, 0x98)) >= (u32) M2C_FIELD(temp_r26, u32 *, 0x14)))) {
        M2C_FIELD(temp_r25, s32 *, 0x218) = -1;
    }
    fn_8015CD34();
    fn_8015D840();
    var_r4 = (u32) (u64) fn_8015D660((u32) M2C_FIELD(temp_r30, u16 *, 0x2C), (u32) (u64) fn_8015D2A4((u32) M2C_FIELD(temp_r30, u16 *, 0x28), (u32) (u64) fn_8015D484((u32) M2C_FIELD(temp_r30, u16 *, 0x2A))));
    if ((var_r24 != NULL) && ((temp_r0_2 = M2C_FIELD(var_r24, u8 *, 0), ((temp_r0_2 == 8) != 0)) || (temp_r0_2 == 0xF))) {
        var_r4 = M2C_FIELD(var_r24, u32 *, 4);
        lbl_8038607C = (void *) var_r4;
        temp_r6 = (s32) M2C_FIELD(M2C_FIELD(var_r4, void **, 0x14), u16 *, 2) >> 1;
        lbl_803860A0 = temp_r6;
        temp_r0_3 = M2C_FIELD(temp_r30, u8 *, 0);
        if ((temp_r0_3 == 0xB) || (temp_r0_3 == 0x14)) {
            temp_r3_2 = M2C_FIELD(temp_r30, u8 *, 2);
            if (temp_r3_2 != 0) {
                var_r0 = temp_r3_2 - 1;
            } else {
                var_r0 = (M2C_FIELD(lbl_80386070, s32 *, 0x8C) + 7) % lbl_803860A0;
            }
            lbl_8038609C = var_r0;
            fn_800AFDAC((u32) lbl_80386070, var_r4);
            var_r24_2 = M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8);
            temp_r25_2 = (s32) M2C_FIELD(M2C_FIELD(lbl_8038607C, void **, 0x14), u16 *, 2) >> 1;
            fn_8015CD34();
            var_r26 = 0;
loop_27:
            if (var_r26 < temp_r25_2) {
                fn_8015D214(var_r24_2);
                fn_8015D974();
                fn_8015D25C((void *) var_r24_2);
                var_r24_2 += 0x40;
                var_r26 += 1;
                goto loop_27;
            }
            fn_8015CD98();
            var_r4 = (u32) (u64) fn_8015D974();
        } else {
            temp_r5 = M2C_FIELD(temp_r30, u8 *, 2);
            if (temp_r5 != 0) {
                lbl_8038609C = ((temp_r5 + M2C_FIELD(lbl_80386070, s32 *, 0x8C)) - 1) % temp_r6;
                fn_800AFDAC((u32) lbl_80386070, var_r4);
                var_r4 = (u32) (u64) fn_8015D974();
            }
        }
    }
    temp_r0_4 = M2C_FIELD(temp_r30, u8 *, 0);
    switch (temp_r0_4) {
    case 9:
    case 14:
    case 18:
        temp_r3_3 = M2C_FIELD(temp_r30, void **, 4);
        lbl_80386080 = temp_r3_3;
        if ((u32) M2C_FIELD(temp_r3_3, u32 *, 0) != 0U) {
            fn_8015D840((s32) &lbl_802D2340, (s32) (u32) (u64) fn_800AFF00(M2C_FIELD(temp_r3_3, u32 *, 4), (u32) &lbl_802D2340));
            fn_8015D8DC((s32) &lbl_802D2340, (s32) (u32) (u64) fn_8015D2A4((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x18), (u32) (u64) fn_8015D484((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x1A), (u32) (u64) fn_8015D660((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x1C)))));
        }
        break;
    case 8:
    case 15:
        temp_r3_4 = M2C_FIELD(temp_r30, void **, 4);
        lbl_8038607C = temp_r3_4;
        temp_r3_5 = M2C_FIELD(temp_r3_4, u32 *, 0xC);
        if (temp_r3_5 != 0) {
            fn_8015D840((s32) &lbl_802D2340, (s32) (u32) (u64) fn_800AFF00(temp_r3_5, (u32) &lbl_802D2340));
            fn_8015D2A4((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x18), (u32) (u64) fn_8015D484((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x1A), (u32) (u64) fn_8015D660((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x1C))));
        }
        lbl_80386094 = 0;
        lbl_80386098 = 1;
        if ((u32) M2C_FIELD(lbl_80386070, u32 *, 0x1C0) == 0U) {
            var_f3 = M2C_FIELD(lbl_80386070, f32 *, 0x9C);
            temp_f0 = (f32) M2C_FIELD(M2C_FIELD(lbl_8038607C, void **, 0x14), u16 *, 4) - lbl_80388F70;
            if (var_f3 < temp_f0) {

            } else {
                var_f3 = temp_f0;
            }
            M2C_FIELD(lbl_8038607C, f32 *, 0x30) = var_f3;
        } else {
            temp_r23_2 = M2C_FIELD(M2C_FIELD(temp_r24, void **, 0x14), u16 *, 4);
            temp_f31 = M2C_FIELD(lbl_80386070, f32 *, 0x9C);
            if (temp_f31 >= (f32) temp_r23_2) {
                M2C_FIELD(temp_r24, f32 *, 0x30) = (f32) (temp_f31 - (f32) (temp_r23_2 * (fn_801EFB1C(temp_f31) / temp_r23_2)));
            } else {
                M2C_FIELD(temp_r24, f32 *, 0x30) = temp_f31;
            }
        }
        temp_r3_6 = M2C_FIELD(lbl_80386070, void **, 0x1C4);
        if (temp_r3_6 != NULL) {
            fn_80177F4C(lbl_8038607C + 0x14, M2C_FIELD(M2C_FIELD((M2C_FIELD(temp_r3_6, s32 *, 0x20) + temp_r31), void **, 4), void **, 8));
        }
        fn_80179A94(M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), u32 *, 0xC), (u32) (lbl_8038607C + 0x14), 0U);
        fn_800AFDAC((u32) lbl_80386070, (u32) lbl_8038607C);
        break;
    case 17:
        temp_r26_2 = M2C_FIELD(temp_r30, void **, 4);
        lbl_80386084 = temp_r26_2;
        var_r24_3 = M2C_FIELD(temp_r26_2, u32 **, 0x14);
        var_r25 = var_r24_3 + 0x1C;
loop_51:
        temp_r23_3 = *var_r25;
        if ((u32) (temp_r23_3 + 0x10000) != 0xFFFF) {
            temp_ret = fn_801EFB1C(M2C_FIELD(temp_r31_2, f32 *, 0x98));
            var_r4 = (u32) (u64) temp_ret;
            if (temp_r23_3 <= temp_ret) {
                var_r24_3 = var_r25;
                var_r25 += 0x1C;
                goto loop_51;
            }
        }
        temp_r3_7 = var_r24_3 + 4;
        lbl_80386088 = temp_r3_7;
        if (((u8) M2C_FIELD(var_r24_3, u8 *, 0x1A) != 0) || ((s8) M2C_FIELD(temp_r26_2, u8 *, 0x12) != 0)) {
            fn_8015D840((s32) temp_r3_7, (s32) var_r4);
            fn_8015D2A4((u32) M2C_FIELD(lbl_80386088, u16 *, 0x10), (u32) (u64) fn_8015D484((u32) M2C_FIELD(lbl_80386088, u16 *, 0x12), (u32) (u64) fn_8015D660((u32) M2C_FIELD(lbl_80386088, u16 *, 0x14))));
            fn_8015D25C(lbl_80386084 + 0x20);
        }
        break;
    }
    if ((s32) arg0 == (s32) arg2) {
        M2C_FIELD(arg3, f64 *, 0) = (f64) M2C_FIELD(&lbl_802FA0B0, f64 *, 0);
        M2C_FIELD(arg3, f64 *, 8) = (f64) M2C_FIELD(&lbl_802FA0B0, f64 *, 8);
        M2C_FIELD(arg3, f64 *, 0x10) = (f64) M2C_FIELD(&lbl_802FA0B0, f64 *, 0x10);
        M2C_FIELD(arg3, f64 *, 0x18) = (f64) M2C_FIELD(&lbl_802FA0B0, f64 *, 0x18);
        M2C_FIELD(arg3, f64 *, 0x20) = (f64) M2C_FIELD(&lbl_802FA0B0, f64 *, 0x20);
        M2C_FIELD(arg3, f64 *, 0x28) = (f64) M2C_FIELD(&lbl_802FA0B0, f64 *, 0x28);
        M2C_FIELD(arg3, f64 *, 0x30) = (f64) M2C_FIELD(&lbl_802FA0B0, f64 *, 0x30);
        M2C_FIELD(arg3, f64 *, 0x38) = (f64) M2C_FIELD(&lbl_802FA0B0, f64 *, 0x38);
        fn_8015CD98();
        return -1U;
    }
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0xC) != -1) {
        M2C_FIELD(lbl_80386070, s32 *, 0x1A0) = 0;
        var_r3 = M2C_FIELD(temp_r30, s32 *, 0xC);
        do {
            /* add `extern f32 fn_800AF724(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3 = fn_800AF724((u32) var_r3, arg0, arg2, arg3);
        } while (var_r3 >= 0);
    }
    fn_8015CD98();
    if ((s32) M2C_FIELD(temp_r30, s32 *, 8) != -1) {
        M2C_FIELD(lbl_80386070, s32 *, 0x1A0) = (s32) (M2C_FIELD(lbl_80386070, s32 *, 0x1A0) + 1);
    }
    return (u32) M2C_FIELD(temp_r30, s32 *, 8);
}
