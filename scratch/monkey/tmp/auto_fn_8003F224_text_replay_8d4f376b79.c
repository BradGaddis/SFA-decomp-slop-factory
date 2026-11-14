#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385AA8;
extern f32 lbl_80385B00;
extern const f32 lbl_80387540;
extern const f32 lbl_80387544;
extern f32 lbl_80387560;
extern f64 lbl_80387578;
extern const f64 lbl_80387580;
extern const f32 lbl_80387588;
extern const f32 lbl_8038758C;
extern const f32 lbl_80387590;

u32 fn_8003F224(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[224] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s16 *)(sp_frame - 0xC))
#define arg_sp18 (*(u16 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(u32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp80 (*(s32 *)(sp_frame + 0x60))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp88 (*(s32 *)(sp_frame + 0x68))
#define arg_sp8C (*(f32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spB0 (*(s32 *)(sp_frame + 0x90))
#define arg_spB4 (*(s32 *)(sp_frame + 0x94))
#define arg_spB8 (*(s32 *)(sp_frame + 0x98))
#define arg_spBC (*(f32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))

    M2C_UNK (*temp_r12)();
    M2C_UNK (*temp_r12_2)();
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_ret;
    f32 temp_ret_2;
    f32 temp_ret_3;
    f32 var_f1;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f3;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r29_3;
    s32 temp_r3_2;
    s32 temp_r3_5;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r25;
    s32 var_r26;
    s32 var_r26_2;
    s32 var_r4_2;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;
    u32 temp_r30;
    u32 var_r27;
    u32 var_r28;
    u32 var_r28_2;
    u32 var_r28_3;
    u32 var_r3;
    u32 var_r4;
    u32 var_r5;
    u8 *temp_r25;
    u8 *temp_r29_2;
    u8 *temp_r29_4;
    u8 *temp_r29_5;
    u8 *temp_r3;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r5;
    u8 *var_r3_2;

    var_r3 = arg0;
    temp_r30 = var_r3;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        if ((s32) M2C_FIELD(temp_r30, s32 *, 0x170) > 0) {
            var_r28 = temp_r30;
            var_r25 = 0;
loop_9:
            if (var_r25 < (s32) M2C_FIELD(temp_r30, s32 *, 0x170)) {
                temp_r3 = M2C_FIELD(var_r28, void **, 0x1D4);
                if (temp_r3 != NULL) {
                    if ((s32) M2C_FIELD(temp_r30, s32 *, 0x1B0) != var_r25) {
                        if ((u32) M2C_FIELD(temp_r3, u32 *, 0x70) != 0U) {
                            goto block_6;
                        }
                    } else {
block_6:
                        temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(), 0x20);
                        if (temp_r12 != NULL) {
                            temp_r12();
                        }
                    }
                }
                var_r28 += 4;
                var_r25 += 1;
                goto loop_9;
            }
            var_r28_2 = temp_r30;
            var_r26 = 0;
loop_17:
            if (var_r26 < (s32) M2C_FIELD(temp_r30, s32 *, 0x1F4)) {
                temp_r3_2 = M2C_FIELD(var_r28_2, s32 *, 0x1F8);
                if ((s32) M2C_FIELD(temp_r30, s32 *, 0x1B0) != temp_r3_2) {
                    temp_r3_3 = (unsigned char *) (M2C_FIELD(temp_r30 + ((temp_r3_2 * 4) + 0x1D4), M2C_UNK *, 0));
                    if (temp_r3_3 != NULL) {
                        if ((u32) M2C_FIELD(temp_r3_3, u32 *, 0x70) == 0U) {
                            temp_r12_2 = M2C_FIELD(temp_r3_3, M2C_UNK (**)(), 0x20);
                            if (temp_r12_2 != NULL) {
                                temp_r12_2();
                            }
                        }
                    }
                }
                var_r28_2 += 4;
                var_r26 += 1;
                goto loop_17;
            }
            var_r28_3 = temp_r30;
            var_r27 = temp_r30;
            var_r26_2 = 0;
            temp_r3_4 = M2C_FIELD((temp_r30 + (M2C_FIELD(temp_r30, s32 *, 0x1B0) * 4)), void **, 0x1D4);
            arg_spA0 = M2C_FIELD(temp_r3_4, f32 *, 0x40);
            arg_spA4 = M2C_FIELD(temp_r3_4, f32 *, 0x44);
            arg_spA8 = M2C_FIELD(temp_r3_4, f32 *, 0x48);
            arg_spB0 = M2C_FIELD(temp_r3_4, s32 *, 0x50);
            arg_spB4 = M2C_FIELD(temp_r3_4, s32 *, 0x54);
            arg_spB8 = M2C_FIELD(temp_r3_4, s32 *, 0x58);
            arg_spBC = M2C_FIELD(temp_r3_4, f32 *, 0x5C);
            arg_spC0 = M2C_FIELD(temp_r3_4, f32 *, 0x60);
loop_22:
            if (var_r26_2 < (s32) M2C_FIELD(temp_r30, s32 *, 0x1F4)) {
                temp_r25 = (unsigned char *) (M2C_FIELD(temp_r30 + ((M2C_FIELD(var_r28_3, u32 *, 0x1F8) * 4) + 0x1D4), M2C_UNK *, 0));
                if (temp_r25 != NULL) {
                    temp_f29 = M2C_FIELD(var_r27, f32 *, 0x1FC);
                    temp_r29 = M2C_FIELD(var_r27, s32 *, 0x204);
                    fn_8003B898(&arg_spA0, &arg_spA0, temp_r25 + 0x40, temp_r29, ((s32)0));
                    temp_ret = fn_8003C180(temp_r29, (s32) (u32) (u64) fn_8003B5A8((u32) &arg_spB0, (u32) &arg_spB0, temp_r25 + 0x50, (u32) temp_r29, temp_f29), ((s32)0), ((s32)0));
                    arg_spBC = temp_ret;
                    arg_spC0 = fn_8003C180(temp_r29, (s32) (u32) (*( u64 *)(void *)&(temp_ret)), ((s32)0), ((s32)0));
                }
                var_r28_3 += 4;
                var_r27 += 0xC;
                var_r26_2 += 1;
                goto loop_22;
            }
            if (M2C_FIELD(temp_r30, f32 *, 0x1B4) < lbl_80387540) {
                temp_r29_2 = M2C_FIELD(temp_r30, void **, 0x1D4);
                arg_sp40 = M2C_FIELD(temp_r30, s32 *, 0x180) + M2C_FIELD(M2C_FIELD(temp_r29_2, void **, 0x88), s32 *, 4);
                arg_sp44 = M2C_FIELD(temp_r30, s32 *, 0x184);
                arg_sp48 = M2C_FIELD(temp_r30, f32 *, 0x188);
                fn_8003C754(&arg_sp70, &arg_sp40);
                fn_8015E874(&arg_sp70, &arg_sp70, M2C_FIELD(temp_r29_2, void **, 0x84));
                arg_sp80 = M2C_FIELD(temp_r30, s32 *, 0x190);
                temp_r7 = M2C_FIELD(temp_r30, s32 *, 0x194);
                arg_sp84 = temp_r7 + M2C_FIELD(M2C_FIELD(temp_r29_2, void **, 0x88), s32 *, 4);
                arg_sp88 = M2C_FIELD(temp_r30, s32 *, 0x198);
                arg_sp8C = M2C_FIELD(temp_r30, f32 *, 0x19C);
                arg_sp90 = M2C_FIELD(temp_r30, f32 *, 0x1A0);
                temp_f29_2 = M2C_FIELD(temp_r30, f32 *, 0x1B4);
                temp_r29_3 = M2C_FIELD(temp_r30, s32 *, 0x1BC);
                fn_8003B898(&arg_spA0, &arg_sp70, &arg_spA0, temp_r29_3, temp_r7);
                temp_ret_2 = fn_8003C180(temp_r29_3, (s32) (u32) (u64) fn_8003B5A8((u32) &arg_spB0, (u32) &arg_sp80, (u32) &arg_spB0, (u32) temp_r29_3, temp_f29_2), ((s32)0), ((s32)0));
                arg_spBC = temp_ret_2;
                arg_spC0 = fn_8003C180(temp_r29_3, (s32) (u32) (*( u64 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0));
            }
            if ((u32) M2C_FIELD(temp_r30, u32 *, 0x1C0) != 0U) {
                temp_r29_4 = M2C_FIELD(temp_r30, void **, 0x1D4);
                temp_r5 = M2C_FIELD(temp_r29_4, void **, 0x84);
                arg_sp34 = arg_spA0 - M2C_FIELD(temp_r5, f32 *, 0);
                arg_sp38 = arg_spA4 - M2C_FIELD(temp_r5, f32 *, 4);
                arg_sp3C = arg_spA8 - M2C_FIELD(temp_r5, f32 *, 8);
                fn_8003C614(temp_r30 + 0x180, (s32) &arg_sp34);
                M2C_FIELD(temp_r30, s32 *, 0x180) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x180) - M2C_FIELD(M2C_FIELD(temp_r29_4, void **, 0x88), s32 *, 4));
                M2C_FIELD(temp_r30, s32 *, 0x190) = arg_spB0;
                M2C_FIELD(temp_r30, s32 *, 0x194) = (s32) (arg_spB4 - M2C_FIELD(M2C_FIELD(temp_r29_4, void **, 0x88), s32 *, 4));
                M2C_FIELD(temp_r30, s32 *, 0x198) = arg_spB8;
                M2C_FIELD(temp_r30, f32 *, 0x19C) = arg_spBC;
                M2C_FIELD(temp_r30, f32 *, 0x1A0) = arg_spC0;
                M2C_FIELD(temp_r30, f32 *, 0x1B4) = (f32) M2C_FIELD(temp_r30, f32 *, 0x1C8);
                M2C_FIELD(temp_r30, f32 *, 0x1B8) = (f32) M2C_FIELD(temp_r30, f32 *, 0x1CC);
                M2C_FIELD(temp_r30, s32 *, 0x1BC) = (s32) M2C_FIELD(temp_r30, s32 *, 0x1D0);
                M2C_FIELD(temp_r30, s32 *, 0x1B0) = (s32) M2C_FIELD(temp_r30, s32 *, 0x1C4);
                M2C_FIELD(M2C_FIELD((temp_r30 + (M2C_FIELD(temp_r30, s32 *, 0x1B0) * 4)), void **, 0x1D4), s32 *, 0x74) = 1;
                M2C_FIELD(temp_r30, s32 *, 0x1F4) = 0;
                M2C_FIELD(temp_r30, u32 *, 0x1C0) = 0U;
            }
            temp_f29_3 = M2C_FIELD(temp_r30, f32 *, 0x15C);
            if (temp_f29_3 < lbl_80387540) {
                temp_r28 = M2C_FIELD(temp_r30, s32 *, 0x164);
                temp_r29_5 = M2C_FIELD(temp_r30, void **, 0x154);
                fn_8003B898(temp_r30 + 0x210, temp_r30 + 0x120, &arg_spA0, temp_r28, ((s32)0));
                temp_ret_3 = fn_8003C180(temp_r28, ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(temp_r30, f32 *, 0x22C) = temp_ret_3;
                M2C_FIELD(temp_r30, f32 *, 0x230) = fn_8003C180(temp_r28, (s32) (u32) (*( u64 *)(void *)&(temp_ret_3)), ((s32)0), ((s32)0));
                temp_f30 = M2C_FIELD(temp_r30, f32 *, 0x218) - M2C_FIELD(temp_r29_5, f32 *, 8);
                var_f3 = M2C_FIELD(temp_r30, f32 *, 0x214);
                temp_f31 = M2C_FIELD(temp_r30, f32 *, 0x210) - M2C_FIELD(temp_r29_5, f32 *, 0);
                temp_f5 = var_f3 - M2C_FIELD(temp_r29_5, f32 *, 4);
                var_f2 = (temp_f31 * temp_f31) + (temp_f30 * temp_f30);
                if (var_f2 > lbl_80387544) {
                    temp_f1 = __frsqrte(var_f2);
                    var_f3 = (f32) lbl_80387580;
                    temp_f1_2 = lbl_80387578 * temp_f1 * -(((f64) var_f2 * (temp_f1 * temp_f1)) - (f64) var_f3);
                    temp_f1_3 = lbl_80387578 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - (f64) var_f3);
                    var_f2 = (f32) ((f64) var_f2 * (lbl_80387578 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - (f64) var_f3)));
                } else if (var_f2 < lbl_80387544) {
                    var_f2 = lbl_80385AA8;
                } else {
                    arg_sp10 = var_f2;
                    temp_r3_5 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
                    switch (temp_r3_5) {            /* irregular */
                    case 0x7F800000:
                        if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                            var_r0 = 1;
                        } else {
                            var_r0 = 2;
                        }
                        break;
                    case 0x0:
                        if ((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF) {
                            var_r0 = 5;
                        } else {
                            var_r0 = 3;
                        }
                        break;
                    default:
                        var_r0 = 4;
                        break;
                    }
                    if (var_r0 == 1) {
                        var_f2 = lbl_80385AA8;
                    }
                }
                arg_sp28 = fn_8015F1BC(-temp_f5, var_f2, var_f3);
                arg_sp2C = fn_8015F1BC(temp_f31, temp_f30, ((s32)0));
                arg_sp30 = fn_8003BF68(M2C_FIELD(temp_r30, s32 *, 0x138), arg_spB8, 0, ((s32)0));
                if (temp_f29_3 < lbl_80387560) {
                    fn_8003B5A8(temp_r30 + 0x220, temp_r30 + 0x130, (u32) &arg_sp28, (u32) temp_r28, lbl_80387588 * temp_f29_3);
                } else {
                    fn_8003B5A8(temp_r30 + 0x220, (u32) &arg_sp28, (u32) &arg_spB0, (u32) temp_r28, lbl_80387588 * (temp_f29_3 - lbl_80387560));
                }
            } else {
                M2C_FIELD(temp_r30, f32 *, 0x210) = arg_spA0;
                M2C_FIELD(temp_r30, f32 *, 0x214) = arg_spA4;
                M2C_FIELD(temp_r30, f32 *, 0x218) = arg_spA8;
                M2C_FIELD(temp_r30, s32 *, 0x220) = arg_spB0;
                M2C_FIELD(temp_r30, s32 *, 0x224) = arg_spB4;
                M2C_FIELD(temp_r30, s32 *, 0x228) = arg_spB8;
                M2C_FIELD(temp_r30, f32 *, 0x22C) = arg_spBC;
                M2C_FIELD(temp_r30, f32 *, 0x230) = arg_spC0;
            }
            M2C_FIELD(temp_r30, f32 *, 0x40) = (f32) M2C_FIELD(temp_r30, f32 *, 0x210);
            M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) M2C_FIELD(temp_r30, f32 *, 0x214);
            M2C_FIELD(temp_r30, f32 *, 0x48) = (f32) M2C_FIELD(temp_r30, f32 *, 0x218);
            M2C_FIELD(temp_r30, s32 *, 0x50) = (s32) M2C_FIELD(temp_r30, s32 *, 0x220);
            M2C_FIELD(temp_r30, s32 *, 0x54) = (s32) M2C_FIELD(temp_r30, s32 *, 0x224);
            M2C_FIELD(temp_r30, s32 *, 0x58) = (s32) M2C_FIELD(temp_r30, s32 *, 0x228);
            M2C_FIELD(temp_r30, f32 *, 0x5C) = (f32) M2C_FIELD(temp_r30, f32 *, 0x22C);
            M2C_FIELD(temp_r30, f32 *, 0x60) = (f32) M2C_FIELD(temp_r30, f32 *, 0x230);
            if (M2C_FIELD(temp_r30, f32 *, 0x240) > lbl_80387544) {
                M2C_FIELD(temp_r30, s32 *, 0x248) = (s32) (fn_8003C9A4(0, 0x6000) + M2C_FIELD(temp_r30, s32 *, 0x248) + 0x2000);
                temp_f30_2 = fn_8015F068(M2C_FIELD(temp_r30, s32 *, 0x248));
                temp_f29_4 = fn_8015EFD0(M2C_FIELD(temp_r30, s32 *, 0x248));
                temp_f1_4 = M2C_FIELD(temp_r30, f32 *, 0x240);
                temp_f1_5 = temp_f1_4 * temp_f29_4;
                arg_sp24 = lbl_80387544;
                arg_sp1C = temp_f1_4 * temp_f30_2;
                arg_sp20 = temp_f1_5;
                arg_sp14 = (s16) M2C_FIELD(temp_r30, s32 *, 0x50);
                arg_sp14 = (s16) M2C_FIELD(temp_r30, s32 *, 0x54);
                arg_sp18 = (s16) M2C_FIELD(temp_r30, s32 *, 0x58);
                fn_8001295C((s32) &arg_sp4C, (s32) &arg_sp14, 4);
                fn_800131C4(&arg_sp1C, &arg_sp1C, &arg_sp4C);
                temp_r3_6 = (unsigned char *) (temp_r30 + 0x40);
                fn_8015E874(temp_r3_6, temp_r3_6, &arg_sp1C);
                M2C_FIELD(temp_r30, s32 *, 0x50) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x50) + (s32) (lbl_8038758C * (M2C_FIELD(temp_r30, f32 *, 0x240) * temp_f30_2)));
                M2C_FIELD(temp_r30, s32 *, 0x54) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x54) + (s32) (lbl_8038758C * (M2C_FIELD(temp_r30, f32 *, 0x240) * temp_f29_4)));
                M2C_FIELD(temp_r30, s32 *, 0x58) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x58) + (s32) (lbl_80387590 * (M2C_FIELD(temp_r30, f32 *, 0x240) * temp_f29_4)));
                M2C_FIELD(temp_r30, f32 *, 0x240) = (f32) -((lbl_80385B00 * M2C_FIELD(temp_r30, f32 *, 0x244)) - M2C_FIELD(temp_r30, f32 *, 0x240));
                if (M2C_FIELD(temp_r30, f32 *, 0x240) < lbl_80387544) {
                    M2C_FIELD(temp_r30, f32 *, 0x240) = (f32) lbl_80387544;
                }
            }
            var_r6 = M2C_FIELD(temp_r30, s32 *, 0x1F4) - 1;
            var_r3_2 = (unsigned char *) (temp_r30 + (var_r6 * 0xC));
            var_ctr = var_r6 + 1;
            if (var_r6 >= 0) {
loop_53:
                ((s32)0);
                if (M2C_FIELD(var_r3_2, f32 *, 0x1FC) == lbl_80387540) {
                    var_r4 = temp_r30;
                    var_r5 = temp_r30;
                    temp_r0 = M2C_FIELD((temp_r30 + (var_r6 * 4)), s32 *, 0x1F8);
                    var_r7 = 0;
                    var_r8 = 0;
                    M2C_FIELD(temp_r30, s32 *, 0x1C4) = temp_r0;
                    M2C_FIELD(temp_r30, s32 *, 0x1B0) = temp_r0;
                    M2C_FIELD(temp_r30, s32 *, 0x1F4) = (s32) ((M2C_FIELD(temp_r30, s32 *, 0x1F4) - var_r6) - 1);
loop_56:
                    if (var_r8 < (s32) M2C_FIELD(temp_r30, s32 *, 0x1F4)) {
                        temp_r0_2 = var_r7 + var_r6;
                        var_r7 += 1;
                        var_r8 += 1;
                        M2C_FIELD(var_r4, u8 ***, 0x1F8) = (unsigned char **) ((s32) M2C_FIELD(temp_r30 + ((temp_r0_2 * 4) + 0x1FC), M2C_UNK *, 0));
                        var_r4 += 4;
                        temp_r3_7 = (unsigned char *) (temp_r30 + (temp_r0_2 * 0xC));
                        M2C_FIELD(var_r5, f32 *, 0x1FC) = (f32) M2C_FIELD(temp_r3_7, f32 *, 0x208);
                        M2C_FIELD(var_r5, f32 *, 0x200) = (f32) M2C_FIELD(temp_r3_7, f32 *, 0x20C);
                        M2C_FIELD(var_r5, s32 *, 0x204) = (s32) M2C_FIELD(temp_r3_7, s32 *, 0x210);
                        var_r5 += 0xC;
                        goto loop_56;
                    }
                } else {
                    var_r3_2 -= 0xC;
                    var_r6 -= 1;
                    var_ctr -= 1;
                    if (var_ctr != 0) {
                        goto loop_53;
                    }
                }
            }
            temp_f1_6 = M2C_FIELD(temp_r30, f32 *, 0x1B4);
            var_f2_2 = lbl_80387540;
            if (temp_f1_6 < var_f2_2) {
                M2C_FIELD(temp_r30, f32 *, 0x1B4) = (f32) (temp_f1_6 + M2C_FIELD(temp_r30, f32 *, 0x1B8));
                temp_f0 = M2C_FIELD(temp_r30, f32 *, 0x1B4);
                if (temp_f0 > var_f2_2) {

                } else {
                    var_f2_2 = temp_f0;
                }
                M2C_FIELD(temp_r30, f32 *, 0x1B4) = var_f2_2;
            }
            temp_f1_7 = M2C_FIELD(temp_r30, f32 *, 0x15C);
            var_f2_3 = lbl_80387540;
            if (temp_f1_7 < var_f2_3) {
                M2C_FIELD(temp_r30, f32 *, 0x15C) = (f32) (temp_f1_7 + M2C_FIELD(temp_r30, f32 *, 0x160));
                temp_f0_2 = M2C_FIELD(temp_r30, f32 *, 0x15C);
                if (temp_f0_2 > var_f2_3) {

                } else {
                    var_f2_3 = temp_f0_2;
                }
                M2C_FIELD(temp_r30, f32 *, 0x15C) = var_f2_3;
            }
            var_r3 = temp_r30;
            var_r4_2 = 0;
loop_73:
            if (var_r4_2 < (s32) M2C_FIELD(temp_r30, s32 *, 0x1F4)) {
                M2C_FIELD(var_r3, f32 *, 0x1FC) = (f32) (M2C_FIELD(var_r3, f32 *, 0x1FC) + M2C_FIELD(var_r3, f32 *, 0x200));
                var_f1 = M2C_FIELD(var_r3, f32 *, 0x1FC);
                if (var_f1 > lbl_80387540) {
                    var_f1 = lbl_80387540;
                }
                M2C_FIELD(var_r3, f32 *, 0x1FC) = var_f1;
                var_r3 += 0xC;
                var_r4_2 += 1;
                goto loop_73;
            }
        }
    }
    return var_r3;
}
