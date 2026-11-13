#pragma ppc_unroll_factor_limit 1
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
extern volatile s32 lbl_803860A0;
extern const f32 lbl_80388F70;

u32 fn_800AF724(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 temp_f0;
    f32 temp_f31;
    f32 temp_f3;
    s32 temp_r24;
    s32 temp_r25_2;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_8;
    s32 temp_r6;
    u16 temp_r23_2;
    u32 *temp_r24_3;
    u32 temp_r0;
    u32 temp_r23_3;
    u32 temp_r3_5;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r3_2;
    u8 temp_r5;
    void *temp_r23;
    void *temp_r24_2;
    void *temp_r25;
    void *temp_r26;
    void *temp_r26_2;
    void *temp_r30;
    void *temp_r31_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r4;
    void *phi_r24;
    s32 phi_r0;
    s32 phi_r26;
    s32 phi_r24_2;
    f32 phi_f3;
    u32 *phi_r25;
    u32 *phi_r24_3;
    s32 phi_r4;
    u32 phi_r3;

    __typeof__(fn_800AFDAC((u32) lbl_80386070, (u32) temp_r4)) __m2c_bw1;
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
        phi_r24 = NULL;
    } else {
        phi_r24 = (void *) (temp_r3 + (arg1 * 0x30));
    }
    temp_r26 = M2C_FIELD(temp_r25, void **, 0x1C4);
    if (((temp_r26 == NULL) && (fn_801EFB1C(M2C_FIELD(temp_r25, f32 *, 0x98), ((s32)0)) >= (u32) M2C_FIELD(temp_r23, u32 *, 0x14))) || ((temp_r26 != NULL) && (fn_801EFB1C(M2C_FIELD(temp_r25, f32 *, 0x98), ((s32)0)) >= (u32) M2C_FIELD(temp_r26, u32 *, 0x14)))) {
        M2C_FIELD(temp_r25, s32 *, 0x218) = -1;
    }
    fn_8015CD34();
    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
    temp_ret = fn_8015D484((u32) M2C_FIELD(temp_r30, u16 *, 0x2A), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_ret_2 = fn_8015D2A4((u32) M2C_FIELD(temp_r30, u16 *, 0x28), (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    phi_r4 = (s32) (u32) (u64) fn_8015D660((u32) M2C_FIELD(temp_r30, u16 *, 0x2C), (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((phi_r24 != NULL) && ((temp_r0_2 = M2C_FIELD(phi_r24, u8 *, 0), ((temp_r0_2 == 8) != 0)) || (temp_r0_2 == 0xF))) {
        temp_r4 = M2C_FIELD(phi_r24, void **, 4);
        lbl_8038607C = temp_r4;
        temp_r6 = (s32) M2C_FIELD(M2C_FIELD(temp_r4, void **, 0x14), u16 *, 2) >> 1;
        lbl_803860A0 = temp_r6;
        temp_r0_3 = M2C_FIELD(temp_r30, u8 *, 0);
        phi_r4 = (s32) temp_r4;
        if ((temp_r0_3 == 0xB) || (temp_r0_3 == 0x14)) {
            temp_r3_2 = M2C_FIELD(temp_r30, u8 *, 2);
            if (temp_r3_2 != 0) {
                phi_r0 = temp_r3_2 - 1;
            } else {
                phi_r0 = (M2C_FIELD(lbl_80386070, s32 *, 0x8C) + 7) % lbl_803860A0;
            }
            lbl_8038609C = phi_r0;
            fn_800AFDAC((u32) lbl_80386070, (u32) temp_r4);
            temp_r24 = M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8);
            temp_r25_2 = (s32) M2C_FIELD(M2C_FIELD(lbl_8038607C, void **, 0x14), u16 *, 2) >> 1;
            fn_8015CD34();
            phi_r26 = 0;
            phi_r24_2 = temp_r24;
loop_27:
            if (phi_r26 < temp_r25_2) {
                fn_8015D214(phi_r24_2);
                fn_8015D974(((s32)0), ((s32)0));
                fn_8015D25C((void *) phi_r24_2);
                phi_r26 += 1;
                phi_r24_2 += 0x40;
                goto loop_27;
            }
            fn_8015CD98();
            phi_r4 = (s32) (u32) (u64) fn_8015D974(((s32)0), ((s32)0));
        } else {
            temp_r5 = M2C_FIELD(temp_r30, u8 *, 2);
            if (temp_r5 != 0) {
                lbl_8038609C = ((temp_r5 + M2C_FIELD(lbl_80386070, s32 *, 0x8C)) - 1) % temp_r6;
                __m2c_bw1 = (fn_800AFDAC((u32) lbl_80386070, (u32) temp_r4));
                phi_r4 = (s32) (u32) (u64) fn_8015D974((*( f32 *)(void *)&__m2c_bw1), ((s32)0));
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
            fn_8015D840((s32) &lbl_802D2340, (s32) (u32) (u64) fn_800AFF00(M2C_FIELD(temp_r3_3, u32 *, 4), (u32) &lbl_802D2340), ((s32)0));
            temp_ret_3 = fn_8015D660((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x1C), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_ret_4 = fn_8015D484((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x1A), (u32) (u64) temp_ret_3, ((s32)0), (*( f32 *)(void *)&(temp_ret_3)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D8DC((s32) &lbl_802D2340, (s32) (u32) (u64) fn_8015D2A4((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x18), (u32) (u64) temp_ret_4, ((s32)0), (*( f32 *)(void *)&(temp_ret_4)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0));
        }
        break;
    case 8:
    case 15:
        temp_r3_4 = M2C_FIELD(temp_r30, void **, 4);
        lbl_8038607C = temp_r3_4;
        temp_r3_5 = M2C_FIELD(temp_r3_4, u32 *, 0xC);
        if (temp_r3_5 != 0) {
            fn_8015D840((s32) &lbl_802D2340, (s32) (u32) (u64) fn_800AFF00(temp_r3_5, (u32) &lbl_802D2340), ((s32)0));
            temp_ret_5 = fn_8015D660((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x1C), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_ret_6 = fn_8015D484((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x1A), (u32) (u64) temp_ret_5, ((s32)0), (*( f32 *)(void *)&(temp_ret_5)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D2A4((u32) M2C_FIELD(&lbl_802D2340, u16 *, 0x18), (u32) (u64) temp_ret_6, ((s32)0), (*( f32 *)(void *)&(temp_ret_6)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        lbl_80386094 = 0;
        lbl_80386098 = 1;
        if ((u32) M2C_FIELD(lbl_80386070, u32 *, 0x1C0) == 0U) {
            temp_f3 = M2C_FIELD(lbl_80386070, f32 *, 0x9C);
            temp_f0 = (f32) M2C_FIELD(M2C_FIELD(lbl_8038607C, void **, 0x14), u16 *, 4) - lbl_80388F70;
            phi_f3 = temp_f3;
            if (temp_f3 < temp_f0) {

            } else {
                phi_f3 = temp_f0;
            }
            M2C_FIELD(lbl_8038607C, f32 *, 0x30) = phi_f3;
        } else {
            temp_r24_2 = lbl_8038607C;
            temp_r23_2 = M2C_FIELD(M2C_FIELD(temp_r24_2, void **, 0x14), u16 *, 4);
            temp_f31 = M2C_FIELD(lbl_80386070, f32 *, 0x9C);
            ((s32)0);
            if (temp_f31 == (f32) temp_r23_2) {
                M2C_FIELD(temp_r24_2, f32 *, 0x30) = (f32) (temp_f31 - (f32) (temp_r23_2 * (fn_801EFB1C(temp_f31, ((s32)0)) / temp_r23_2)));
            } else {
                M2C_FIELD(temp_r24_2, f32 *, 0x30) = temp_f31;
            }
        }
        temp_r3_6 = M2C_FIELD(lbl_80386070, void **, 0x1C4);
        if (temp_r3_6 != NULL) {
            fn_80177F4C(lbl_8038607C + 0x14, M2C_FIELD(M2C_FIELD((M2C_FIELD(temp_r3_6, s32 *, 0x20) + temp_r31), void **, 4), void **, 8));
        }
        fn_80179A94(M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), u32 *, 0xC), (u32) (lbl_8038607C + 0x14), 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_800AFDAC((u32) lbl_80386070, (u32) lbl_8038607C);
        break;
    case 17:
        temp_r26_2 = M2C_FIELD(temp_r30, void **, 4);
        temp_r31_2 = lbl_80386070;
        lbl_80386084 = temp_r26_2;
        temp_r24_3 = M2C_FIELD(temp_r26_2, u32 **, 0x14);
        phi_r25 = temp_r24_3 + 0x1C;
        phi_r24_3 = temp_r24_3;
loop_51:
        temp_r23_3 = *phi_r25;
        if ((u32) (temp_r23_3 + 0x10000) != 0xFFFF) {
            temp_ret_7 = fn_801EFB1C(M2C_FIELD(temp_r31_2, f32 *, 0x98), ((s32)0));
            temp_r4_2 = (u32) (u64) temp_ret_7;
            phi_r4 = (s32) temp_r4_2;
            phi_r4 = (s32) temp_r4_2;
            if (temp_r23_3 <= temp_ret_7) {
                phi_r25 += 0x1C;
                phi_r24_3 = phi_r25;
                goto loop_51;
            }
        }
        temp_r3_7 = phi_r24_3 + 4;
        lbl_80386088 = temp_r3_7;
        if (((u8) M2C_FIELD(phi_r24_3, u8 *, 0x1A) != 0) || ((s8) M2C_FIELD(temp_r26_2, u8 *, 0x12) != 0)) {
            fn_8015D840((s32) temp_r3_7, phi_r4, ((s32)0));
            temp_ret_8 = fn_8015D660((u32) M2C_FIELD(lbl_80386088, u16 *, 0x14), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_ret_9 = fn_8015D484((u32) M2C_FIELD(lbl_80386088, u16 *, 0x12), (u32) (u64) temp_ret_8, ((s32)0), (*( f32 *)(void *)&(temp_ret_8)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D2A4((u32) M2C_FIELD(lbl_80386088, u16 *, 0x10), (u32) (u64) temp_ret_9, ((s32)0), (*( f32 *)(void *)&(temp_ret_9)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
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
        phi_r3 = (u32) M2C_FIELD(temp_r30, s32 *, 0xC);
        do {
            temp_r3_8 = fn_800AF724(phi_r3, arg0, arg2, arg3);
            phi_r3 = (u32) temp_r3_8;
        } while (temp_r3_8 >= 0);
    }
    fn_8015CD98();
    if ((s32) M2C_FIELD(temp_r30, s32 *, 8) != -1) {
        M2C_FIELD(lbl_80386070, s32 *, 0x1A0) = (s32) (M2C_FIELD(lbl_80386070, s32 *, 0x1A0) + 1);
    }
    return (u32) M2C_FIELD(temp_r30, s32 *, 8);
}
