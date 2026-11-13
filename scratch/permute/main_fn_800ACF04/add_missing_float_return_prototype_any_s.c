#include "types.h"

extern M2C_UNK fn_80011CCC();                /* extern */
extern M2C_UNK memcpy();            /* extern */
extern M2C_UNK memset();                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020B938;
__declspec(section ".data") extern s32 lbl_80249530;
__declspec(section ".data") extern u32 lbl_8025A9C0;
__declspec(section ".data") extern f32 lbl_802BD060;
__declspec(section ".data") extern M2C_UNK lbl_802D2060;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern s32 lbl_80385194;
extern f32 lbl_80385670;
extern f32 lbl_80385B00;
extern s32 lbl_80385B10;
extern u8 *lbl_80386070;
extern s32 lbl_80386074;
extern u8 *lbl_803860A4;
extern u32 lbl_803860A8;
extern u32 lbl_803860AC;
extern u32 lbl_803860B0;
extern u32 lbl_803860B4;
extern u32 lbl_803860B8;
extern u32 lbl_803860BC;
extern void *lbl_803860C0;
extern void *lbl_803860C4;
extern u32 lbl_803860C8;
extern u8 *lbl_803860CC;
extern f32 lbl_803860D0;
extern f32 lbl_803860D4;
extern f32 lbl_803860D8;
extern u8 *lbl_803860DC;
extern void *lbl_803860E0;
extern void *lbl_803860E4;
extern u32 *lbl_803860E8;
extern u8 lbl_803860EC;
extern s32 lbl_803860F0;
extern s32 lbl_803860F4;
extern f32 lbl_803860FC;
extern s32 lbl_80386100;
extern s32 lbl_80386104;
extern M2C_UNK lbl_80386108;
extern M2C_UNK lbl_80386110;
extern const f32 lbl_80388F70;
extern const f32 lbl_80388F78;
extern const f32 lbl_80388F88;
extern const f32 lbl_80388F8C;
extern const f32 lbl_80388F90;
extern const f32 lbl_80388F94;
extern const f32 lbl_80388F98;
extern const f32 lbl_80388F9C;
extern const f32 lbl_80388FA4;
extern f32 lbl_80388FA8;
extern f32 lbl_80388FAC;
extern f32 lbl_80388FB4;
extern const f32 lbl_80388FB8;
extern const f32 lbl_80388FBC;
extern f32 lbl_80388FC0;
extern f32 lbl_80388FC4;
extern f32 lbl_80388FC8;
extern const s32 lbl_80389368;

u32 fn_800ACF04(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[512] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp58 (*(s32 *)(sp_frame + 0x38))
#define arg_sp5C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(u32 *)(sp_frame + 0x44))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp6C (*(u32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp7C (*(s32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(s32 *)(sp_frame + 0x60))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp88 (*(s32 *)(sp_frame + 0x68))
#define arg_sp8C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(s32 *)(sp_frame + 0x74))
#define arg_sp98 (*(s32 *)(sp_frame + 0x78))
#define arg_sp9C (*(s32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(s32 *)(sp_frame + 0x80))
#define arg_spA4 (*(u32 *)(sp_frame + 0x84))
#define arg_spA8 (*(s32 *)(sp_frame + 0x88))
#define arg_spAC (*(s32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(s32 *)(sp_frame + 0x90))
#define arg_spB4 (*(s32 *)(sp_frame + 0x94))
#define arg_spC0 (*(M2C_UNK *)(sp_frame + 0xA0))
#define arg_spD0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spF0 (*(M2C_UNK *)(sp_frame + 0xD0))
#define arg_sp100 (*(f32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(f32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(f32 *)(sp_frame + 0xE8))
#define arg_sp110 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp120 (*(M2C_UNK *)(sp_frame + 0x100))
#define arg_sp128 (*(f32 *)(sp_frame + 0x108))
#define arg_sp12C (*(f32 *)(sp_frame + 0x10C))
#define arg_sp130 (*(M2C_UNK *)(sp_frame + 0x110))
#define arg_sp160 (*(f32 *)(sp_frame + 0x140))
#define arg_sp164 (*(f32 *)(sp_frame + 0x144))
#define arg_sp168 (*(f32 *)(sp_frame + 0x148))
#define arg_sp170 (*(M2C_UNK *)(sp_frame + 0x150))
#define arg_sp1A0 (*(f32 *)(sp_frame + 0x180))
#define arg_sp1A4 (*(f32 *)(sp_frame + 0x184))
#define arg_sp1A8 (*(f32 *)(sp_frame + 0x188))
#define arg_sp1B0 (*(M2C_UNK *)(sp_frame + 0x190))

    M2C_UNK (*temp_r12)(s32);
    M2C_UNK (*temp_r12_2)(s32, s32, s32, M2C_UNK);
    M2C_UNK (*temp_r12_3)(s32);
    M2C_UNK (*temp_r12_4)(u32, s32, M2C_UNK);
    M2C_UNK (*temp_r12_5)(u32, s32, M2C_UNK);
    M2C_UNK (*temp_r12_6)(void *, void *, u16);
    f32 *temp_r4_7;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_f31_5;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f64 temp_f1;
    s32 temp_ctr;
    s32 temp_r0_10;
    s32 temp_r0_11;
    s32 temp_r21_4;
    s32 temp_r21_5;
    s32 temp_r22_2;
    s32 temp_r23_2;
    s32 temp_r23_4;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_4;
    s32 temp_r25_2;
    s32 temp_r3;
    s32 temp_r3_11;
    s32 temp_r3_13;
    s32 temp_r3_14;
    s32 temp_r3_15;
    s32 temp_r3_16;
    s32 temp_r3_17;
    s32 temp_r3_21;
    s32 temp_r3_23;
    s32 temp_r3_31;
    s32 temp_r3_32;
    s32 temp_r3_5;
    s32 temp_r4_12;
    s32 temp_r4_13;
    s32 temp_r4_15;
    s32 temp_r4_16;
    s32 temp_r4_8;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r5_6;
    s32 temp_r5_7;
    s32 temp_r5_8;
    s32 temp_r6;
    s32 temp_r7_2;
    u16 *temp_r5;
    u16 temp_r0_13;
    u16 temp_r0_14;
    u16 temp_r0_15;
    u16 temp_r0_16;
    u16 temp_r0_17;
    u16 temp_r0_18;
    u16 temp_r21_3;
    u16 temp_r3_20;
    u16 temp_r3_22;
    u16 temp_r3_27;
    u16 temp_r6_2;
    u16 temp_r6_3;
    u32 *temp_r24_6;
    u32 *temp_r26;
    u32 *temp_r26_2;
    u32 temp_r0;
    u32 temp_r0_12;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_8;
    u32 temp_r21_10;
    u32 temp_r21_6;
    u32 temp_r21_7;
    u32 temp_r21_8;
    u32 temp_r21_9;
    u32 temp_r22_4;
    u32 temp_r22_5;
    u32 temp_r23_3;
    u32 temp_r24_10;
    u32 temp_r24_3;
    u32 temp_r25_4;
    u32 temp_r30;
    u32 temp_r3_10;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_9;
    u32 temp_r4_10;
    u32 temp_r4_11;
    u32 temp_r4_14;
    u32 temp_r4_17;
    u32 temp_r4_3;
    u32 temp_r4_5;
    u32 temp_r4_9;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_ret;
    u32 temp_ret_10;
    u32 temp_ret_11;
    u32 temp_ret_12;
    u32 temp_ret_13;
    u32 temp_ret_14;
    u32 temp_ret_15;
    u32 temp_ret_16;
    u32 temp_ret_17;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u8 temp_r0_19;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_7;
    u8 temp_r0_9;
    u8 temp_r23_5;
    u8 temp_r23_6;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r4_4;
    u8 *temp_r21;
    u8 *temp_r21_2;
    u8 *temp_r22;
    u8 *temp_r22_3;
    u8 *temp_r23;
    u8 *temp_r24_5;
    u8 *temp_r24_7;
    u8 *temp_r24_8;
    u8 *temp_r24_9;
    u8 *temp_r25;
    u8 *temp_r25_3;
    u8 *temp_r29;
    u8 *temp_r3_12;
    u8 *temp_r3_18;
    u8 *temp_r3_19;
    u8 *temp_r3_24;
    u8 *temp_r3_25;
    u8 *temp_r3_26;
    u8 *temp_r3_28;
    u8 *temp_r3_29;
    u8 *temp_r3_30;
    u8 *temp_r3_8;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_6;
    u8 *temp_r5_9;
    u8 *temp_r6_4;
    u8 *temp_r6_5;
    u8 *temp_r7;
    u8 *temp_r7_3;
    u8 *phi_r26;
    s32 phi_r0;
    s32 phi_r25;
    s32 phi_r22;
    s32 *phi_r5;
    s32 phi_ctr;
    f32 phi_f3;
    s32 phi_r23;
    s32 phi_r21;
    u16 *phi_r4;
    u16 *phi_r5_2;
    u16 *phi_r4_2;
    u16 *phi_r5_3;
    u8 *phi_r8;
    f32 *phi_r9;
    f32 *phi_r6;
    f32 *phi_r4_3;
    f32 phi_f0;
    u32 phi_r3;
    s32 phi_r23_2;
    s32 phi_r21_2;
    u32 *phi_r23_3;
    u32 *phi_r26_2;
    s32 phi_r4_4;
    f32 phi_f0_2;
    s32 phi_r23_4;
    u32 *phi_r21_3;
    s32 phi_r23_5;
    u32 phi_r3_2;
    u32 phi_r3_3;
    u32 phi_r3_4;
    u32 phi_r3_5;
    u8 phi_r4_5;
    u32 *phi_r23_6;
    u32 *phi_r26_3;
    u32 *phi_r23_7;
    u32 *phi_r24;
    u32 *phi_r23_8;
    u32 *phi_r25_2;
    u32 *phi_r23_9;
    u32 *phi_r24_2;
    u32 phi_r3_6;

    __typeof__(fn_800C3D54(M2C_FIELD(lbl_80386070, u32 *, 0xA4))) __m2c_bw1;
    __typeof__(fn_800C3D54(M2C_FIELD(lbl_80386070, u32 *, 0xA4))) __m2c_bw2;
    __typeof__(M2C_FIELD(temp_r30, u32 *, 0)) __m2c_bw3;
    __typeof__(M2C_FIELD(temp_r30, u32 *, 4)) __m2c_bw4;
    __typeof__(M2C_FIELD(temp_r30, u32 *, 4)) __m2c_bw5;
    __typeof__(M2C_FIELD(temp_r30, u32 *, 4)) __m2c_bw6;
    __typeof__(M2C_FIELD(temp_r30, u32 *, 4)) __m2c_bw7;
    __typeof__(M2C_FIELD(temp_r30, u32 *, 4)) __m2c_bw8;
    __typeof__(fn_800182F0((u32) temp_r24_7, 0U)) __m2c_bw9;
    __typeof__(fn_800182F0((u32) temp_r24_9, 0U)) __m2c_bw10;
    if ((s8) lbl_803860EC == 0) {
        lbl_803860E8 = (u32 *)0xA;
        lbl_803860EC = 1;
    }
    if ((s32) arg0 == -1) {
        return -1U;
    }
    temp_r22 = lbl_80386070;
    temp_r21 = M2C_FIELD(temp_r22, void **, 0x94);
    temp_r0 = M2C_FIELD(temp_r21, u32 *, 0x10);
    if (arg0 >= temp_r0) {
loop_5:
        goto loop_5;
    }
    if (((s32) arg1 != -1) && (arg1 >= temp_r0)) {
loop_8:
        goto loop_8;
    }
    temp_r24 = arg0 * 0x30;
    temp_r3 = M2C_FIELD(temp_r21, s32 *, 0x20);
    temp_r29 = (unsigned char *) (temp_r3 + temp_r24);
    if ((s32) arg1 == -1) {
        phi_r26 = NULL;
    } else {
        phi_r26 = (unsigned char *) (temp_r3 + (arg1 * 0x30));
    }
    temp_r23 = M2C_FIELD(temp_r22, void **, 0x1C4);
    if (((temp_r23 == NULL) && (fn_801EFB1C(M2C_FIELD(temp_r22, f32 *, 0x98), farg1) >= (u32) M2C_FIELD(temp_r21, u32 *, 0x14))) || ((temp_r23 != NULL) && (fn_801EFB1C(M2C_FIELD(temp_r22, f32 *, 0x98), ((s32)0)) >= (u32) M2C_FIELD(temp_r23, u32 *, 0x14)))) {
        M2C_FIELD(temp_r22, s32 *, 0x218) = -1;
    }
    fn_8015CD34();
    if ((phi_r26 != NULL) && ((temp_r0_2 = M2C_FIELD(phi_r26, u8 *, 0), ((temp_r0_2 == 8) != 0)) || (temp_r0_2 == 0xF))) {
        temp_r4 = M2C_FIELD(phi_r26, void **, 4);
        lbl_803860A4 = temp_r4;
        temp_r6 = (s32) M2C_FIELD(M2C_FIELD(temp_r4, void **, 0x14), u16 *, 2) >> 1;
        lbl_80386104 = temp_r6;
        temp_r0_3 = M2C_FIELD(temp_r29, u8 *, 0);
        if ((temp_r0_3 == 0xB) || (temp_r0_3 == 0x14)) {
            temp_r3_2 = M2C_FIELD(temp_r29, u8 *, 2);
            if (temp_r3_2 != 0) {
                phi_r0 = temp_r3_2 - 1;
            } else {
                phi_r0 = (M2C_FIELD(lbl_80386070, s32 *, 0x8C) + 7) % lbl_80386104;
            }
            lbl_80386100 = phi_r0;
            fn_800AFDAC((u32) lbl_80386070, (u32) temp_r4);
            temp_r22_2 = M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8);
            temp_r23_2 = (s32) M2C_FIELD(M2C_FIELD(lbl_803860A4, void **, 0x14), u16 *, 2) >> 1;
            fn_8015CD34();
            phi_r25 = 0;
            phi_r22 = temp_r22_2;
loop_27:
            if (phi_r25 < temp_r23_2) {
                fn_8015D214(phi_r22);
                fn_8015D974(((s32)0), ((s32)0));
                fn_8015D25C((void *) phi_r22);
                phi_r25 += 1;
                phi_r22 += 0x40;
                goto loop_27;
            }
            fn_8015CD98();
            fn_8015D974(((s32)0), ((s32)0));
        } else {
            temp_r3_3 = M2C_FIELD(temp_r29, u8 *, 2);
            if (temp_r3_3 != 0) {
                lbl_80386100 = ((temp_r3_3 + M2C_FIELD(lbl_80386070, s32 *, 0x8C)) - 1) % temp_r6;
                temp_r4_2 = M2C_FIELD(lbl_80386070, void **, 0x94);
                fn_8017A544(M2C_FIELD(temp_r4_2, s32 *, 8), M2C_FIELD(temp_r4_2, s32 *, 0xC), temp_r4 + 0x14, temp_r6, ((s32)0), ((s32)0));
                fn_8015D974(((s32)0), ((s32)0));
            }
        }
    }
    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
    temp_ret = fn_8015D484((u32) M2C_FIELD(temp_r29, u16 *, 0x2A), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_ret_2 = fn_8015D2A4((u32) M2C_FIELD(temp_r29, u16 *, 0x28), (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r25 = lbl_80386070;
    phi_r4_4 = (s32) (u32) (u64) fn_8015D660((u32) M2C_FIELD(temp_r29, u16 *, 0x2C), (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((u8) M2C_FIELD(temp_r29, u8 *, 1) == (u8) M2C_FIELD(temp_r25, u8 *, 0xE8)) {
        temp_r0_4 = M2C_FIELD(temp_r29, u8 *, 0);
        switch (temp_r0_4) {                        /* switch 1 */
        case 19:                                    /* switch 1 */
            temp_r4_3 = M2C_FIELD(temp_r29, u32 *, 4);
            lbl_803860B8 = temp_r4_3;
            fn_801FA8E4((u32) (temp_r25 + 0x1D1), temp_r4_3, ((s32)0), ((s32)0));
            if ((fn_801FA700((u32) (lbl_80386070 + 0x1D1), (u32) (lbl_80386070 + 0x1E1), ((s32)0), ((s32)0)) == 0) || (fn_801FA700((u32) (lbl_80386070 + 0x1D1), (u32) (lbl_80386070 + 0x1F1), ((s32)0), ((s32)0)) == 0)) {
                M2C_FIELD(lbl_80386070, s8 *, 0x1D0) = 1;
                M2C_FIELD(lbl_80386070, u8 *, 0x3C) = 0U;
                M2C_FIELD(lbl_80386070, u8 *, 0x3D) = 0U;
                M2C_FIELD(lbl_80386070, u8 *, 0x3E) = 0U;
                M2C_FIELD(lbl_80386070, u8 *, 0x3F) = 0U;
            }
            break;
        case 9:                                     /* switch 1 */
        case 14:                                    /* switch 1 */
        case 18:                                    /* switch 1 */
            temp_r3_4 = M2C_FIELD(temp_r29, u32 *, 4);
            lbl_803860A8 = temp_r3_4;
            if ((u32) M2C_FIELD(temp_r3_4, u32 *, 0) != 0U) {
                fn_8015D840((s32) ((u8 *)&lbl_802D2060 + 0x390), (s32) (u32) (u64) fn_800AFF00(M2C_FIELD(temp_r3_4, u32 *, 4), (u32) ((u8 *)&lbl_802D2060 + 0x390)), ((s32)0));
                temp_ret_3 = fn_8015D660((u32) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u16 *, 0x1C), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_ret_4 = fn_8015D484((u32) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u16 *, 0x1A), (u32) (u64) temp_ret_3, ((s32)0), (*( f32 *)(void *)&(temp_ret_3)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D8DC((s32) ((u8 *)&lbl_802D2060 + 0x390), (s32) (u32) (u64) fn_8015D2A4((u32) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u16 *, 0x18), (u32) (u64) temp_ret_4, ((s32)0), (*( f32 *)(void *)&(temp_ret_4)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0));
                if (((s8) M2C_FIELD(lbl_80386070, u8 *, 0x3C) != 0) && (((temp_r4_4 = M2C_FIELD(lbl_80386070, u8 *, 0xE6), ((temp_r4_4 == 0) != 0)) && ((u8) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u8 *, 0x20) >= 0xFFU)) || ((temp_r4_4 & 8) && ((u8) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u8 *, 0x20) < 0xFFU)))) {
                    fn_8015CD34();
                    fn_8015D8DC(((s32)0), ((s32)0), ((s32)0));
                    temp_r3_5 = M2C_FIELD(lbl_803860A8, M2C_UNK *, 0);
                    phi_r5 = &lbl_80249530;
                    phi_ctr = 0x20;
loop_44:
                    if (temp_r3_5 == (s32) *phi_r5) {
                        fn_8015D8DC(temp_r3_5, (s32) lbl_803860A8, (s32) phi_r5);
                    } else {
                        temp_ctr = phi_ctr - 1;
                        phi_r5 += 4;
                        phi_ctr = temp_ctr;
                        if (temp_ctr != 0) {
                            goto loop_44;
                        }
                    }
                    if (M2C_FIELD(lbl_80386070, s32 *, 0x220) & 0x200) {
                        if ((u8) M2C_FIELD(temp_r29, u8 *, 0) == 0x12) {
                            fn_801625C0((s32) lbl_80386070, ((s32)0), ((s32)0));
                        } else {
                            fn_801625C0((s32) lbl_80386070, ((s32)0), ((s32)0));
                        }
                    } else if ((u8) M2C_FIELD(temp_r29, u8 *, 0) == 0x12) {
                        fn_801625C0((s32) lbl_80386070, ((s32)0), ((s32)0));
                        fn_80162610(1);
                    } else {
                        temp_r21_2 = (u8 *)&lbl_802D2060 + 0x390;
                        if ((u8) M2C_FIELD(temp_r21_2, u8 *, 0x22) != 0) {
                            fn_8015CD34();
                            fn_8015CDF8();
                            temp_f31 = -M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38);
                            fn_8015CD98();
                            fn_80162610(1);
                            if (((f32) M2C_FIELD(temp_r21_2, u8 *, 0x22) / lbl_80388F8C) < lbl_80388F88) {

                            }
                            fn_8016255C(0, ((s32)0), ((s32)0));
                            fn_801625C0((s32) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u8 *, 0x21), ((s32)0), ((s32)0));
                        } else {
                            fn_80162610(0);
                        }
                    }
                    temp_r12 = M2C_FIELD(lbl_80386070, M2C_UNK (**)(s32), 0x214);
                    if ((temp_r12 != NULL) && ((u8) M2C_FIELD(lbl_80386070, u8 *, 0xEA) == 0)) {
                        temp_r12(M2C_FIELD(lbl_803860A8, M2C_UNK *, 0));
                    }
                    temp_r4_5 = (u32) (u64) fn_801621B0(M2C_FIELD(lbl_803860A8, M2C_UNK *, 0), (s32) lbl_803860A8);
                    if (((u8) M2C_FIELD(temp_r29, u8 *, 0) == 0x12) && (M2C_FIELD(lbl_80386070, s32 *, 0x220) & 0x200)) {
                        fn_801625C0((s32) lbl_80386070, (s32) temp_r4_5, ((s32)0));
                    } else if ((u8) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u8 *, 0x22) != 0) {
                        fn_8008ABB4();
                    }
                    fn_8015CD98();
                }
            }
            break;
        case 8:                                     /* switch 1 */
        case 15:                                    /* switch 1 */
            temp_r3_6 = M2C_FIELD(temp_r29, u32 *, 4);
            lbl_803860A4 = (void *) temp_r3_6;
            temp_r3_7 = M2C_FIELD(temp_r3_6, u32 *, 0xC);
            if (temp_r3_7 != 0) {
                fn_8015D840((s32) ((u8 *)&lbl_802D2060 + 0x390), (s32) (u32) (u64) fn_800AFF00(temp_r3_7, (u32) ((u8 *)&lbl_802D2060 + 0x390)), ((s32)0));
                temp_ret_5 = fn_8015D660((u32) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u16 *, 0x1C), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_ret_6 = fn_8015D484((u32) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u16 *, 0x1A), (u32) (u64) temp_ret_5, ((s32)0), (*( f32 *)(void *)&(temp_ret_5)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D2A4((u32) M2C_FIELD(((u8 *)&lbl_802D2060 + 0x390), u16 *, 0x18), (u32) (u64) temp_ret_6, ((s32)0), (*( f32 *)(void *)&(temp_ret_6)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
            lbl_803860F0 = 0;
            lbl_803860F4 = 1;
            if ((u32) M2C_FIELD(lbl_80386070, u32 *, 0x1C0) == 0U) {
                temp_f3 = M2C_FIELD(lbl_80386070, f32 *, 0x9C);
                temp_f0 = (f32) M2C_FIELD(M2C_FIELD(lbl_803860A4, void **, 0x14), u16 *, 4) - lbl_80388F70;
                phi_f3 = temp_f3;
                if (temp_f3 < temp_f0) {

                } else {
                    phi_f3 = temp_f0;
                }
                M2C_FIELD(lbl_803860A4, f32 *, 0x30) = phi_f3;
            } else {
                temp_r22_3 = lbl_803860A4;
                temp_r21_3 = M2C_FIELD(M2C_FIELD(temp_r22_3, void **, 0x14), u16 *, 4);
                temp_f31_2 = M2C_FIELD(lbl_80386070, f32 *, 0x9C);
                ((s32)0);
                if (temp_f31_2 == (f32) temp_r21_3) {
                    M2C_FIELD(temp_r22_3, f32 *, 0x30) = (f32) (temp_f31_2 - (f32) (temp_r21_3 * (fn_801EFB1C(temp_f31_2, ((s32)0)) / temp_r21_3)));
                } else {
                    M2C_FIELD(temp_r22_3, f32 *, 0x30) = temp_f31_2;
                }
            }
            fn_8015F49C(0, 0x18);
            temp_r3_8 = M2C_FIELD(lbl_80386070, void **, 0x1C4);
            if (temp_r3_8 != NULL) {
                fn_80177F4C(lbl_803860A4 + 0x14, M2C_FIELD(M2C_FIELD((M2C_FIELD(temp_r3_8, s32 *, 0x20) + temp_r24), void **, 4), void **, 8));
            }
            fn_80179A94(M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), u32 *, 0xC), (u32) (lbl_803860A4 + 0x14), 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800AFDAC((u32) lbl_80386070, (u32) lbl_803860A4);
            if ((M2C_FIELD(lbl_80386070, u8 *, 0xE6) & 0x10) && ((u8) M2C_FIELD(temp_r29, u8 *, 0) == 0xF) && ((u32) M2C_FIELD(lbl_803860A4, u32 *, 0) == 0x1F67U)) {
                temp_r12_2 = M2C_FIELD(lbl_80386070, M2C_UNK (**)(s32, s32, s32, M2C_UNK), 0x20C);
                if (temp_r12_2 != NULL) {
                    temp_r12_2((s32) M2C_FIELD(M2C_FIELD(lbl_803860A4, void **, 0x14), u16 *, 2) >> 1, M2C_FIELD(lbl_803860A4, s32 *, 0x10), M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8), 0);
                }
            }
            if (((s8) M2C_FIELD(lbl_80386070, u8 *, 0x3D) != 0) && ((u8) M2C_FIELD(lbl_80386070, u8 *, 0xE6) == 0)) {
                temp_r12_3 = M2C_FIELD(lbl_80386070, M2C_UNK (**)(s32), 0x214);
                if ((temp_r12_3 != NULL) && ((u8) M2C_FIELD(lbl_80386070, u8 *, 0xEA) == 0)) {
                    temp_r12_3((s32) M2C_FIELD(lbl_803860A4, u32 *, 0));
                }
                temp_r12_4 = M2C_FIELD(lbl_80386070, M2C_UNK (**)(u32, s32, M2C_UNK), 0x208);
                if (temp_r12_4 != NULL) {
                    temp_r12_4(M2C_FIELD(lbl_803860A4, u32 *, 0), M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8), 1);
                }
                temp_r21_4 = M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8);
                temp_r24_2 = (s32) M2C_FIELD(M2C_FIELD(lbl_803860A4, void **, 0x14), u16 *, 2) >> 1;
                fn_8015CD34();
                phi_r23 = 0;
                phi_r21 = temp_r21_4;
loop_93:
                if (phi_r23 < temp_r24_2) {
                    fn_8015D214(phi_r21);
                    fn_8015D974(((s32)0), ((s32)0));
                    fn_8015D25C((void *) phi_r21);
                    phi_r23 += 1;
                    phi_r21 += 0x40;
                    goto loop_93;
                }
                fn_8015CD98();
                fn_80177900(1U);
                temp_r3_9 = fn_80169320((s32) M2C_FIELD(lbl_803860A4, u32 *, 0));
                if ((temp_r3_9 != 0) && ((u32) M2C_FIELD(temp_r3_9, u32 *, 0x44) != 0U)) {
                    fn_80166854();
                    if ((u32) M2C_FIELD(lbl_80386070, u32 *, 0xF0) != 0U) {
                        arg_spA8 = M2C_FIELD(lbl_80386070, s32 *, 0x100);
                        arg_spAC = M2C_FIELD(lbl_80386070, s32 *, 0x104);
                        arg_spB0 = M2C_FIELD(lbl_80386070, s32 *, 0x108);
                        arg_spB4 = M2C_FIELD(lbl_80386070, s32 *, 0x10C);
                        fn_80162468((s32) M2C_FIELD(lbl_803860A4, u32 *, 0), M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8), &arg_spA8);
                    } else {
                        fn_80162418((s32) M2C_FIELD(lbl_803860A4, u32 *, 0), M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8), ((s32)0));
                    }
                }
                fn_80177900(1U);
                temp_r12_5 = M2C_FIELD(lbl_80386070, M2C_UNK (**)(u32, s32, M2C_UNK), 0x208);
                if (temp_r12_5 != NULL) {
                    temp_r12_5(M2C_FIELD(lbl_803860A4, u32 *, 0), M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8), 0);
                }
            }
            break;
        case 11:                                    /* switch 1 */
        case 20:                                    /* switch 1 */
            temp_r3_10 = M2C_FIELD(temp_r29, u32 *, 4);
            lbl_803860B0 = temp_r3_10;
            lbl_803860E8 = M2C_FIELD(temp_r3_10, u32 **, 8);
            if (((s8) M2C_FIELD(temp_r25, u8 *, 0x3C) != 0) && ((u8) M2C_FIELD(temp_r25, u8 *, 0xE6) == 0)) {
                temp_r4_6 = M2C_FIELD(temp_r25, void **, 0x1C4);
                if (temp_r4_6 != NULL) {
                    temp_r5 = M2C_FIELD(M2C_FIELD((M2C_FIELD(temp_r4_6, s32 *, 0x20) + temp_r24), void **, 4), u16 **, 4);
                    phi_r4 = temp_r5 + 0x12;
                    phi_r5_2 = temp_r5;
loop_107:
                    temp_r6_2 = *phi_r4;
                    if (temp_r6_2 != -1U) {
                        if (temp_r6_2 <= (u16) (s32) M2C_FIELD(temp_r25, f32 *, 0x98)) {
                            phi_r4 += 0x12;
                            phi_r5_2 = phi_r4;
                            goto loop_107;
                        }
                    }
                    lbl_803860CC = (unsigned char *) (phi_r5_2 + 2);
                } else {
                    temp_r5_2 = M2C_FIELD(temp_r3_10, u32 *, 4);
                    phi_r4_2 = (unsigned short *) (temp_r5_2 + 0x12);
                    phi_r5_3 = (u16 *) temp_r5_2;
loop_112:
                    temp_r6_3 = *phi_r4_2;
                    if (temp_r6_3 != -1U) {
                        if (temp_r6_3 <= (u16) (s32) M2C_FIELD(temp_r25, f32 *, 0x98)) {
                            phi_r4_2 += 0x12;
                            phi_r5_3 = phi_r4_2;
                            goto loop_112;
                        }
                    }
                    lbl_803860CC = (unsigned char *) (phi_r5_3 + 2);
                }
                temp_r4_7 = (float *) ((u8 *)&lbl_802D2060 + 0x304);
                lbl_803860C8 = 0U;
                phi_r8 = lbl_803860CC;
                phi_r9 = temp_r4_7;
                phi_r4_3 = temp_r4_7;
loop_116:
                if ((u32) lbl_803860C8 < (u32) M2C_FIELD(temp_r3_10, u32 *, 0xC)) {
                    lbl_803860C8 += 1;
                    *phi_r9 = (f32) (s8) *phi_r8 * lbl_80388F90;
                    phi_r8 += 1;
                    phi_r9 += 4;
                    goto loop_116;
                }
                if ((u8) M2C_FIELD(lbl_80386070, u8 *, 0xE4) != 0) {
                    if (M2C_FIELD(lbl_80386070, s32 *, 0x1B0) & 4) {
                        lbl_803860C8 = 0U;
                        phi_r6 = temp_r4_7;
loop_121:
                        if ((u32) lbl_803860C8 < (u32) M2C_FIELD(lbl_803860B0, u32 *, 0xC)) {
                            *phi_r6 = lbl_80388F78;
                            lbl_803860C8 += 1;
                            phi_r6 += 4;
                            goto loop_121;
                        }
                    }
                    if (M2C_FIELD(lbl_80386070, s32 *, 0x1B0) & 1) {
                        lbl_803860C8 = 0U;
loop_125:
                        if ((u32) lbl_803860C8 < (u32) M2C_FIELD(lbl_803860B0, u32 *, 0xC)) {
                            *phi_r4_3 = lbl_80388F78;
                            lbl_803860C8 += 1;
                            phi_r4_3 += 4;
                            goto loop_125;
                        }
                        __m2c_bw1 = (fn_800C3D54(M2C_FIELD(lbl_80386070, u32 *, 0xA4)));
                        temp_f1 = (*( f64 *)(void *)&__m2c_bw1);
                        temp_f4 = (f32) temp_f1;
                        lbl_803860D0 = (f32) temp_f1;
                        temp_f1_2 = temp_f4 - lbl_803860D8;
                        temp_f5 = (f32) fabs(temp_f1_2);
                        lbl_803860D4 = temp_f5;
                        if (temp_f5 > lbl_80388F94) {
                            if (temp_f1_2 > lbl_80388F78) {
                                phi_f0 = lbl_80388F94 + lbl_803860D8;
                            } else {
                                phi_f0 = lbl_803860D8 - lbl_80388F94;
                            }
                            *((u8 *)&lbl_802D2060 + 0x304 + (M2C_FIELD(lbl_80386070, s32 *, 0x1B4) * 4)) = phi_f0;
                        } else if (temp_f5 < lbl_80388F98) {
                            *((u8 *)&lbl_802D2060 + 0x304 + (M2C_FIELD(lbl_80386070, s32 *, 0x1B4) * 4)) = lbl_803860D8;
                        } else {
                            *((u8 *)&lbl_802D2060 + 0x304 + (M2C_FIELD(lbl_80386070, s32 *, 0x1B4) * 4)) = temp_f4;
                        }
                        lbl_803860D8 = *((u8 *)&lbl_802D2060 + 0x304 + (M2C_FIELD(lbl_80386070, s32 *, 0x1B4) * 4));
                    }
                    if (M2C_FIELD(lbl_80386070, s32 *, 0x1B0) & 2) {
                        __m2c_bw2 = (fn_800C3D54(M2C_FIELD(lbl_80386070, u32 *, 0xA4)));
                        temp_f1_3 = lbl_80388F9C * (*( f32 *)(void *)&__m2c_bw2);
                        lbl_803860D0 = temp_f1_3;
                        temp_r4_8 = (s32) temp_f1_3;
                        temp_r4_9 = (u32) temp_r4_8 >> 0x1FU;
                        temp_r0_5 = (temp_r4_8 << 0x1C) - temp_r4_9;
                        temp_r0_6 = ((temp_r0_5 << 4) | (temp_r0_5 >> 0x1CU)) + temp_r4_9;
                        temp_r5_3 = temp_r0_6 >> 0x1FU;
                        temp_r4_10 = (temp_r0_6 << 0x1E) - temp_r5_3;
                        fn_80160D18(2, (((temp_r4_10 << 2) | (temp_r4_10 >> 0x1EU)) + temp_r5_3) ^ 0x80000000, (s32) temp_r5_3);
                    }
                }
                fn_80160E14(M2C_FIELD(lbl_803860B0, u32 *, 0), -1U, (u32) ((u8 *)&lbl_802D2060 + 0x380));
                fn_8015CD34();
                fn_8015CDF8();
                fn_8015E974((u8 *)&lbl_802D2060 + 0x370, (u8 *)&lbl_802D2060 + 0x380);
                fn_8015CD98();
                fn_80160D0C((s32) ((u8 *)&lbl_802D2060 + 0x370));
                if (((s8) M2C_FIELD(lbl_80386070, u8 *, 0xEB) != 0) && ((temp_r0_7 = M2C_FIELD(phi_r26, u8 *, 0), ((temp_r0_7 == 8) != 0)) || (temp_r0_7 == 0xF))) {
                    fn_8015CD34();
                    lbl_803860FC = M2C_FIELD(lbl_80386070, f32 *, 0x9C);
                    M2C_FIELD(lbl_80386070, f32 *, 0x9C) = (f32) lbl_80388F78;
                    temp_r23_3 = (M2C_FIELD(M2C_FIELD((u32) lbl_80386070, void **, 0x94), s32 *, 0x20) - (u32) phi_r26) / 48;
                    fn_8015CD34();
                    fn_8015D1C4();
                    phi_r3 = 0U;
                    do {
                        temp_r3_11 = fn_800AF724(phi_r3, -1U, temp_r23_3, (u32) &arg_sp1B0);
                        phi_r3 = (u32) temp_r3_11;
                    } while (temp_r3_11 >= 0);
                    fn_8015CD98();
                    lbl_803860A4 = M2C_FIELD(phi_r26, void **, 4);
                    if ((u8) M2C_FIELD(temp_r29, u8 *, 2) != 0) {

                    }
                    M2C_FIELD(lbl_803860A4, f32 *, 0x30) = (f32) lbl_80388F78;
                    if ((void *) M2C_FIELD(lbl_80386070, void **, 0x1C4) != NULL) {
                        fn_80177F4C(lbl_803860A4 + 0x14, M2C_FIELD(M2C_FIELD(phi_r26, void **, 4), void **, 8));
                    }
                    fn_80179A94(M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), u32 *, 0xC), (u32) (lbl_803860A4 + 0x14), 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D214((s32) (lbl_80386070 + 0x110));
                    fn_8015CDF8();
                    fn_8015D974(((s32)0), ((s32)0));
                    fn_800AFDAC((u32) lbl_80386070, (u32) lbl_803860A4);
                    temp_r21_5 = M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), s32 *, 8);
                    temp_r25_2 = (s32) M2C_FIELD(M2C_FIELD(lbl_803860A4, void **, 0x14), u16 *, 2) >> 1;
                    fn_8015CD34();
                    phi_r23_2 = 0;
                    phi_r21_2 = temp_r21_5;
loop_149:
                    if (phi_r23_2 < temp_r25_2) {
                        fn_8015D214(phi_r21_2);
                        fn_8015D974(((s32)0), ((s32)0));
                        fn_8015D25C((void *) phi_r21_2);
                        phi_r23_2 += 1;
                        phi_r21_2 += 0x40;
                        goto loop_149;
                    }
                    fn_8015CD98();
                    fn_8015D974(((s32)0), ((s32)0));
                    fn_80160E14(M2C_FIELD(lbl_803860B0, u32 *, 0), -1U, (u32) &arg_sp120);
                    arg_sp12C = lbl_80388F70;
                    fn_8015E7C8(&arg_sp120, &arg_sp120);
                    fn_8015CD98();
                    fn_80160D0C(((s32)0));
                    fn_80177900(2U);
                }
                fn_80160F48((s32) M2C_FIELD(lbl_803860B0, u32 *, 0), -1, lbl_80386070 + 0x40, lbl_80386070 + 0x44);
                memset(M2C_FIELD(lbl_803860B0, u32 *, 0x54), 0, M2C_FIELD(lbl_80386070, s32 *, 0x40) * 0xC);
                memset(M2C_FIELD(lbl_803860B0, u32 *, 0x58), 0, M2C_FIELD(lbl_80386070, s32 *, 0x44) * 0xC);
                fn_801622C8(M2C_FIELD(lbl_803860B0, u32 *, 0), M2C_FIELD(lbl_803860B0, u32 *, 0xC), lbl_803860B0 + 0x10, (u32) ((u8 *)&lbl_802D2060 + 0x304), M2C_FIELD(lbl_803860B0, u32 *, 0x54), M2C_FIELD(lbl_803860B0, u32 *, 0x58), M2C_FIELD(lbl_80386070, f32 *, 0x1BC));
                if ((s8) M2C_FIELD(lbl_80386070, u8 *, 0xEB) != 0) {
                    M2C_FIELD(lbl_80386070, f32 *, 0x9C) = (f32) lbl_803860FC;
                    fn_80177900(2U);
                }
            }
            break;
        case 10:                                    /* switch 1 */
            lbl_803860AC = M2C_FIELD(temp_r29, u32 *, 4);
            if (((s8) M2C_FIELD(temp_r25, u8 *, 0x3E) != 0) && ((u8) M2C_FIELD(temp_r25, u8 *, 0xE6) == 0)) {
                fn_80177900(2U);
                fn_80160D0C((s32) ((u8 *)&lbl_802D2060 + 0x370));
                temp_r7 = M2C_FIELD(phi_r26, void **, 4);
                fn_801621F0(M2C_FIELD(lbl_803860AC, M2C_UNK *, 0), M2C_FIELD(temp_r7, u8 ***, 0x54), M2C_FIELD(temp_r7, s32 *, 0x58), (s32) lbl_803860AC);
                fn_80177900(2U);
            }
            break;
        case 17:                                    /* switch 1 */
            if (M2C_FIELD(temp_r25, u8 *, 0xE6) & 4) {
                temp_r24_3 = M2C_FIELD(temp_r29, u32 *, 4);
                lbl_803860B4 = temp_r24_3;
                temp_r26 = M2C_FIELD(temp_r24_3, u32 **, 0x14);
                phi_r23_3 = temp_r26 + 0x1C;
                phi_r26_2 = temp_r26;
loop_160:
                temp_r21_6 = *phi_r23_3;
                if ((u32) (temp_r21_6 + 0x10000) != 0xFFFF) {
                    temp_ret_7 = fn_801EFB1C(M2C_FIELD(temp_r25, f32 *, 0x98), ((s32)0));
                    temp_r4_11 = (u32) (u64) temp_ret_7;
                    phi_r4_4 = (s32) temp_r4_11;
                    phi_r4_4 = (s32) temp_r4_11;
                    if (temp_r21_6 <= temp_ret_7) {
                        phi_r23_3 += 0x1C;
                        phi_r26_2 = phi_r23_3;
                        goto loop_160;
                    }
                }
                temp_r3_12 = (unsigned char *) (phi_r26_2 + 4);
                lbl_803860E0 = temp_r3_12;
                if (((u8) M2C_FIELD(phi_r26_2, u8 *, 0x1A) != 0) || ((s8) M2C_FIELD(temp_r24_3, u8 *, 0x12) != 0)) {
                    fn_8015D840((s32) temp_r3_12, phi_r4_4, ((s32)0));
                    temp_ret_8 = fn_8015D660((u32) M2C_FIELD(lbl_803860E0, u16 *, 0x14), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    temp_ret_9 = fn_8015D484((u32) M2C_FIELD(lbl_803860E0, u16 *, 0x12), (u32) (u64) temp_ret_8, ((s32)0), (*( f32 *)(void *)&(temp_ret_8)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D2A4((u32) M2C_FIELD(lbl_803860E0, u16 *, 0x10), (u32) (u64) temp_ret_9, ((s32)0), (*( f32 *)(void *)&(temp_ret_9)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D25C(lbl_803860B4 + 0x20);
                    if (fn_801FA700(lbl_803860B4, (u32) &lbl_8020B938, ((s32)0), ((s32)0)) == 0) {
                        phi_f0_2 = lbl_80388F78;
                        if (M2C_FIELD(lbl_803860E0, f32 *, 0) != lbl_80388F78) {

                        } else {
                            phi_f0_2 = lbl_80388F98;
                        }
                        lbl_80385670 = phi_f0_2;
                    }
                    if (((s8) M2C_FIELD(lbl_80386070, u8 *, 0x3F) != 0) && (temp_r22_4 = lbl_803860B4, (((s8) M2C_FIELD(temp_r22_4, u8 *, 0x12) == 0) != 0))) {
                        temp_r24_4 = lbl_80389368;
                        phi_r23_4 = 0;
                        phi_r21_3 = &lbl_8025A9C0;
                        phi_r23_5 = 0;
loop_174:
                        if (phi_r23_4 >= temp_r24_4) {
                            phi_r23_5 = -1;
                        } else if (fn_801FA700(temp_r22_4, *phi_r21_3, ((s32)0), ((s32)0)) == 0) {

                        } else {
                            temp_r23_4 = phi_r23_4 + 1;
                            phi_r23_4 = temp_r23_4;
                            phi_r21_3 += 4;
                            phi_r23_5 = temp_r23_4;
                            goto loop_174;
                        }
                        if (phi_r23_5 >= 0) {
                            fn_800CC59C((u32) &arg_spA0, 0U, 0U, (u32) phi_r23_5, lbl_803860B4 + 0x20, 0U, (f32) M2C_FIELD(M2C_FIELD(lbl_80386070, void **, 0x94), u32 *, 0x14) - M2C_FIELD(lbl_80386070, f32 *, 0x98), (f32) M2C_FIELD(lbl_803860B4, u8 *, 0x13) / lbl_80388FA4);
                            M2C_FIELD(lbl_803860B4, s32 *, 0x18) = arg_spA0;
                            M2C_FIELD(lbl_803860B4, u32 *, 0x1C) = arg_spA4;
                            temp_r5_4 = M2C_FIELD(lbl_803860B4, s32 *, 0x18);
                            arg_sp98 = temp_r5_4;
                            arg_sp9C = M2C_FIELD(lbl_803860B4, u32 *, 0x1C);
                            fn_800D22B4(&arg_sp98, (s32) lbl_803860E0, temp_r5_4);
                            ((s32)0);
                            if (M2C_FIELD(lbl_803860E0, f32 *, 0xC) == lbl_80388F78) {
                                arg_sp90 = M2C_FIELD(lbl_803860B4, s32 *, 0x18);
                                arg_sp94 = M2C_FIELD(lbl_803860B4, u32 *, 0x1C);
                                fn_800D27A8(&arg_sp90);
                            }
                            M2C_FIELD(lbl_803860B4, u8 *, 0x12) = 1U;
                            if ((M2C_FIELD(lbl_80386070, f32 *, 0x98) == lbl_80388F78) && ((fn_801FA700(lbl_803860B4, (u32) ((u8 *)&lbl_8020B938 + 0x10), ((s32)0), ((s32)0)) == 0) || (fn_801FA700(lbl_803860B4, (u32) ((u8 *)&lbl_8020B938 + 0x1C), ((s32)0), ((s32)0)) == 0))) {
                                temp_f31_3 = M2C_FIELD(lbl_80386070, f32 *, 0x98);
                                fn_8015CD34();
                                fn_8015D1C4();
                                phi_r3_2 = 0U;
                                do {
                                    temp_r3_13 = fn_800AF724(phi_r3_2, -1U, arg0, (u32) &arg_sp170);
                                    phi_r3_2 = (u32) temp_r3_13;
                                } while (temp_r3_13 >= 0);
                                fn_8015CD98();
                                arg_sp110 = arg_sp1A0;
                                arg_sp114 = arg_sp1A4;
                                arg_sp118 = arg_sp1A8;
                                M2C_FIELD(lbl_80386070, f32 *, 0x98) = (f32) (M2C_FIELD(lbl_80386070, f32 *, 0x98) + lbl_80388FA8);
                                fn_8015CD34();
                                fn_8015D1C4();
                                phi_r3_3 = 0U;
                                do {
                                    temp_r3_14 = fn_800AF724(phi_r3_3, -1U, arg0, (u32) &arg_sp170);
                                    phi_r3_3 = (u32) temp_r3_14;
                                } while (temp_r3_14 >= 0);
                                fn_8015CD98();
                                arg_sp100 = arg_sp1A0;
                                arg_sp104 = arg_sp1A4;
                                arg_sp108 = arg_sp1A8;
                                M2C_FIELD(lbl_80386070, f32 *, 0x98) = temp_f31_3;
                                fn_8015E8A8(&arg_spF0, &arg_sp100, &arg_sp110);
                                fn_8015E8DC(&arg_spF0, &arg_spF0, ((s32)0));
                                arg_sp88 = M2C_FIELD(lbl_803860B4, s32 *, 0x18);
                                arg_sp8C = M2C_FIELD(lbl_803860B4, u32 *, 0x1C);
                                fn_800D1578(&arg_sp88, -1);
                                arg_sp80 = M2C_FIELD(lbl_803860B4, s32 *, 0x18);
                                arg_sp84 = M2C_FIELD(lbl_803860B4, u32 *, 0x1C);
                                fn_800D19E0(&arg_sp80, (s32) &arg_spF0);
                            }
                            if ((fn_801FA700(lbl_803860B4, (u32) ((u8 *)&lbl_8020B938 + 0x28), ((s32)0), ((s32)0)) == 0) || (fn_801FA700(lbl_803860B4, (u32) ((u8 *)&lbl_8020B938 + 0x38), ((s32)0), ((s32)0)) == 0) || (fn_801FA700(lbl_803860B4, (u32) ((u8 *)&lbl_8020B938 + 0x4C), ((s32)0), ((s32)0)) == 0) || (fn_801FA700(lbl_803860B4, (u32) ((u8 *)&lbl_8020B938 + 0x60), ((s32)0), ((s32)0)) == 0)) {
                                temp_f31_4 = M2C_FIELD(lbl_80386070, f32 *, 0x98);
                                fn_8015CD34();
                                fn_8015D1C4();
                                phi_r3_4 = 0U;
                                do {
                                    temp_r3_15 = fn_800AF724(phi_r3_4, -1U, arg1, (u32) &arg_sp130);
                                    phi_r3_4 = (u32) temp_r3_15;
                                } while (temp_r3_15 >= 0);
                                fn_8015CD98();
                                arg_spE0 = arg_sp160;
                                arg_spE4 = arg_sp164;
                                arg_spE8 = arg_sp168;
                                M2C_FIELD(lbl_80386070, f32 *, 0x98) = (f32) (M2C_FIELD(lbl_80386070, f32 *, 0x98) + lbl_80388FAC);
                                fn_8015CD34();
                                fn_8015D1C4();
                                phi_r3_5 = 0U;
                                do {
                                    temp_r3_16 = fn_800AF724(phi_r3_5, -1U, arg1, (u32) &arg_sp130);
                                    phi_r3_5 = (u32) temp_r3_16;
                                } while (temp_r3_16 >= 0);
                                fn_8015CD98();
                                arg_spD0 = arg_sp160;
                                arg_spD4 = arg_sp164;
                                arg_spD8 = arg_sp168;
                                M2C_FIELD(lbl_80386070, f32 *, 0x98) = temp_f31_4;
                                fn_8015E8A8(&arg_spC0, &arg_spD0, &arg_spE0);
                                temp_r7_2 = M2C_FIELD(lbl_803860B4, s32 *, 0x18);
                                arg_sp78 = temp_r7_2;
                                arg_sp7C = M2C_FIELD(lbl_803860B4, u32 *, 0x1C);
                                fn_800D2698(&arg_sp78, (s32) &arg_spC0, 1, 0, temp_r7_2, (s32) lbl_803860B4, ((s32)0), ((s32)0));
                            }
                        }
                    } else {
                        temp_r3_17 = M2C_FIELD(lbl_803860B4, s32 *, 0x18);
                        phi_r4_5 = 0U;
                        if (((u32) temp_r3_17 != 0U) && ((u32) M2C_FIELD(temp_r3_17, M2C_UNK *, 0) == (u32) M2C_FIELD(lbl_803860B4, u8 ***, 0x1C))) {
                            phi_r4_5 = 1U;
                        }
                        if (phi_r4_5 != 0) {
                            temp_f31_5 = M2C_FIELD(lbl_80386070, f32 *, 0x98);
                            M2C_FIELD(lbl_80386070, f32 *, 0x98) = (f32) (temp_f31_5 - lbl_80385B00);
                            ((s32)0);
                            if (M2C_FIELD(lbl_803860E0, f32 *, 0xC) == lbl_80388F78) {
                                arg_sp70 = M2C_FIELD(lbl_803860B4, s32 *, 0x18);
                                arg_sp74 = M2C_FIELD(lbl_803860B4, u32 *, 0x1C);
                                fn_800D27A8(&arg_sp70);
                            }
                            temp_r25_3 = lbl_803860E0;
                            if ((u8) M2C_FIELD(temp_r25_3, u8 *, 0x16) != 0) {
                                temp_r5_5 = M2C_FIELD(lbl_803860B4, s32 *, 0x18);
                                temp_r0_8 = M2C_FIELD(lbl_803860B4, u32 *, 0x1C);
                                arg_sp68 = temp_r5_5;
                                arg_sp6C = temp_r0_8;
                                arg_sp40 = temp_r5_5;
                                arg_sp44 = temp_r0_8;
                                fn_800D2C18((u32) &arg_sp40, lbl_803860B4 + 0x20);
                                arg_sp48 = arg_sp68;
                                arg_sp4C = arg_sp6C;
                                fn_800D22B4(&arg_sp48, (s32) arg_sp6C, arg_sp68);
                            } else {
                                temp_r24_5 = lbl_80386070;
                                if (!(M2C_FIELD(temp_r24_5, f32 *, 0x98) < lbl_80388F78)) {
                                    temp_r22_5 = lbl_803860B4;
                                    temp_r26_2 = M2C_FIELD(temp_r22_5, u32 **, 0x14);
                                    phi_r23_6 = temp_r26_2 + 0x1C;
                                    phi_r26_3 = temp_r26_2;
loop_208:
                                    temp_r21_7 = *phi_r23_6;
                                    if ((u32) (temp_r21_7 + 0x10000) != 0xFFFF) {
                                        if (temp_r21_7 <= fn_801EFB1C(M2C_FIELD(temp_r24_5, f32 *, 0x98), ((s32)0))) {
                                            phi_r23_6 += 0x1C;
                                            phi_r26_3 = phi_r23_6;
                                            goto loop_208;
                                        }
                                    }
                                    temp_r3_18 = (unsigned char *) (phi_r26_3 + 4);
                                    lbl_803860E4 = temp_r3_18;
                                    if (temp_r3_18 == NULL) {
                                        goto block_210;
                                    }
                                    temp_r0_9 = M2C_FIELD(temp_r3_18, u8 *, 0x16);
                                    if (temp_r0_9 == 0xFF) {
                                        temp_r5_6 = M2C_FIELD(temp_r22_5, s32 *, 0x18);
                                        temp_r0_10 = M2C_FIELD(temp_r22_5, s32 *, 0x1C);
                                        arg_sp58 = temp_r5_6;
                                        arg_sp5C = temp_r0_10;
                                        arg_sp20 = temp_r5_6;
                                        arg_sp24 = temp_r0_10;
                                        fn_800D2C18((u32) &arg_sp20, temp_r22_5 + 0x20);
                                        arg_sp28 = arg_sp58;
                                        arg_sp2C = arg_sp5C;
                                        fn_800D32DC(&arg_sp28, 0, arg_sp58, ((s32)0));
                                    } else if (temp_r0_9 != 0) {
                                        temp_r5_7 = M2C_FIELD(temp_r22_5, s32 *, 0x18);
                                        temp_r0_11 = M2C_FIELD(temp_r22_5, s32 *, 0x1C);
                                        temp_r23_5 = M2C_FIELD(temp_r25_3, u8 *, 0x16);
                                        arg_sp50 = temp_r5_7;
                                        arg_sp54 = temp_r0_11;
                                        arg_sp10 = temp_r5_7;
                                        arg_sp14 = temp_r0_11;
                                        fn_800D2C18((u32) &arg_sp10, temp_r22_5 + 0x20);
                                        arg_sp18 = arg_sp50;
                                        arg_sp1C = arg_sp54;
                                        fn_800D22B4(&arg_sp18, arg_sp54, arg_sp50);
                                    }
                                } else {
block_210:
                                    temp_r23_6 = M2C_FIELD(temp_r25_3, u8 *, 0x16);
                                    temp_r5_8 = M2C_FIELD(lbl_803860B4, s32 *, 0x18);
                                    temp_r0_12 = M2C_FIELD(lbl_803860B4, u32 *, 0x1C);
                                    arg_sp60 = temp_r5_8;
                                    arg_sp64 = temp_r0_12;
                                    arg_sp30 = temp_r5_8;
                                    arg_sp34 = temp_r0_12;
                                    fn_800D2C18((u32) &arg_sp30, lbl_803860B4 + 0x20);
                                    arg_sp38 = arg_sp60;
                                    arg_sp3C = arg_sp64;
                                    fn_800D22B4(&arg_sp38, (s32) arg_sp64, arg_sp60);
                                }
                            }
                            M2C_FIELD(lbl_80386070, f32 *, 0x98) = temp_f31_5;
                        }
                    }
                }
            }
            break;
        case 2:                                     /* switch 1 */
            if (((u8) M2C_FIELD(temp_r25, u8 *, 0xE5) != 0) && (M2C_FIELD(temp_r25, u8 *, 0xE6) & 1)) {
                temp_r30 = M2C_FIELD(temp_r29, u32 *, 4);
                lbl_803860BC = temp_r30;
                temp_r24_6 = M2C_FIELD(temp_r30, u32 **, 8);
                phi_r23_7 = temp_r24_6 + 0x18;
                phi_r24 = temp_r24_6;
loop_221:
                temp_r21_8 = *phi_r23_7;
                if ((u32) (temp_r21_8 + 0x10000) != 0xFFFF) {
                    if (temp_r21_8 <= fn_801EFB1C(M2C_FIELD(temp_r25, f32 *, 0x98), ((s32)0))) {
                        phi_r23_7 += 0x18;
                        phi_r24 = phi_r23_7;
                        goto loop_221;
                    }
                }
                temp_r3_19 = (unsigned char *) (phi_r24 + 4);
                lbl_803860DC = temp_r3_19;
                __m2c_bw3 = (M2C_FIELD(temp_r30, u32 *, 0));
                temp_f3_2 = (*( f32 *)(void *)&__m2c_bw3);
                __m2c_bw4 = (M2C_FIELD(temp_r30, u32 *, 4));
                if ((lbl_80388F78 != temp_f3_2) || (lbl_80388F78 != (*( f32 *)(void *)&__m2c_bw4))) {
                    temp_r3_20 = M2C_FIELD(lbl_803860DC, u16 *, 0x12);
                    if ((temp_r3_20 != 0) && ((s32) M2C_FIELD(temp_r25, s32 *, 0x90) != (s32) temp_r3_20)) {
                        if (M2C_FIELD(temp_r25, s32 *, 0x220) & 0x100) {
                            temp_r4_12 = M2C_FIELD(temp_r25, s32 *, 0x15C);
                            __m2c_bw5 = (M2C_FIELD(temp_r30, u32 *, 4));
                            fn_80180598((u32) temp_r3_20, lbl_80388FB4, (f32) temp_r4_12, (temp_f3_2 * (f32) temp_r4_12) + (f32) (M2C_FIELD(temp_r25, s32 *, 0x158) % temp_r4_12), (f32) temp_r4_12, -(((*( f32 *)(void *)&__m2c_bw5) * (f32) temp_r4_12) - (f32) ((s32) M2C_FIELD(temp_r25, s32 *, 0x158) / temp_r4_12)), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r25, f32 *, 0x154));
                        } else {
                            __m2c_bw6 = (M2C_FIELD(temp_r30, u32 *, 4));
                            fn_80180598((u32) temp_r3_20, lbl_80388FB4, lbl_80388F70, temp_f3_2, lbl_80388F70, -(*( f32 *)(void *)&__m2c_bw6), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r25, f32 *, 0x154));
                        }
                        M2C_FIELD(lbl_80386070, s32 *, 0x90) = (s32) M2C_FIELD(lbl_803860DC, u16 *, 0x12);
                        M2C_FIELD(lbl_80386070, f32 *, 0x150) = (f32) ((lbl_80388FBC * (f32) M2C_FIELD(lbl_803860DC, u16 *, 0x12)) / lbl_80388FC0);
                    } else if (M2C_FIELD(temp_r25, s32 *, 0x220) & 0x100) {
                        temp_r3_21 = M2C_FIELD(temp_r25, s32 *, 0x15C);
                        __m2c_bw7 = (M2C_FIELD(temp_r30, u32 *, 4));
                        fn_80180598((u32) M2C_FIELD(temp_r25, s32 *, 0x90), lbl_80388FB4, (f32) temp_r3_21, (temp_f3_2 * (f32) temp_r3_21) + (f32) (M2C_FIELD(temp_r25, s32 *, 0x158) % temp_r3_21), (f32) temp_r3_21, -(((*( f32 *)(void *)&__m2c_bw7) * (f32) temp_r3_21) - (f32) ((s32) M2C_FIELD(temp_r25, s32 *, 0x158) / temp_r3_21)), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r25, f32 *, 0x154));
                    } else {
                        __m2c_bw8 = (M2C_FIELD(temp_r30, u32 *, 4));
                        fn_80180598((u32) (s32) ((lbl_80388FC0 * M2C_FIELD(temp_r25, f32 *, 0x150)) / lbl_80388FBC), lbl_80388FB4, lbl_80388F70, temp_f3_2, lbl_80388F70, -(*( f32 *)(void *)&__m2c_bw8), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r25, f32 *, 0x154));
                    }
                } else {
                    temp_r3_22 = M2C_FIELD(temp_r3_19, u16 *, 0x12);
                    if ((temp_r3_22 != 0) && ((s32) M2C_FIELD(temp_r25, s32 *, 0x90) != (s32) temp_r3_22)) {
                        if (M2C_FIELD(temp_r25, s32 *, 0x220) & 0x100) {
                            temp_r4_13 = M2C_FIELD(temp_r25, s32 *, 0x15C);
                            fn_80180598((u32) temp_r3_22, lbl_80388FB4, (f32) temp_r4_13, (f32) (M2C_FIELD(temp_r25, s32 *, 0x158) % temp_r4_13), (f32) temp_r4_13, (f32) ((s32) M2C_FIELD(temp_r25, s32 *, 0x158) / temp_r4_13), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r25, f32 *, 0x154));
                        } else {
                            fn_801803D0((u32) temp_r3_22, lbl_80388FB4, lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r25, f32 *, 0x154));
                        }
                        M2C_FIELD(lbl_80386070, s32 *, 0x90) = (s32) M2C_FIELD(lbl_803860DC, u16 *, 0x12);
                        M2C_FIELD(lbl_80386070, f32 *, 0x150) = (f32) ((lbl_80388FBC * (f32) M2C_FIELD(lbl_803860DC, u16 *, 0x12)) / lbl_80388FC0);
                    } else if (M2C_FIELD(temp_r25, s32 *, 0x220) & 0x100) {
                        temp_r3_23 = M2C_FIELD(temp_r25, s32 *, 0x15C);
                        fn_80180598((u32) M2C_FIELD(temp_r25, s32 *, 0x90), lbl_80388FB4, (f32) temp_r3_23, (f32) (M2C_FIELD(temp_r25, s32 *, 0x158) % temp_r3_23), (f32) temp_r3_23, (f32) ((s32) M2C_FIELD(temp_r25, s32 *, 0x158) / temp_r3_23), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r25, f32 *, 0x154));
                    } else {
                        fn_801803D0((u32) M2C_FIELD(temp_r25, s32 *, 0x90), lbl_80388FB4, lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r25, f32 *, 0x154));
                    }
                }
                lbl_80386074 = 1;
                M2C_FIELD(lbl_80386070, f32 *, 0x50) = (f32) M2C_FIELD(lbl_803860DC, f32 *, 0);
                M2C_FIELD(lbl_80386070, f32 *, 0x54) = (f32) M2C_FIELD(lbl_803860DC, f32 *, 4);
                M2C_FIELD(lbl_80386070, f32 *, 0x58) = (f32) M2C_FIELD(lbl_803860DC, f32 *, 8);
                fn_8015CD34();
                fn_8015D1C4();
                fn_8015D840((s32) lbl_80386070, ((s32)0), ((s32)0));
                temp_ret_10 = fn_8015D660((u32) M2C_FIELD(lbl_803860DC, u16 *, 0x10), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_ret_11 = fn_8015D484((u32) M2C_FIELD(lbl_803860DC, u16 *, 0xE), (u32) (u64) temp_ret_10, ((s32)0), (*( f32 *)(void *)&(temp_ret_10)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D2A4((u32) M2C_FIELD(lbl_803860DC, u16 *, 0xC), (u32) (u64) temp_ret_11, ((s32)0), (*( f32 *)(void *)&(temp_ret_11)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015E974(lbl_80386070 + 0x60, lbl_80386070 + 0x170);
                fn_8015D1C4();
                temp_ret_12 = fn_8015D660((u32) M2C_FIELD(lbl_803860DC, u16 *, 0x10), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_ret_13 = fn_8015D484((u32) M2C_FIELD(lbl_803860DC, u16 *, 0xE), (u32) (u64) temp_ret_12, ((s32)0), (*( f32 *)(void *)&(temp_ret_12)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D2A4((u32) M2C_FIELD(lbl_803860DC, u16 *, 0xC), (u32) (u64) temp_ret_13, ((s32)0), (*( f32 *)(void *)&(temp_ret_13)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015E974(lbl_80386070 + 0x70, lbl_80386070 + 0x180);
                fn_8015CD98();
                M2C_FIELD(lbl_80386070, s32 *, 0x80) = (s32) M2C_FIELD(lbl_803860DC, u16 *, 0xC);
                M2C_FIELD(lbl_80386070, s32 *, 0x84) = (s32) M2C_FIELD(lbl_803860DC, u16 *, 0xE);
                M2C_FIELD(lbl_80386070, s32 *, 0x88) = (s32) M2C_FIELD(lbl_803860DC, u16 *, 0x10);
                temp_r3_24 = lbl_80386070 + 0x50;
                fn_8015E974(temp_r3_24, temp_r3_24);
                temp_r3_25 = lbl_80386070 + 0x60;
                fn_8015E974(temp_r3_25, temp_r3_25);
                temp_r3_26 = lbl_80386070 + 0x70;
                fn_8015E974(temp_r3_26, temp_r3_26);
                temp_r12_6 = M2C_FIELD(lbl_80386070, M2C_UNK (**)(void *, void *, u16), 0x210);
                if (temp_r12_6 != NULL) {
                    temp_r12_6(lbl_803860DC, lbl_803860DC + 0xC, (u16) M2C_FIELD(lbl_80386070, s32 *, 0x90));
                }
                fn_801800C4((u32) (lbl_80386070 + 0x50), (u32) (lbl_80386070 + 0x60), (u32) (lbl_80386070 + 0x70));
                if ((u8) M2C_FIELD(lbl_80386070, u8 *, 0xE7) != 0) {
                    temp_r24_7 = (unsigned char *) (fn_8003E944(0) + 0x40);
                    temp_r6_4 = (u8 *)&lbl_802D2060 + 0x3B4;
                    temp_f0_2 = M2C_FIELD(lbl_80386070, f32 *, 0x50);
                    M2C_FIELD(&lbl_802D2060, f32 *, 0x3B4) = temp_f0_2;
                    M2C_FIELD(temp_r24_7, f32 *, 0) = temp_f0_2;
                    temp_f0_3 = M2C_FIELD(lbl_80386070, f32 *, 0x54);
                    M2C_FIELD(temp_r6_4, f32 *, 4) = temp_f0_3;
                    M2C_FIELD(temp_r24_7, f32 *, 4) = temp_f0_3;
                    temp_f0_4 = M2C_FIELD(lbl_80386070, f32 *, 0x58);
                    M2C_FIELD(temp_r6_4, f32 *, 8) = temp_f0_4;
                    M2C_FIELD(temp_r24_7, f32 *, 8) = temp_f0_4;
                    temp_r0_13 = M2C_FIELD(lbl_803860DC, u16 *, 0xC);
                    M2C_FIELD(&lbl_80386108, u16 *, 0) = temp_r0_13;
                    M2C_FIELD(temp_r24_7, s32 *, 0x10) = (s32) (s16) temp_r0_13;
                    temp_r0_14 = M2C_FIELD(lbl_803860DC, u16 *, 0xE);
                    M2C_FIELD(&lbl_80386108, u16 *, 2) = temp_r0_14;
                    M2C_FIELD(temp_r24_7, s32 *, 0x14) = (s32) (s16) temp_r0_14;
                    temp_r0_15 = M2C_FIELD(lbl_803860DC, u16 *, 0x10);
                    M2C_FIELD(&lbl_80386108, u16 *, 4) = temp_r0_15;
                    M2C_FIELD(temp_r24_7, s32 *, 0x18) = (s32) (s16) temp_r0_15;
                    fn_800138A0((u32) ((u8 *)&lbl_802D2060 + 0x3C0), (u32) &lbl_80386108, 0U, (u32) temp_r6_4, (u32) lbl_803860DC);
                    fn_80011CCC((u8 *)&lbl_802D2060 + 0x3F0, (u8 *)&lbl_802D2060 + 0x3C0);
                    memcpy(temp_r24_7 + 0x50, (u8 *)&lbl_802D2060 + 0x3F0, 0x40);
                    M2C_FIELD(temp_r24_7, f32 *, 0x1C) = (f32) M2C_FIELD(lbl_80386070, s32 *, 0x90);
                    M2C_FIELD(temp_r24_7, f32 *, 0x3C) = (f32) M2C_FIELD(lbl_80386070, f32 *, 0x150);
                    M2C_FIELD(temp_r24_7, f32 *, 0x2C) = (f32) lbl_80388F78;
                    M2C_FIELD(temp_r24_7, f32 *, 0x30) = (f32) lbl_80388F78;
                    M2C_FIELD(temp_r24_7, f32 *, 0x34) = (f32) lbl_80388FC4;
                    M2C_FIELD(temp_r24_7, f32 *, 0x38) = (f32) lbl_80388FC8;
                    __m2c_bw9 = (fn_800182F0((u32) temp_r24_7, 0U));
                    temp_f1_4 = (*( f32 *)(void *)&__m2c_bw9);
                    lbl_80385194 = 1;
                    lbl_80385B10 = M2C_FIELD(lbl_80386070, s32 *, 0xA0);
                    if (!(M2C_FIELD(lbl_80386070, s32 *, 0x220) & 0x200)) {
                        temp_r4_14 = (u32) (u64) fn_8008ADC0(0U, temp_f1_4, ((s32)0), ((s32)0));
                        if ((u8) M2C_FIELD(lbl_80386070, u8 *, 0xE9) != 0) {
                            fn_8016255C(0, (s32) temp_r4_14, ((s32)0));
                        }
                    }
                    lbl_802BD060 *= M2C_FIELD(lbl_80386070, f32 *, 0xEC);
                }
            }
            break;
        case 3:                                     /* switch 1 */
            if (((u8) M2C_FIELD(temp_r25, u8 *, 0xE5) != 0) && (M2C_FIELD(temp_r25, u8 *, 0xE6) & 1)) {
                fn_8015D1C4();
                temp_r25_4 = M2C_FIELD(temp_r29, u32 *, 4);
                temp_r24_8 = lbl_80386070;
                phi_r23_8 = (unsigned int *) (temp_r25_4 + 0x20);
                phi_r25_2 = (u32 *) temp_r25_4;
loop_254:
                temp_r21_9 = *phi_r23_8;
                if ((u32) (temp_r21_9 + 0x10000) != 0xFFFF) {
                    if (temp_r21_9 <= fn_801EFB1C(M2C_FIELD(temp_r24_8, f32 *, 0x98), ((s32)0))) {
                        phi_r23_8 += 0x20;
                        phi_r25_2 = phi_r23_8;
                        goto loop_254;
                    }
                }
                temp_r7_3 = (unsigned char *) (phi_r25_2 + 4);
                lbl_803860C0 = temp_r7_3;
                temp_r3_27 = M2C_FIELD(phi_r25_2, u16 *, 0x1E);
                if ((temp_r3_27 != 0) && ((s32) M2C_FIELD(temp_r24_8, s32 *, 0x90) != (s32) temp_r3_27)) {
                    if (M2C_FIELD(temp_r24_8, s32 *, 0x220) & 0x100) {
                        temp_r4_15 = M2C_FIELD(temp_r24_8, s32 *, 0x15C);
                        fn_80180598((u32) temp_r3_27, lbl_80388FB4, (f32) temp_r4_15, (M2C_FIELD(temp_r7_3, f32 *, 0xC) * (f32) temp_r4_15) + (f32) (M2C_FIELD(temp_r24_8, s32 *, 0x158) % temp_r4_15), (f32) temp_r4_15, -((M2C_FIELD(temp_r7_3, f32 *, 0x10) * (f32) temp_r4_15) - (f32) ((s32) M2C_FIELD(temp_r24_8, s32 *, 0x158) / temp_r4_15)), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r24_8, f32 *, 0x154));
                    } else {
                        fn_80180598((u32) temp_r3_27, lbl_80388FB4, lbl_80388F70, M2C_FIELD(temp_r7_3, f32 *, 0xC), lbl_80388F70, -M2C_FIELD(temp_r7_3, f32 *, 0x10), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r24_8, f32 *, 0x154));
                    }
                    M2C_FIELD(lbl_80386070, s32 *, 0x90) = (s32) M2C_FIELD(lbl_803860C0, u16 *, 0x1A);
                    M2C_FIELD(lbl_80386070, f32 *, 0x150) = (f32) ((lbl_80388FBC * (f32) M2C_FIELD(lbl_803860C0, u16 *, 0x1A)) / lbl_80388FC0);
                } else if (M2C_FIELD(temp_r24_8, s32 *, 0x220) & 0x100) {
                    temp_r4_16 = M2C_FIELD(temp_r24_8, s32 *, 0x15C);
                    fn_80180598((u32) temp_r3_27, lbl_80388FB4, (f32) temp_r4_16, (M2C_FIELD(temp_r7_3, f32 *, 0xC) * (f32) temp_r4_16) + (f32) (M2C_FIELD(temp_r24_8, s32 *, 0x158) % temp_r4_16), (f32) temp_r4_16, -((M2C_FIELD(temp_r7_3, f32 *, 0x10) * (f32) temp_r4_16) - (f32) ((s32) M2C_FIELD(temp_r24_8, s32 *, 0x158) / temp_r4_16)), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r24_8, f32 *, 0x154));
                } else {
                    fn_80180598((u32) (s32) ((lbl_80388FC0 * M2C_FIELD(temp_r24_8, f32 *, 0x150)) / lbl_80388FBC), lbl_80388FB4, lbl_80388F70, M2C_FIELD(temp_r7_3, f32 *, 0xC), lbl_80388F70, -M2C_FIELD(temp_r7_3, f32 *, 0x10), lbl_80388F94, lbl_80388FB8 * M2C_FIELD(temp_r24_8, f32 *, 0x154));
                }
                lbl_80386074 = 1;
                M2C_FIELD(lbl_80386070, f32 *, 0x50) = (f32) M2C_FIELD(lbl_803860C0, f32 *, 0);
                M2C_FIELD(lbl_80386070, f32 *, 0x54) = (f32) M2C_FIELD(lbl_803860C0, f32 *, 4);
                M2C_FIELD(lbl_80386070, f32 *, 0x58) = (f32) M2C_FIELD(lbl_803860C0, f32 *, 8);
                fn_8015CD34();
                fn_8015D1C4();
                fn_8015D840((s32) lbl_80386070, ((s32)0), ((s32)0));
                temp_ret_14 = fn_8015D660((u32) M2C_FIELD(lbl_803860C0, u16 *, 0x18), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_ret_15 = fn_8015D484((u32) M2C_FIELD(lbl_803860C0, u16 *, 0x16), (u32) (u64) temp_ret_14, ((s32)0), (*( f32 *)(void *)&(temp_ret_14)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D2A4((u32) M2C_FIELD(lbl_803860C0, u16 *, 0x14), (u32) (u64) temp_ret_15, ((s32)0), (*( f32 *)(void *)&(temp_ret_15)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015E974(lbl_80386070 + 0x60, lbl_80386070 + 0x170);
                fn_8015D1C4();
                temp_ret_16 = fn_8015D660((u32) M2C_FIELD(lbl_803860C0, u16 *, 0x18), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                /* add `extern f32 fn_8015D484(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret_17 = fn_8015D484((u32) M2C_FIELD(lbl_803860C0, u16 *, 0x16), (u32) (u64) temp_ret_16, ((s32)0), (*( f32 *)(void *)&(temp_ret_16)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D2A4((u32) M2C_FIELD(lbl_803860C0, u16 *, 0x14), (u32) (u64) temp_ret_17, ((s32)0), (*( f32 *)(void *)&(temp_ret_17)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015E974(lbl_80386070 + 0x70, lbl_80386070 + 0x180);
                fn_8015CD98();
                M2C_FIELD(lbl_80386070, s32 *, 0x80) = (s32) M2C_FIELD(lbl_803860C0, u16 *, 0x14);
                M2C_FIELD(lbl_80386070, s32 *, 0x84) = (s32) M2C_FIELD(lbl_803860C0, u16 *, 0x16);
                M2C_FIELD(lbl_80386070, s32 *, 0x88) = (s32) M2C_FIELD(lbl_803860C0, u16 *, 0x18);
                temp_r3_28 = lbl_80386070 + 0x50;
                fn_8015E974(temp_r3_28, temp_r3_28);
                temp_r3_29 = lbl_80386070 + 0x60;
                fn_8015E974(temp_r3_29, temp_r3_29);
                temp_r3_30 = lbl_80386070 + 0x70;
                fn_8015E974(temp_r3_30, temp_r3_30);
                fn_801800C4((u32) (lbl_80386070 + 0x50), (u32) (lbl_80386070 + 0x60), (u32) (lbl_80386070 + 0x70));
                if ((u8) M2C_FIELD(lbl_80386070, u8 *, 0xE7) != 0) {
                    temp_r24_9 = (unsigned char *) (fn_8003E944(0) + 0x40);
                    temp_r6_5 = (u8 *)&lbl_802D2060 + 0x430;
                    temp_f0_5 = M2C_FIELD(lbl_80386070, f32 *, 0x50);
                    M2C_FIELD(&lbl_802D2060, f32 *, 0x430) = temp_f0_5;
                    M2C_FIELD(temp_r24_9, f32 *, 0) = temp_f0_5;
                    temp_f0_6 = M2C_FIELD(lbl_80386070, f32 *, 0x54);
                    M2C_FIELD(temp_r6_5, f32 *, 4) = temp_f0_6;
                    M2C_FIELD(temp_r24_9, f32 *, 4) = temp_f0_6;
                    temp_f0_7 = M2C_FIELD(lbl_80386070, f32 *, 0x58);
                    M2C_FIELD(temp_r6_5, f32 *, 8) = temp_f0_7;
                    M2C_FIELD(temp_r24_9, f32 *, 8) = temp_f0_7;
                    temp_r0_16 = M2C_FIELD(lbl_803860C0, u16 *, 0x14);
                    M2C_FIELD(&lbl_80386110, u16 *, 0) = temp_r0_16;
                    M2C_FIELD(temp_r24_9, s32 *, 0x10) = (s32) (s16) temp_r0_16;
                    temp_r0_17 = M2C_FIELD(lbl_803860C0, u16 *, 0x16);
                    M2C_FIELD(&lbl_80386110, u16 *, 2) = temp_r0_17;
                    M2C_FIELD(temp_r24_9, s32 *, 0x14) = (s32) (s16) temp_r0_17;
                    temp_r0_18 = M2C_FIELD(lbl_803860C0, u16 *, 0x18);
                    M2C_FIELD(&lbl_80386110, u16 *, 4) = temp_r0_18;
                    M2C_FIELD(temp_r24_9, s32 *, 0x18) = (s32) (s16) temp_r0_18;
                    fn_800138A0((u32) ((u8 *)&lbl_802D2060 + 0x43C), (u32) &lbl_80386110, 0U, (u32) temp_r6_5, (u32) lbl_803860C0);
                    fn_80011CCC((u8 *)&lbl_802D2060 + 0x470, (u8 *)&lbl_802D2060 + 0x43C);
                    memcpy(temp_r24_9 + 0x50, (u8 *)&lbl_802D2060 + 0x470, 0x40);
                    M2C_FIELD(temp_r24_9, f32 *, 0x1C) = (f32) M2C_FIELD(lbl_80386070, s32 *, 0x90);
                    M2C_FIELD(temp_r24_9, f32 *, 0x3C) = (f32) M2C_FIELD(lbl_80386070, f32 *, 0x150);
                    M2C_FIELD(temp_r24_9, f32 *, 0x2C) = (f32) lbl_80388F78;
                    M2C_FIELD(temp_r24_9, f32 *, 0x30) = (f32) lbl_80388F78;
                    M2C_FIELD(temp_r24_9, f32 *, 0x34) = (f32) lbl_80388FC4;
                    M2C_FIELD(temp_r24_9, f32 *, 0x38) = (f32) lbl_80388FC8;
                    __m2c_bw10 = (fn_800182F0((u32) temp_r24_9, 0U));
                    temp_f1_5 = (*( f32 *)(void *)&__m2c_bw10);
                    lbl_80385194 = 1;
                    lbl_80385B10 = M2C_FIELD(lbl_80386070, s32 *, 0xA0);
                    if (!(M2C_FIELD(lbl_80386070, s32 *, 0x220) & 0x200)) {
                        temp_r4_17 = (u32) (u64) fn_8008ADC0(0U, temp_f1_5, ((s32)0), ((s32)0));
                        if ((u8) M2C_FIELD(lbl_80386070, u8 *, 0xE9) != 0) {
                            fn_8008ADB4((s32) lbl_80386070, (s32) temp_r4_17);
                        }
                    }
                    lbl_802BD060 *= M2C_FIELD(lbl_80386070, f32 *, 0xEC);
                }
            }
            break;
        case 5:                                     /* switch 1 */
        case 6:                                     /* switch 1 */
        case 7:                                     /* switch 1 */
            if (M2C_FIELD(temp_r25, u8 *, 0xE6) & 2) {
                temp_r24_10 = M2C_FIELD(temp_r29, u32 *, 4);
                phi_r23_9 = (unsigned int *) (temp_r24_10 + 0x14);
                phi_r24_2 = (u32 *) temp_r24_10;
loop_273:
                temp_r21_10 = *phi_r23_9;
                if ((u32) (temp_r21_10 + 0x10000) != 0xFFFF) {
                    if (temp_r21_10 <= fn_801EFB1C(M2C_FIELD(temp_r25, f32 *, 0x98), ((s32)0))) {
                        phi_r23_9 += 0x14;
                        phi_r24_2 = phi_r23_9;
                        goto loop_273;
                    }
                }
                lbl_803860C4 = phi_r24_2 + 4;
                M2C_FIELD(temp_r25, s8 *, 0xEA) = 1;
                temp_r0_19 = M2C_FIELD(temp_r29, u8 *, 0);
                switch ((s32) temp_r0_19) {         /* switch 2; irregular */
                case 5:                             /* switch 2 */
                    temp_r3_31 = M2C_FIELD(lbl_80386070, s32 *, 0x1B8);
                    if (temp_r3_31 < 2) {
                        temp_r5_9 = (u8 *)&lbl_802D2060 + 0x360;
                        M2C_FIELD(&lbl_802D2060, f32 *, 0x360) = (f32) M2C_FIELD(lbl_803860C4, f32 *, 0);
                        M2C_FIELD(temp_r5_9, f32 *, 4) = (f32) M2C_FIELD(lbl_803860C4, f32 *, 4);
                        M2C_FIELD(temp_r5_9, f32 *, 8) = (f32) M2C_FIELD(lbl_803860C4, f32 *, 8);
                        fn_80177E7C(temp_r3_31, (s32) lbl_803860C4, (s32) temp_r5_9, ((s32)0));
                        fn_80177EC8(M2C_FIELD(lbl_80386070, s32 *, 0x1B8), (s32) M2C_FIELD(lbl_803860C4, u8 *, 0xD), 0x43300000, (s32) lbl_80386070, (s32) lbl_803860C4);
                        M2C_FIELD(lbl_80386070, s32 *, 0x1B8) = (s32) (M2C_FIELD(lbl_80386070, s32 *, 0x1B8) + 1);
                    }
                    break;
                case 6:                             /* switch 2 */
                    fn_80177E54(1, (s32) lbl_803860C4, ((s32)0), ((s32)0), ((s32)0));
                    fn_80177E7C(1, (s32) lbl_803860C4, ((s32)0), ((s32)0));
                    fn_80177EC8(1, (s32) M2C_FIELD(lbl_803860C4, u8 *, 0xD), 0x43300000, (s32) M2C_FIELD(lbl_803860C4, u8 *, 0xC), (s32) lbl_803860C4);
                    break;
                case 7:                             /* switch 2 */
                    fn_80177F38((s32) M2C_FIELD(lbl_803860C4, u8 *, 0xD), 0x43300000, (s32) M2C_FIELD(lbl_803860C4, u8 *, 0xC));
                    break;
                }
            }
            break;
        }
    }
    if ((s32) M2C_FIELD(temp_r29, s32 *, 0xC) != -1) {
        M2C_FIELD(lbl_80386070, s32 *, 0x1A0) = 0;
        phi_r3_6 = (u32) M2C_FIELD(temp_r29, s32 *, 0xC);
        do {
            temp_r3_32 = fn_800ACF04(phi_r3_6, arg0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            phi_r3_6 = (u32) temp_r3_32;
        } while (temp_r3_32 >= 0);
    }
    fn_8015CD98();
    if ((u8) M2C_FIELD(temp_r29, u8 *, 0) == 0x13) {
        M2C_FIELD(lbl_80386070, s8 *, 0x1D1) = 0;
        M2C_FIELD(lbl_80386070, s8 *, 0x1D0) = 1;
        M2C_FIELD(lbl_80386070, u8 *, 0x3C) = 1U;
        M2C_FIELD(lbl_80386070, u8 *, 0x3D) = 1U;
        M2C_FIELD(lbl_80386070, u8 *, 0x3E) = 1U;
        M2C_FIELD(lbl_80386070, u8 *, 0x3F) = 1U;
    }
    if ((s32) M2C_FIELD(temp_r29, s32 *, 8) != -1) {
        M2C_FIELD(lbl_80386070, s32 *, 0x1A0) = (s32) (M2C_FIELD(lbl_80386070, s32 *, 0x1A0) + 1);
    }
    return (u32) M2C_FIELD(temp_r29, s32 *, 8);
}
