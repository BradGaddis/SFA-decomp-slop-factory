#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual M2C_UNK v5(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
};
typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 pad_0C[0x4];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad_1C[0x4];
    f32 f20;
    f32 f24;
    f32 f28;
    u8 pad_2C[0x4];
    f32 f30;
    f32 f34;
    f32 f38;
} CObj;

__declspec(section ".data") extern M2C_UNK lbl_80212980;
__declspec(section ".data") extern M2C_UNK lbl_802129C0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern f32 lbl_802D270C;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern "C" u8 lbl_803854F0;
extern "C" M2C_UNK lbl_80386170;
extern "C" u32 lbl_80386174;
extern "C" u32 lbl_80386178;
extern "C" u32 lbl_8038617C;
extern "C" u32 lbl_80386180;
extern "C" s32 lbl_803862B4;
extern "C" const f32 lbl_8038938C;
extern "C" const f32 lbl_80389394;
extern "C" const f32 lbl_803893A0;
extern "C" const f32 lbl_803893A4;
extern "C" const f32 lbl_803893BC;
extern "C" const f32 lbl_803893C0;
extern "C" const f32 lbl_803893C8;
extern "C" const f32 lbl_803893D0;
extern "C" f32 lbl_803893D4;
extern "C" f32 lbl_803893DC;
extern "C" f64 lbl_803893E0;
extern "C" const f32 lbl_803893E8;
extern "C" const f32 lbl_803893EC;
extern "C" f32 lbl_803893F0;
extern "C" f32 lbl_803893F4;
extern "C" f32 lbl_803893F8;
extern "C" const f32 lbl_803893FC;
extern "C" const f32 lbl_80389400;
extern "C" const f32 lbl_80389404;
extern "C" f32 lbl_80389408;
extern "C" const f32 lbl_8038940C;
extern "C" f32 lbl_80389414;
extern "C" const f32 lbl_80389418;
extern "C" const f64 lbl_80389420;
extern "C" const f32 lbl_80389428;
extern "C" s32 lbl_8038B69C;

extern "C" void *memcpy(...);
extern "C" M2C_UNK fn_800D56C4(...);
extern "C" M2C_UNK fn_800D65BC(...);
extern "C" M2C_UNK fn_800D664C(...);
extern "C" M2C_UNK fn_8003D1D4(...);
extern "C" M2C_UNK fn_800D5B34(...);
extern "C" M2C_UNK fn_800D624C(...);
extern "C" M2C_UNK fn_800D631C(...);
extern "C" M2C_UNK fn_800D637C(...);
extern "C" M2C_UNK fn_800D59A0(...);
extern "C" M2C_UNK fn_800D5B6C(...);
extern "C" M2C_UNK fn_800D6560(...);
extern "C" M2C_UNK fn_800D63C8(...);
extern "C" M2C_UNK fn_800CAA44(...);
extern "C" M2C_UNK fn_800CDEF4(...);
extern "C" M2C_UNK fn_800CF3D0(...);
extern "C" M2C_UNK fn_800CFAD4(...);
extern "C" M2C_UNK fn_800D5810(...);
extern "C" M2C_UNK fn_800B0F14(...);
extern "C" M2C_UNK fn_800D5908(...);
extern "C" M2C_UNK fn_800D5B64(...);
extern "C" M2C_UNK fn_800D5B80(...);
    extern M2C_UNK fn_801F9500();
extern "C" M2C_UNK fn_800D6470(...);
extern "C" M2C_UNK fn_800EF830(...);
extern "C" M2C_UNK fn_800EF1A0(...);
extern "C" M2C_UNK fn_800EFBD0(...);
extern "C" M2C_UNK fn_800D5B5C(...);
extern "C" M2C_UNK fn_800D5BC8(...);
extern "C" M2C_UNK fn_80089D18(...);
extern "C" M2C_UNK fn_800D8FC8(...);
extern "C" M2C_UNK fn_800D5D08(...);
extern "C" u32 fn_800CC59C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1) {
    M2C_UNK sp224;
    f32 sp220;
    f32 sp21C;
    f32 sp218;
    f32 sp214;
    f32 sp210;
    f32 sp20C;
    f32 sp208;
    f32 sp204;
    f32 sp200;
    f32 sp1FC;
    f32 sp1F8;
    f32 sp1F4;
    s32 sp1F0;
    s32 sp1EC;
    s32 sp1E8;
    s32 sp1E4;
    s32 sp1E0;
    s32 sp1DC;
    s32 sp1D8;
    s32 sp1D4;
    s32 sp1D0;
    s32 sp1CC;
    s32 sp1C8;
    f32 sp1C4;
    s32 sp1C0;
    s32 sp1BC;
    f32 sp1B8;
    s32 sp1B4;
    s32 sp1B0;
    f32 sp1AC;
    f32 sp1A8;
    f32 sp1A4;
    f32 sp1A0;
    f32 sp198;
    f32 sp194;
    f32 sp190;
    f32 sp180;
    M2C_UNK sp170;
    f32 sp16C;
    f32 sp168;
    f32 sp164;
    f32 sp160;
    f32 sp15C;
    f32 sp158;
    f32 sp154;
    f32 sp150;
    f32 sp14C;
    s32 sp148;
    s32 sp144;
    s32 sp140;
    f32 sp13C;
    f32 sp138;
    f32 sp134;
    f32 sp130;
    f32 sp12C;
    f32 sp128;
    f32 sp124;
    f32 sp120;
    f32 sp11C;
    f32 sp118;
    f32 sp114;
    f32 sp110;
    u32 sp10C;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    u32 sp188;
    u32 sp184;
    u32 unksp41;
    u32 unksp47;
    u32 unksp46;
    u32 unksp45;
    u32 unksp3F;
    u32 unksp3E;
    u32 unksp3D;
    u32 unksp43;
    u32 unksp42;
    u32 unksp37;
    u32 unksp36;
    u32 unksp35;
    u32 unksp3B;
    u32 unksp3A;
    u32 unksp39;
    u32 unksp31;
    u32 unksp33;
    u32 unksp32;
    u32 unksp2F;
    u32 unksp2E;
    u32 unksp2D;
    u32 *sp108;                                     /* compiler-managed */
    u32 sp104;
    u32 *sp100;
    u32 spFC;
    u32 *spF8;
    u32 spF4;
    u32 *spF0;
    u32 spEC;
    u32 *spE8;
    u32 spE4;
    u32 *spE0;
    u32 spDC;
    u32 *spD8;
    u32 spD4;
    u32 *spD0;
    u32 spCC;
    u32 *spC8;
    u32 spC4;
    u32 *spC0;
    u32 spBC;
    u32 *spB8;
    u32 spB4;
    u32 *spB0;
    u32 spAC;
    u32 *spA8;
    u32 spA4;
    u32 *spA0;
    u32 sp9C;
    u32 *sp98;
    u32 sp94;
    u32 *sp90;
    u32 sp8C;
    u32 *sp88;
    u32 sp84;
    u32 *sp80;
    u32 sp7C;
    u32 *sp78;
    u32 sp74;
    u32 *sp70;
    u32 sp6C;
    u32 *sp68;
    u32 sp64;
    u32 *sp60;
    u32 sp5C;
    u32 *sp58;
    u32 sp54;
    u32 *sp50;
    u32 sp4C;
    u32 *sp48;
    s32 sp44;                                       /* compiler-managed */
    s32 sp40;                                       /* compiler-managed */
    s32 sp3C;                                       /* compiler-managed */
    s32 sp38;                                       /* compiler-managed */
    s32 sp34;                                       /* compiler-managed */
    s32 sp30;                                       /* compiler-managed */
    s32 sp2C;                                       /* compiler-managed */
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    f32 *var_r6;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f5;
    f64 var_f0;
    s16 temp_r0_2;
    s32 *temp_r3;
    s32 *temp_r3_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r0_6;
    s32 var_r25;
    s8 temp_r26_2;
    u16 temp_r23;
    u16 temp_r24;
    u32 *var_r3_11;
    u32 *var_r3_13;
    u32 *var_r3_15;
    u32 *var_r3_17;
    u32 *var_r3_19;
    u32 *var_r3_21;
    u32 *var_r3_23;
    u32 *var_r3_25;
    u32 *var_r3_29;
    u32 *var_r3_31;
    u32 *var_r3_33;
    u32 *var_r3_36;
    u32 *var_r3_37;
    u32 *var_r3_38;
    u32 *var_r3_3;
    u32 *var_r3_40;
    u32 *var_r3_42;
    u32 *var_r3_44;
    u32 *var_r3_5;
    u32 *var_r3_7;
    u32 temp_r23_2;
    u32 temp_r23_3;
    u32 temp_r26;
    u32 temp_r3_2;
    u32 temp_r3_4;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0_3;
    u32 var_r0_5;
    u32 var_r27;
    u32 var_r27_2;
    u32 var_r30;
    u32 var_r3_27;
    u32 var_r4;
    u32 var_r5_8;
    u8 temp_r0;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 var_r3;
    u8 var_r3_10;
    u8 var_r3_12;
    u8 var_r3_14;
    u8 var_r3_16;
    u8 var_r3_18;
    u8 var_r3_20;
    u8 var_r3_22;
    u8 var_r3_24;
    u8 var_r3_26;
    u8 var_r3_28;
    u8 var_r3_2;
    u8 var_r3_30;
    u8 var_r3_32;
    u8 var_r3_34;
    u8 var_r3_35;
    u8 var_r3_39;
    u8 var_r3_41;
    u8 var_r3_43;
    u8 var_r3_4;
    u8 var_r3_6;
    u8 var_r3_8;
    u8 var_r3_9;
    u8 var_r4_10;
    u8 var_r4_11;
    u8 var_r4_12;
    u8 var_r4_13;
    u8 var_r4_14;
    u8 var_r4_15;
    u8 var_r4_16;
    u8 var_r4_17;
    u8 var_r4_18;
    u8 var_r4_19;
    u8 var_r4_20;
    u8 var_r4_21;
    u8 var_r4_22;
    u8 var_r4_23;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u8 var_r4_5;
    u8 var_r4_6;
    u8 var_r4_7;
    u8 var_r4_8;
    u8 var_r4_9;
    u8 var_r5;
    u8 var_r5_10;
    u8 var_r5_2;
    u8 var_r5_3;
    u8 var_r5_4;
    u8 var_r5_5;
    u8 var_r5_6;
    u8 var_r5_7;
    u8 var_r5_9;
    void *temp_r29;

    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(((u8 *)0), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(((u8 *)0), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(((u8 *)0), f64 *, -0x30) = (f64) saved_reg_f29;
    *((s32 *) &var_r30) = arg4;
    lbl_8038617C = 1U;
    lbl_80386180 = (u32) (u8) (arg5 == 0);
    M2C_STRUCT_COPY((s32) &sp220 + 4, (s32) ((u8 *)&lbl_802129C0 + 0xBDC) + 4, 0x4E8);
    temp_r29 = &sp224 + (arg3 * 8);
    if (var_r30 == 0) {
        var_r30 = (u32) &lbl_80212980;
    }
    sp1A0 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10C8);
    sp1A4 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10CC);
    sp1A8 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10D0);
    sp108 = (unsigned int *) NULL;
    sp1A0 = ((CObj *)(var_r30))->f30;
    sp1A4 = ((CObj *)(var_r30))->f34;
    sp1A8 = ((CObj *)(var_r30))->f38;
    sp190 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10D4);
    sp194 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10D8);
    sp198 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10DC);
    sp190 = ((CObj *)(var_r30))->f20;
    sp194 = ((CObj *)(var_r30))->f24;
    sp198 = ((CObj *)(var_r30))->f28;
    temp_r0 = M2C_FIELD(temp_r29, u8 *, 2);
    sp10C = -1U;
    switch ((s32) temp_r0) {                        /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_f29 = (f32) M2C_FIELD(temp_r29, u16 *, 4) / lbl_80389394;
        if (arg1 != 0) {
            M2C_FIELD(arg1, s32 **, 0) = (int *) (NULL);
            temp_r3 = M2C_FIELD(arg1, s32 **, 0);
            if (temp_r3 != NULL) {
                var_r0 = *temp_r3;
            } else {
                var_r0 = -1;
            }
            M2C_FIELD(arg1, s32 *, 4) = var_r0;
        }
        temp_r26 = lbl_80386178;
        if (temp_r26 == 0) {
            var_r27 = 0;
            var_r4 = -1U;
        } else {
            temp_r23 = *((u8 *)&lbl_802D3FE0 + (M2C_FIELD(temp_r29, s16 *, 0) * 2));
            temp_ret = fn_8003D1D4((u32) &lbl_802B2900, temp_r26, -1U, 0x400U);
  var_r27 = temp_r3_2;
             temp_r3_2 = temp_ret;
            if (var_r27 == 0) {
                var_r27 = 0;
            } else {
                fn_800D664C(temp_r3_2, lbl_803862B4 + (temp_r23 * 4), temp_r26 + 0x58, temp_r26 + 0x38, 1U, M2C_BITWISE(f32, temp_ret));
                if ((u8) M2C_FIELD(var_r27, u8 *, 0x1D6) == 0) {
                    if (var_r27 != 0) {
                        fn_800D65BC(var_r27);
                    }
                    var_r27 = 0;
                }
            }
            if (var_r27 == 0) {
                var_r27 = 0;
                var_r4 = -1U;
            } else {
                if (arg1 != 0) {
                    M2C_FIELD(arg1, s32 **, 0) = (s32 *) var_r27;
                    temp_r3_3 = M2C_FIELD(arg1, s32 **, 0);
                    if (temp_r3_3 != NULL) {
                        var_r0_2 = *temp_r3_3;
                    } else {
                        var_r0_2 = -1;
                    }
                    M2C_FIELD(arg1, s32 *, 4) = var_r0_2;
                }
                fn_800D56C4(var_r27);
                if (arg2 != 0) {
                    var_r0_3 = arg2;
                } else {
                    var_r0_3 = lbl_80386178;
                }
                M2C_FIELD(var_r27, u32 *, 0x1AC) = var_r0_3;
                temp_r3_4 = M2C_FIELD(var_r27, u32 *, 0x1AC);
                if (temp_r3_4 != 0) {
                    var_r0_4 = M2C_FIELD(temp_r3_4, M2C_UNK *, 0);
                } else {
                    var_r0_4 = -1;
                }
                M2C_FIELD(var_r27, s32 *, 0x1B0) = var_r0_4;
                fn_800D637C((void *) var_r27, NULL);
                fn_800D631C((void *) var_r27, 0, 0);
                fn_800D624C((void *) var_r27, ((s32)0));
                if ((u32) lbl_8038617C != 0U) {
                    M2C_FIELD(var_r27, u8 *, 0x46) = (u8) (M2C_FIELD(var_r27, u8 *, 0x46) | 1);
                }
                if ((u32) lbl_80386180 != 0U) {
                    fn_800D5B34(var_r27, 0U);
                }
                fn_800D59A0((void *) var_r27, 1, ((s32)0), ((s32)0));
                M2C_FIELD(var_r27, u16 *, 0x44) = (u16) (M2C_FIELD(var_r27, u16 *, 0x44) | 0x100);
                if (var_r27 != 0) {
                    var_r4 = M2C_FIELD(var_r27, u32 *, 0);
                } else {
                    var_r4 = -1U;
                }
            }
        }
        sp108 = (unsigned int *) var_r27;
        var_r3 = 0;
        sp10C = var_r4;
        if ((var_r27 != 0) && ((u32) M2C_FIELD(var_r27, M2C_UNK *, 0) == var_r4)) {
            var_r3 = 1;
        }
        if (var_r3 != 0) {
            var_r3_2 = 0;
            sp100 = (u32 *) sp108;
            sp104 = sp10C;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_2 = 1;
            }
            if (var_r3_2 != 0) {
                var_r4_2 = 0;
                if ((sp100 != NULL) && ((u32) *sp100 == sp104)) {
                    var_r4_2 = 1;
                }
                if (var_r4_2 != 0) {
                    var_r3_3 = sp100;
                } else {
                    var_r3_3 = (unsigned int *) (NULL);
                }
                fn_800D59A0(var_r3_3, 0, (s32) sp108, ((s32)0));
            }
            if (arg2 == 0) {
                var_r3_4 = 0;
                spF8 = (u32 *) sp108;
                spFC = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_4 = 1;
                }
                if (var_r3_4 != 0) {
                    if (var_r30 != 0) {
                        var_r6 = &sp1F4;
                        sp1F4 = ((CObj *)(var_r30))->f00;
                        sp1F8 = ((CObj *)(var_r30))->f04;
                        sp1FC = ((CObj *)(var_r30))->f08;
                        sp200 = ((CObj *)(var_r30))->f10;
                        sp204 = ((CObj *)(var_r30))->f14;
                        sp208 = ((CObj *)(var_r30))->f18;
                        sp20C = ((CObj *)(var_r30))->f20;
                        sp210 = ((CObj *)(var_r30))->f24;
                        sp214 = ((CObj *)(var_r30))->f28;
                        sp218 = ((CObj *)(var_r30))->f30;
                        sp21C = ((CObj *)(var_r30))->f34;
                        sp220 = ((CObj *)(var_r30))->f38;
                    } else {
                        var_r6 = &lbl_802D270C;
                    }
                    var_r4_3 = 0;
                    sp1C4 = M2C_FIELD(var_r6, f32 *, 0);
                    sp1C8 = M2C_FIELD(var_r6, s32 *, 4);
                    sp1CC = M2C_FIELD(var_r6, s32 *, 8);
                    sp1D0 = M2C_FIELD(var_r6, s32 *, 0xC);
                    sp1D4 = M2C_FIELD(var_r6, s32 *, 0x10);
                    sp1D8 = M2C_FIELD(var_r6, s32 *, 0x14);
                    sp1DC = M2C_FIELD(var_r6, s32 *, 0x18);
                    sp1E0 = M2C_FIELD(var_r6, s32 *, 0x1C);
                    sp1E4 = M2C_FIELD(var_r6, s32 *, 0x20);
                    sp1E8 = M2C_FIELD(var_r6, s32 *, 0x24);
                    sp1EC = M2C_FIELD(var_r6, s32 *, 0x28);
                    sp1F0 = M2C_FIELD(var_r6, s32 *, 0x2C);
                    if ((spF8 != NULL) && ((u32) *spF8 == spFC)) {
                        var_r4_3 = 1;
                    }
                    if (var_r4_3 != 0) {
                        var_r3_5 = spF8;
                    } else {
                        var_r3_5 = (unsigned int *) (NULL);
                    }
                    fn_800D63C8((u32) var_r3_5, (u32) &sp1C4);
                }
            } else {
                var_r3_6 = 0;
                spF0 = (u32 *) sp108;
                spF4 = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_6 = 1;
                }
                if (var_r3_6 != 0) {
                    var_r4_4 = 0;
                    if ((spF0 != NULL) && ((u32) *spF0 == spF4)) {
                        var_r4_4 = 1;
                    }
                    if (var_r4_4 != 0) {
                        var_r3_7 = spF0;
                    } else {
                        var_r3_7 = (unsigned int *) (NULL);
                    }
                    fn_800D6560(var_r3_7, (void *) var_r30);
                }
            }
            if (farg1 > lbl_8038938C) {
                var_r3_8 = 0;
                spE8 = (u32 *) sp108;
                spEC = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_8 = 1;
                }
                if (var_r3_8 != 0) {
                    var_r4_5 = 0;
                    if ((spE8 != NULL) && ((u32) *spE8 == spEC)) {
                        var_r4_5 = 1;
                    }
                    if (var_r4_5 != 0) {

                    }
                    fn_800D5B6C(farg1);
                }
            } else {
                temp_r3_5 = M2C_FIELD(temp_r29, u8 *, 6);
                if (temp_r3_5 != 0) {
                    var_r3_9 = 0;
                    spE0 = (u32 *) sp108;
                    spE4 = sp10C;
                    if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                        var_r3_9 = 1;
                    }
                    if (var_r3_9 != 0) {
                        var_r4_6 = 0;
                        if ((spE0 != NULL) && ((u32) *spE0 == spE4)) {
                            var_r4_6 = 1;
                        }
                        if (var_r4_6 != 0) {

                        }
                        fn_800D5B6C(lbl_803893DC * (f32) temp_r3_5);
                    }
                }
            }
            temp_r3_6 = M2C_FIELD(temp_r29, u8 *, 7);
            if (temp_r3_6 != 0) {
                var_r3_10 = 0;
                spD8 = (u32 *) sp108;
                spDC = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_10 = 1;
                }
                if (var_r3_10 != 0) {
                    var_r4_7 = 0;
                    if ((spD8 != NULL) && ((u32) *spD8 == spDC)) {
                        var_r4_7 = 1;
                    }
                    if (var_r4_7 != 0) {
                        var_r3_11 = spD8;
                    } else {
                        var_r3_11 = (unsigned int *) (NULL);
                    }
                    fn_800D5810((u32) var_r3_11, -1U, lbl_803893DC * (f32) temp_r3_6);
                }
            }
            var_r3_12 = 0;
            spD0 = (u32 *) sp108;
            spD4 = sp10C;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_12 = 1;
            }
            if (var_r3_12 != 0) {
                var_r4_8 = 0;
                if ((spD0 != NULL) && ((u32) *spD0 == spD4)) {
                    var_r4_8 = 1;
                }
                if (var_r4_8 != 0) {
                    var_r3_13 = spD0;
                } else {
                    var_r3_13 = (unsigned int *) (NULL);
                }
                M2C_FIELD(var_r3_13, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_13, u16 *, 0x44) | 8);
            }
        }
        break;
    case 1:                                         /* switch 1 */
        fn_800CFAD4(arg2, (u32) M2C_FIELD(temp_r29, s16 *, 0), var_r30, 0U, 0U, 0U);
        break;
    case 2:                                         /* switch 1 */
        fn_800CF3D0(arg2, (u32) M2C_FIELD(temp_r29, s16 *, 0), var_r30, 0U, 0U, lbl_803893D4);
        break;
    case 3:                                         /* switch 1 */
        fn_800CDEF4(arg2, (u32) M2C_FIELD(temp_r29, s16 *, 0), (u32) M2C_FIELD(temp_r29, u8 *, 3), (u32) &sp1A0, (u32) &sp190, 0U, lbl_803893D4, farg1, ((s32)0), ((s32)0), ((s32)0));
        break;
    case 4:                                         /* switch 1 */
        fn_800CAA44((u32) &sp1A0, lbl_803893D4);
        break;
    }
    var_r4_9 = 0;
    if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
        var_r4_9 = 1;
    }
    if (var_r4_9 != 0) {
        temp_r0_2 = M2C_FIELD(temp_r29, s16 *, 0);
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0x19C:                                 /* switch 2 */
            fn_800B0F14(&sp180, &sp170, NULL);
            temp_f3 = sp184 - ((CObj *)(var_r30))->f34;
            temp_f1 = sp180 - ((CObj *)(var_r30))->f30;
            temp_f6 = (f32) temp_f3;
            temp_f4 = sp188 - ((CObj *)(var_r30))->f38;
            var_f5 = lbl_8038938C;
            temp_f7 = (f32) temp_f1;
            sp134 = temp_f1;
            temp_f2 = (f32) temp_f4;
            sp138 = temp_f3;
            sp13C = temp_f4;
            temp_f1_2 = (temp_f2 * temp_f2) + ((temp_f7 * temp_f7) + (temp_f6 * temp_f6));
            if (temp_f1_2 != var_f5) {
                if (var_f5 == temp_f1_2) {
                    var_f0 = lbl_803893E0;
                } else {
                    var_f0 = (f64) temp_f1_2 * __frsqrte(temp_f1_2);
                }
                var_f5 = (f32) var_f0;
            }
            temp_f1_3 = (f32) M2C_FIELD(temp_r29, u16 *, 4) / lbl_80389394;
            temp_f3_2 = lbl_803893E8 * temp_f1_3;
            temp_f0 = lbl_803893EC * temp_f1_3;
            if (var_f5 < temp_f3_2) {
                var_f0_2 = lbl_803893F0;
            } else if (var_f5 < temp_f0) {
                var_f0_2 = (lbl_803893F0 * (temp_f0 - var_f5)) / (temp_f0 - temp_f3_2);
            } else {
                var_f0_2 = lbl_8038938C;
            }
            var_r3_14 = 0;
            spC8 = (u32 *) sp108;
            spCC = sp10C;
            temp_r26_2 = (s8) var_f0_2;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_14 = 1;
            }
            if (var_r3_14 != 0) {
                var_r4_10 = 0;
                if ((spC8 != NULL) && ((u32) *spC8 == spCC)) {
                    var_r4_10 = 1;
                }
                if (var_r4_10 != 0) {
                    var_r3_15 = spC8;
                } else {
                    var_r3_15 = (unsigned int *) (NULL);
                }
                fn_800D59A0(var_r3_15, 0, (s32) sp108, ((s32)0));
            }
            if ((s32) (M2C_FIELD(temp_r29, u16 *, 4) % 10) == 1) {
                sp44 = lbl_8038B69C;
                sp44 = 0xFF;
                var_r3_16 = 0;
                unksp45 = 0x73;
                unksp46 = 0x5A;
                unksp47 = (((u32) temp_r26_2 >> 1U) & 0x7F) + 0x80;
                sp78 = (u32 *) sp108;
                sp7C = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_16 = 1;
                }
                if (var_r3_16 != 0) {
                    var_r5 = 0;
                    sp28 = (s32) sp44;
                    if ((sp78 != NULL) && ((u32) *sp78 == sp7C)) {
                        var_r5 = 1;
                    }
                    if (var_r5 != 0) {
                        var_r3_17 = sp78;
                    } else {
                        var_r3_17 = (unsigned int *) (NULL);
                    }
                    fn_800D5908((u32) var_r3_17, (u32) &sp28, -1U);
                }
                sp40 = lbl_8038B69C;
                sp40 = 0xFF;
                var_r3_18 = 0;
                unksp41 = 0x73;
                unksp42 = 0x5A;
                unksp43 = temp_r26_2;
                sp70 = (u32 *) sp108;
                sp74 = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_18 = 1;
                }
                if (var_r3_18 != 0) {
                    var_r5_2 = 0;
                    sp24 = (s32) sp40;
                    if ((sp70 != NULL) && ((u32) *sp70 == sp74)) {
                        var_r5_2 = 1;
                    }
                    if (var_r5_2 != 0) {
                        var_r3_19 = sp70;
                    } else {
                        var_r3_19 = (unsigned int *) (NULL);
                    }
                    fn_800D5908((u32) var_r3_19, (u32) &sp24, 2U);
                }
            } else {
                sp3C = lbl_8038B69C;
                sp3C = 0x78;
                unksp3D = 0x78;
                var_r3_20 = 0;
                unksp3E = 0xFF;
                unksp3F = (((u32) temp_r26_2 >> 1U) & 0x7F) + 0x80;
                sp68 = (u32 *) sp108;
                sp6C = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_20 = 1;
                }
                if (var_r3_20 != 0) {
                    var_r5_3 = 0;
                    sp20 = (s32) sp3C;
                    if ((sp68 != NULL) && ((u32) *sp68 == sp6C)) {
                        var_r5_3 = 1;
                    }
                    if (var_r5_3 != 0) {
                        var_r3_21 = sp68;
                    } else {
                        var_r3_21 = (unsigned int *) (NULL);
                    }
                    fn_800D5908((u32) var_r3_21, (u32) &sp20, -1U);
                }
                sp38 = lbl_8038B69C;
                var_r3_22 = 0;
                sp38 = 0x78;
                unksp39 = 0x78;
                unksp3A = 0xFF;
                unksp3B = temp_r26_2;
                sp60 = (u32 *) sp108;
                sp64 = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_22 = 1;
                }
                if (var_r3_22 != 0) {
                    var_r5_4 = 0;
                    sp1C = (s32) sp38;
                    if ((sp60 != NULL) && ((u32) *sp60 == sp64)) {
                        var_r5_4 = 1;
                    }
                    if (var_r5_4 != 0) {
                        var_r3_23 = sp60;
                    } else {
                        var_r3_23 = (unsigned int *) (NULL);
                    }
                    fn_800D5908((u32) var_r3_23, (u32) &sp1C, 2U);
                }
            }
            break;
        case 0x19A:                                 /* switch 2 */
            sp34 = lbl_8038B69C;
            sp34 = 0xFF;
            var_r3_24 = 0;
            unksp35 = 0x6E;
            unksp36 = 0x32;
            unksp37 = 0xFF;
            sp58 = (u32 *) sp108;
            sp5C = sp10C;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_24 = 1;
            }
            if (var_r3_24 != 0) {
                var_r5_5 = 0;
                sp18 = (s32) sp34;
                if ((sp58 != NULL) && ((u32) *sp58 == sp5C)) {
                    var_r5_5 = 1;
                }
                if (var_r5_5 != 0) {
                    var_r3_25 = sp58;
                } else {
                    var_r3_25 = (unsigned int *) (NULL);
                }
                fn_800D5908((u32) var_r3_25, (u32) &sp18, -1U);
            }
            break;
        case 0x11B:                                 /* switch 2 */
            var_r3_26 = 0;
            spC0 = (u32 *) sp108;
            spC4 = sp10C;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_26 = 1;
            }
            if (var_r3_26 != 0) {
                var_r4_11 = 0;
                if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                    var_r4_11 = 1;
                }
                if (var_r4_11 != 0) {

                }
                fn_800D5B64(lbl_803893F4);
            }
            var_r25 = 0;
            do {
                if (&lbl_80386170 != NULL) {
                    M2C_FIELD(&lbl_80386170, u32 *, 0) = 0U;
                    M2C_FIELD(&lbl_80386170, u32 *, 4) = -1U;
                }
                temp_r23_2 = lbl_80386178;
                if (temp_r23_2 != 0) {
                    temp_r24 = M2C_FIELD(&lbl_802D3FE0, u16 *, 0x540);
                    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret_2 = fn_8003D1D4((u32) &lbl_802B2900, temp_r23_2, -1U, 0x400U);
                    temp_r3_7 = temp_ret_2;
                    var_r27_2 = temp_r3_7;
                    if (var_r27_2 == 0) {
                        var_r27_2 = 0;
                    } else {
                        fn_800D664C(temp_r3_7, lbl_803862B4 + (temp_r24 * 4), temp_r23_2 + 0x58, temp_r23_2 + 0x38, 1U, M2C_BITWISE(f32, temp_ret_2));
                        if ((u8) M2C_FIELD(var_r27_2, u8 *, 0x1D6) == 0) {
                            if (var_r27_2 != 0) {
                                fn_800D65BC(var_r27_2);
                            }
                            var_r27_2 = 0;
                        }
                    }
                    if (var_r27_2 != 0) {
                        if (&lbl_80386170 != NULL) {
                            M2C_FIELD(&lbl_80386170, u32 *, 0) = var_r27_2;
                            if (var_r27_2 != 0) {
                                var_r0_5 = M2C_FIELD(var_r27_2, u32 *, 0);
                            } else {
                                var_r0_5 = -1U;
                            }
                            M2C_FIELD(&lbl_80386170, u32 *, 4) = var_r0_5;
                        }
                        fn_800D56C4(var_r27_2);
                        M2C_FIELD(var_r27_2, u32 *, 0x1AC) = (u32) lbl_80386178;
                        temp_r3_8 = M2C_FIELD(var_r27_2, u32 *, 0x1AC);
                        if (temp_r3_8 != 0) {
                            var_r0_6 = M2C_FIELD(temp_r3_8, M2C_UNK *, 0);
                        } else {
                            var_r0_6 = -1;
                        }
                        M2C_FIELD(var_r27_2, s32 *, 0x1B0) = var_r0_6;
                        fn_800D637C((void *) var_r27_2, NULL);
                        fn_800D631C((void *) var_r27_2, 0, 0);
                        fn_800D624C((void *) var_r27_2, ((s32)0));
                        if ((u32) lbl_8038617C != 0U) {
                            M2C_FIELD(var_r27_2, u8 *, 0x46) = (u8) (M2C_FIELD(var_r27_2, u8 *, 0x46) | 1);
                        }
                        if ((u32) lbl_80386180 != 0U) {
                            fn_800D5B34(var_r27_2, 0U);
                        }
                        fn_800D59A0((void *) var_r27_2, 1, ((s32)0), ((s32)0));
                        M2C_FIELD(var_r27_2, u16 *, 0x44) = (u16) (M2C_FIELD(var_r27_2, u16 *, 0x44) | 0x100);
                    }
                }
                var_r4_12 = 0;
                if (((u32) M2C_FIELD(&lbl_80386170, u32 *, 0) != 0) && ((u32) M2C_FIELD(M2C_FIELD(&lbl_80386170, u32 *, 0), M2C_UNK *, 0) == (u32) M2C_FIELD(&lbl_80386170, u32 *, 4))) {
                    var_r4_12 = 1;
                }
                if (var_r4_12 != 0) {
                    var_r3_27 = M2C_FIELD(&lbl_80386170, u32 *, 0);
                    var_r4_13 = 0;
                    spB8 = (u32 *) var_r3_27;
                    spBC = lbl_80386174;
                    if ((var_r3_27 != 0) && ((u32) M2C_FIELD(var_r3_27, M2C_UNK *, 0) == (u32) lbl_80386174)) {
                        var_r4_13 = 1;
                    }
                    if (var_r4_13 != 0) {
                        var_r5_6 = 0;
                        if ((var_r3_27 != 0) && ((u32) M2C_FIELD(var_r3_27, M2C_UNK *, 0) == spBC)) {
                            var_r5_6 = 1;
                        }
                        if (var_r5_6 != 0) {

                        } else {
                            var_r3_27 = 0;
                        }
                        fn_800D6470((s32) var_r3_27, var_r30 + 0x30);
                    }
                    var_r4_14 = 0;
                    temp_f3_3 = (lbl_803893A0 * (f32) fn_801F9500()) / lbl_803893F8;
                    spB0 = (u32 *) M2C_FIELD(&lbl_80386170, u32 *, 0);
                    spB4 = lbl_80386174;
                    var_f1 = (lbl_803893A0 * (f32) var_r25) + lbl_803893FC + (lbl_8038938C + temp_f3_3);
                    if (((u32) M2C_FIELD(&lbl_80386170, u32 *, 0) != 0) && ((u32) M2C_FIELD(M2C_FIELD(&lbl_80386170, u32 *, 0), M2C_UNK *, 0) == (u32) lbl_80386174)) {
                        var_r4_14 = 1;
                    }
                    if (var_r4_14 != 0) {
                        if (var_f1 < lbl_8038938C) {
                            var_f1 = lbl_8038938C;
                        }
                        var_r5_7 = 0;
                        if (((u32) M2C_FIELD(&lbl_80386170, u32 *, 0) != 0) && ((u32) M2C_FIELD(M2C_FIELD(&lbl_80386170, u32 *, 0), M2C_UNK *, 0) == spB4)) {
                            var_r5_7 = 1;
                        }
                        if (var_r5_7 != 0) {

                        }
                        fn_800D5B80(var_f1);
                    }
                    sp1AC = M2C_FIELD(&lbl_802129C0, f32 *, 0x10E0);
                    sp1B0 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10E4);
                    sp1B4 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10E8);
                    sp1B8 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10EC);
                    sp1BC = M2C_FIELD(&lbl_802129C0, s32 *, 0x10F0);
                    sp1C0 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10F4);
                    temp_f29_2 = (lbl_803893C8 * (f32) (var_r25 * var_r25)) + lbl_80389400;
                    sp1AC = -(temp_f29_2 + (lbl_8038938C + ((lbl_803893BC * (f32) fn_801F9500()) / lbl_803893F8)));
                    var_r4_15 = 0;
                    var_r5_8 = M2C_FIELD(&lbl_80386170, u32 *, 0);
                    sp1B8 = temp_f29_2 + (lbl_8038938C + ((lbl_803893BC * (f32) fn_801F9500()) / lbl_803893F8));
                    if ((var_r5_8 != 0) && ((u32) M2C_FIELD(var_r5_8, M2C_UNK *, 0) == (u32) M2C_FIELD(&lbl_80386170, u32 *, 4))) {
                        var_r4_15 = 1;
                    }
                    if (var_r4_15 != 0) {

                    } else {
                        var_r5_8 = 0;
                    }
                    temp_r23_3 = M2C_FIELD(var_r5_8, u32 *, 0x1D8);
                    fn_800EFBD0(lbl_803893A4, lbl_80389404);
                    fn_800EF1A0(temp_r23_3, 2U, (u32) &sp1AC, 7U, 1U, lbl_80389400, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800EF830(temp_r23_3, lbl_803893D0, lbl_80389408);
                    ((CUnit *)(temp_r23_3))->v5(0xFF,0xFF,0x6E,0xFF);
                }
                var_r25 += 1;
            } while (var_r25 < 3);
            break;
        case 0x49:                                  /* switch 2 */
            sp30 = lbl_8038B69C;
            sp30 = 0xFF;
            var_r3_28 = 0;
            unksp31 = 0x4C;
            unksp32 = 0x7F;
            unksp33 = 0x7F;
            sp50 = (u32 *) sp108;
            sp54 = sp10C;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_28 = 1;
            }
            if (var_r3_28 != 0) {
                var_r5_9 = 0;
                sp14 = (s32) sp30;
                if ((sp50 != NULL) && ((u32) *sp50 == sp54)) {
                    var_r5_9 = 1;
                }
                if (var_r5_9 != 0) {
                    var_r3_29 = sp50;
                } else {
                    var_r3_29 = (unsigned int *) (NULL);
                }
                fn_800D5908((u32) var_r3_29, (u32) &sp14, -1U);
            }
            break;
        case 0xC7:                                  /* switch 2 */
            if (farg0 > lbl_8038940C) {
                var_r3_30 = 0;
                spA8 = (u32 *) sp108;
                spAC = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_30 = 1;
                }
                if (var_r3_30 != 0) {
                    var_r4_16 = 0;
                    if ((spA8 != NULL) && ((u32) *spA8 == spAC)) {
                        var_r4_16 = 1;
                    }
                    if (var_r4_16 != 0) {
                        var_r3_31 = spA8;
                    } else {
                        var_r3_31 = (unsigned int *) (NULL);
                    }
                    fn_800D624C(var_r3_31, (s32) var_r4_16);
                }
                var_r3_32 = 0;
                spA0 = (u32 *) sp108;
                spA4 = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_32 = 1;
                }
                if (var_r3_32 != 0) {
                    var_r4_17 = 0;
                    if ((spA0 != NULL) && ((u32) *spA0 == spA4)) {
                        var_r4_17 = 1;
                    }
                    if (var_r4_17 != 0) {
                        var_r3_33 = spA0;
                    } else {
                        var_r3_33 = (unsigned int *) (NULL);
                    }
                    M2C_FIELD(var_r3_33, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_33, u16 *, 0x44) & 0xFFFFFFF7);
                }
            }
            var_r3_34 = 0;
            sp98 = (u32 *) sp108;
            sp9C = sp10C;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_34 = 1;
            }
            if (var_r3_34 != 0) {
                var_r4_18 = 0;
                if ((sp98 != NULL) && ((u32) *sp98 == sp9C)) {
                    var_r4_18 = 1;
                }
                if (var_r4_18 != 0) {

                }
                fn_800D5B5C(lbl_80389414);
            }
            break;
        case 0x1B1:                                 /* switch 2 */
            var_r3_35 = 0;
            sp90 = (u32 *) sp108;
            sp94 = sp10C;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_35 = 1;
            }
            if (var_r3_35 != 0) {
                var_r4_19 = 0;
                if ((sp90 != NULL) && ((u32) *sp90 == sp94)) {
                    var_r4_19 = 1;
                }
                if (var_r4_19 != 0) {
                    var_r3_36 = sp90;
                } else {
                    var_r3_36 = (unsigned int *) (NULL);
                }
                if ((u16) **M2C_FIELD(var_r3_36, u16 ***, 0x38) == 0x2A5) {
                    var_r4_20 = 0;
                    if ((sp90 != NULL) && ((u32) *sp90 == sp94)) {
                        var_r4_20 = 1;
                    }
                    if (var_r4_20 != 0) {
                        var_r3_37 = sp90;
                    } else {
                        var_r3_37 = (unsigned int *) (NULL);
                    }
                    if ((s32) M2C_FIELD(var_r3_37, u8 *, 0x1D6) > 0) {
                        var_r4_21 = 0;
                        if ((sp90 != NULL) && ((u32) *sp90 == sp94)) {
                            var_r4_21 = 1;
                        }
                        if (var_r4_21 != 0) {
                            var_r3_38 = sp90;
                        } else {
                            var_r3_38 = (unsigned int *) (NULL);
                        }
                        fn_800D8FC8(M2C_FIELD(var_r3_38, void **, 0x1D8), 0x15AB, (s32) sp108);
                    }
                }
            }
            break;
        case 0x28A:                                 /* switch 2 */
            sp164 = lbl_8038938C;
            sp168 = lbl_80389418;
            sp16C = lbl_8038938C;
            fn_80089D18((u32) &sp158, (u32) &sp164, lbl_8038938C, ((s32)0), ((s32)0), ((s32)0));
            var_r3_39 = 0;
            temp_f5 = (f32) ((f64) sp158 * lbl_80389420);
            temp_f2_2 = (f32) ((f64) sp15C * lbl_80389420);
            temp_f0_2 = temp_f5 * lbl_803893C0;
            sp158 = temp_f5;
            sp15C = temp_f2_2;
            temp_f2_3 = temp_f2_2 * lbl_803893C0;
            sp110 = temp_f0_2;
            temp_f5_2 = (f32) ((f64) sp160 * lbl_80389420);
            sp114 = temp_f2_3;
            temp_f2_4 = (f32) temp_f0_2 * lbl_803893A4;
            temp_f7_2 = temp_f5_2 * lbl_803893C0;
            sp160 = temp_f5_2;
            temp_f5_3 = (f32) temp_f2_3 * lbl_803893A4;
            sp11C = temp_f2_4;
            sp118 = temp_f7_2;
            temp_f2_5 = (f32) temp_f2_4 * lbl_80389428;
            temp_f4_2 = (f32) temp_f7_2 * lbl_803893A4;
            sp120 = temp_f5_3;
            temp_f1_4 = (f32) temp_f5_3 * lbl_80389428;
            sp128 = temp_f2_5;
            sp12C = temp_f1_4;
            sp124 = temp_f4_2;
            sp130 = (f32) temp_f4_2 * lbl_80389428;
            sp14C = sp128;
            sp150 = sp12C;
            sp154 = sp130;
            sp88 = (u32 *) sp108;
            sp8C = sp10C;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_39 = 1;
            }
            if (var_r3_39 != 0) {
                var_r4_22 = 0;
                if ((sp88 != NULL) && ((u32) *sp88 == sp8C)) {
                    var_r4_22 = 1;
                }
                if (var_r4_22 != 0) {
                    var_r3_40 = sp88;
                } else {
                    var_r3_40 = (unsigned int *) (NULL);
                }
                fn_800D5BC8((u32) var_r3_40, (u32) &sp14C, 1U, 0U, temp_f1_4, temp_f2_5, lbl_80389428, temp_f4_2);
            }
            break;
        case 0x14F:                                 /* switch 2 */
            if ((u16) M2C_FIELD(temp_r29, u16 *, 4) == 0x2711) {
                var_r3_41 = 0;
                sp140 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10F8);
                sp144 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10FC);
                sp148 = M2C_FIELD(&lbl_802129C0, s32 *, 0x1100);
                sp80 = (u32 *) sp108;
                sp84 = sp10C;
                if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                    var_r3_41 = 1;
                }
                if (var_r3_41 != 0) {
                    var_r4_23 = 0;
                    if ((sp80 != NULL) && ((u32) *sp80 == sp84)) {
                        var_r4_23 = 1;
                    }
                    if (var_r4_23 != 0) {
                        var_r3_42 = sp80;
                    } else {
                        var_r3_42 = (unsigned int *) (NULL);
                    }
                    fn_800D5D08((u32) var_r3_42, (u32) &sp140, 1U, 1U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
            }
            break;
        default:                                    /* switch 2 */
            var_r3_43 = 0;
            sp2C = lbl_8038B69C;
            sp2C = 0xFF;
            unksp2D = 0xFF;
            unksp2E = 0xFF;
            unksp2F = lbl_803854F0;
            sp48 = (u32 *) sp108;
            sp4C = sp10C;
            if ((sp108 != 0) && ((u32) *sp108 == sp10C)) {
                var_r3_43 = 1;
            }
            if (var_r3_43 != 0) {
                var_r5_10 = 0;
                sp10 = (s32) sp2C;
                if ((sp48 != NULL) && ((u32) *sp48 == sp4C)) {
                    var_r5_10 = 1;
                }
                if (var_r5_10 != 0) {
                    var_r3_44 = sp48;
                } else {
                    var_r3_44 = (unsigned int *) (NULL);
                }
                fn_800D5908((u32) var_r3_44, (u32) &sp10, -1U);
            }
            break;
        }
    }
    lbl_80386180 = 0U;
    lbl_8038617C = 0U;
    M2C_FIELD(arg0, u32 *, 0) = (unsigned int) (sp108);
    M2C_FIELD(arg0, u32 *, 4) = sp10C;
    return (unsigned int) (sp108);
}
