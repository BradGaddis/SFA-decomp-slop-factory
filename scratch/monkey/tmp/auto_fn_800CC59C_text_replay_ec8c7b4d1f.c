#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80212980;
__declspec(section ".data") extern M2C_UNK lbl_802129C0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern f32 lbl_802D270C;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern u8 lbl_803854F0;
extern M2C_UNK lbl_80386170;
extern u32 lbl_80386174;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern s32 lbl_803862B4;
extern const f32 lbl_8038938C;
extern const f32 lbl_80389394;
extern const f32 lbl_803893A0;
extern const f32 lbl_803893A4;
extern const f32 lbl_803893BC;
extern const f32 lbl_803893C0;
extern const f32 lbl_803893C8;
extern const f32 lbl_803893D0;
extern f32 lbl_803893D4;
extern f64 lbl_803893E0;
extern f32 lbl_803893E8;
extern const f32 lbl_803893EC;
extern const f32 lbl_803893F0;
extern f32 lbl_803893F8;
extern f32 lbl_803893FC;
extern f32 lbl_80389400;
extern const f32 lbl_80389408;
extern const f32 lbl_8038940C;
extern const f32 lbl_80389418;
extern f64 lbl_80389420;
extern const f32 lbl_80389428;
extern s32 lbl_8038B69C;

extern void *memcpy(...);
u32 fn_800CC59C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1) {
    u8 sp_frame[1840] __attribute__((aligned(16)));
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
#define arg_sp48 (*(u32 *)(sp_frame + 0x28))
#define arg_sp4C (*(u32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(u32 *)(sp_frame + 0x30))
#define arg_sp54 (*(u32 *)(sp_frame + 0x34))
#define arg_sp58 (*(u32 *)(sp_frame + 0x38))
#define arg_sp5C (*(u32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(u32 *)(sp_frame + 0x40))
#define arg_sp64 (*(u32 *)(sp_frame + 0x44))
#define arg_sp68 (*(u32 *)(sp_frame + 0x48))
#define arg_sp6C (*(u32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(u32 *)(sp_frame + 0x50))
#define arg_sp74 (*(u32 *)(sp_frame + 0x54))
#define arg_sp78 (*(u32 *)(sp_frame + 0x58))
#define arg_sp7C (*(u32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(u32 *)(sp_frame + 0x60))
#define arg_sp84 (*(u32 *)(sp_frame + 0x64))
#define arg_sp88 (*(u32 *)(sp_frame + 0x68))
#define arg_sp8C (*(u32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(u32 *)(sp_frame + 0x70))
#define arg_sp94 (*(u32 *)(sp_frame + 0x74))
#define arg_sp98 (*(u32 *)(sp_frame + 0x78))
#define arg_sp9C (*(u32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(u32 *)(sp_frame + 0x80))
#define arg_spA4 (*(u32 *)(sp_frame + 0x84))
#define arg_spA8 (*(u32 *)(sp_frame + 0x88))
#define arg_spAC (*(u32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(s32 *)(sp_frame + 0x90))
#define arg_spB4 (*(u32 *)(sp_frame + 0x94))
#define arg_spB8 (*(s32 *)(sp_frame + 0x98))
#define arg_spBC (*(u32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(u32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(u32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(u32 *)(sp_frame + 0xA8))
#define arg_spCC (*(u32 *)(sp_frame + 0xAC))
#define arg_spD0 (*(u32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(u32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(u32 *)(sp_frame + 0xB8))
#define arg_spDC (*(u32 *)(sp_frame + 0xBC))
#define arg_spE0 (*(u32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(u32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(u32 *)(sp_frame + 0xC8))
#define arg_spEC (*(u32 *)(sp_frame + 0xCC))
#define arg_spF0 (*(u32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(u32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(u32 *)(sp_frame + 0xD8))
#define arg_spFC (*(u32 *)(sp_frame + 0xDC))
#define arg_sp100 (*(u32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(u32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(u32 *)(sp_frame + 0xE8))
#define arg_sp10C (*(u32 *)(sp_frame + 0xEC))
#define arg_sp110 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp11C (*(f32 *)(sp_frame + 0xFC))
#define arg_sp120 (*(f32 *)(sp_frame + 0x100))
#define arg_sp124 (*(f32 *)(sp_frame + 0x104))
#define arg_sp128 (*(f32 *)(sp_frame + 0x108))
#define arg_sp12C (*(f32 *)(sp_frame + 0x10C))
#define arg_sp130 (*(f32 *)(sp_frame + 0x110))
#define arg_sp134 (*(f32 *)(sp_frame + 0x114))
#define arg_sp138 (*(f32 *)(sp_frame + 0x118))
#define arg_sp13C (*(f32 *)(sp_frame + 0x11C))
#define arg_sp140 (*(s32 *)(sp_frame + 0x120))
#define arg_sp144 (*(s32 *)(sp_frame + 0x124))
#define arg_sp148 (*(s32 *)(sp_frame + 0x128))
#define arg_sp14C (*(f32 *)(sp_frame + 0x12C))
#define arg_sp150 (*(s32 *)(sp_frame + 0x130))
#define arg_sp154 (*(s32 *)(sp_frame + 0x134))
#define arg_sp158 (*(f32 *)(sp_frame + 0x138))
#define arg_sp15C (*(f32 *)(sp_frame + 0x13C))
#define arg_sp160 (*(f32 *)(sp_frame + 0x140))
#define arg_sp164 (*(f32 *)(sp_frame + 0x144))
#define arg_sp168 (*(f32 *)(sp_frame + 0x148))
#define arg_sp16C (*(f32 *)(sp_frame + 0x14C))
#define arg_sp170 (*(M2C_UNK *)(sp_frame + 0x150))
#define arg_sp180 (*(f32 *)(sp_frame + 0x160))
#define arg_sp184 (*(f32 *)(sp_frame + 0x164))
#define arg_sp188 (*(f32 *)(sp_frame + 0x168))
#define arg_sp190 (*(f32 *)(sp_frame + 0x170))
#define arg_sp194 (*(f32 *)(sp_frame + 0x174))
#define arg_sp198 (*(f32 *)(sp_frame + 0x178))
#define arg_sp1A0 (*(f32 *)(sp_frame + 0x180))
#define arg_sp1A4 (*(f32 *)(sp_frame + 0x184))
#define arg_sp1A8 (*(f32 *)(sp_frame + 0x188))
#define arg_sp1AC (*(f32 *)(sp_frame + 0x18C))
#define arg_sp1B0 (*(s32 *)(sp_frame + 0x190))
#define arg_sp1B4 (*(s32 *)(sp_frame + 0x194))
#define arg_sp1B8 (*(f32 *)(sp_frame + 0x198))
#define arg_sp1BC (*(s32 *)(sp_frame + 0x19C))
#define arg_sp1C0 (*(s32 *)(sp_frame + 0x1A0))
#define arg_sp1C4 (*(f32 *)(sp_frame + 0x1A4))
#define arg_sp1C8 (*(s32 *)(sp_frame + 0x1A8))
#define arg_sp1CC (*(s32 *)(sp_frame + 0x1AC))
#define arg_sp1D0 (*(s32 *)(sp_frame + 0x1B0))
#define arg_sp1D4 (*(s32 *)(sp_frame + 0x1B4))
#define arg_sp1D8 (*(s32 *)(sp_frame + 0x1B8))
#define arg_sp1DC (*(s32 *)(sp_frame + 0x1BC))
#define arg_sp1E0 (*(s32 *)(sp_frame + 0x1C0))
#define arg_sp1E4 (*(s32 *)(sp_frame + 0x1C4))
#define arg_sp1E8 (*(s32 *)(sp_frame + 0x1C8))
#define arg_sp1EC (*(s32 *)(sp_frame + 0x1CC))
#define arg_sp1F0 (*(s32 *)(sp_frame + 0x1D0))
#define arg_sp1F4 (*(f32 *)(sp_frame + 0x1D4))
#define arg_sp1F8 (*(f32 *)(sp_frame + 0x1D8))
#define arg_sp1FC (*(f32 *)(sp_frame + 0x1DC))
#define arg_sp200 (*(f32 *)(sp_frame + 0x1E0))
#define arg_sp204 (*(f32 *)(sp_frame + 0x1E4))
#define arg_sp208 (*(f32 *)(sp_frame + 0x1E8))
#define arg_sp20C (*(f32 *)(sp_frame + 0x1EC))
#define arg_sp210 (*(f32 *)(sp_frame + 0x1F0))
#define arg_sp214 (*(f32 *)(sp_frame + 0x1F4))
#define arg_sp218 (*(f32 *)(sp_frame + 0x1F8))
#define arg_sp21C (*(f32 *)(sp_frame + 0x1FC))
#define arg_sp220 (*(f32 *)(sp_frame + 0x200))
#define arg_sp224 (*(M2C_UNK *)(sp_frame + 0x204))

    f32 *var_r6;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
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
    f32 var_f5;
    f64 var_f0;
    s16 temp_r0_2;
    s32 *temp_r23_2;
    s32 *temp_r26;
    s32 *temp_r3;
    s32 *temp_r3_3;
    s32 *temp_r3_6;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r0_6;
    s32 var_r25;
    s8 temp_r26_2;
    u16 temp_r23;
    u16 temp_r24;
    u32 temp_r3_2;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0_3;
    u32 var_r0_5;
    u32 var_r27;
    u32 var_r27_2;
    u32 var_r30;
    u32 var_r3_11;
    u32 var_r3_13;
    u32 var_r3_15;
    u32 var_r3_17;
    u32 var_r3_19;
    u32 var_r3_21;
    u32 var_r3_23;
    u32 var_r3_25;
    u32 var_r3_27;
    u32 var_r3_29;
    u32 var_r3_30;
    u32 var_r3_31;
    u32 var_r3_33;
    u32 var_r3_35;
    u32 var_r3_37;
    u32 var_r3_39;
    u32 var_r3_3;
    u32 var_r3_41;
    u32 var_r3_42;
    u32 var_r3_43;
    u32 var_r3_45;
    u32 var_r3_47;
    u32 var_r3_49;
    u32 var_r3_5;
    u32 var_r3_7;
    u32 var_r3_9;
    u32 var_r4;
    u32 var_r5_8;
    u8 temp_r0;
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
    u8 var_r3_32;
    u8 var_r3_34;
    u8 var_r3_36;
    u8 var_r3_38;
    u8 var_r3_40;
    u8 var_r3_44;
    u8 var_r3_46;
    u8 var_r3_48;
    u8 var_r3_4;
    u8 var_r3_6;
    u8 var_r3_8;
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
    void **temp_r23_3;
    u8 *temp_r29;

    var_r30 = arg4;
    lbl_8038617C = 1U;
    lbl_80386180 = (u32) (u8) (arg5 == 0);
    M2C_STRUCT_COPY((s32) &arg_sp220 + 4, (s32) ((u8 *)&lbl_802129C0 + 0xBDC) + 4, 0x4E8);
    temp_r29 = (unsigned char *) (&arg_sp224 + (arg3 * 8));
    if (var_r30 == 0) {
        var_r30 = (u32) &lbl_80212980;
    }
    arg_sp1A0 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10C8);
    arg_sp1A4 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10CC);
    arg_sp1A8 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10D0);
    arg_sp108 = 0U;
    arg_sp1A0 = M2C_FIELD(var_r30, f32 *, 0x30);
    arg_sp1A4 = M2C_FIELD(var_r30, f32 *, 0x34);
    arg_sp1A8 = M2C_FIELD(var_r30, f32 *, 0x38);
    arg_sp190 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10D4);
    arg_sp194 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10D8);
    arg_sp198 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10DC);
    arg_sp190 = M2C_FIELD(var_r30, f32 *, 0x20);
    arg_sp194 = M2C_FIELD(var_r30, f32 *, 0x24);
    arg_sp198 = M2C_FIELD(var_r30, f32 *, 0x28);
    temp_r0 = M2C_FIELD(temp_r29, u8 *, 2);
    arg_sp10C = -1U;
    switch ((s32) temp_r0) {                        /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_f29 = (f32) M2C_FIELD(temp_r29, u16 *, 4) / lbl_80389394;
        if (arg1 != 0) {
            M2C_FIELD(arg1, s32 **, 0) = NULL;
            temp_r3 = M2C_FIELD(arg1, s32 **, 0);
            if (temp_r3 != NULL) {
                var_r0 = *temp_r3;
            } else {
                var_r0 = -1;
            }
            M2C_FIELD(arg1, s32 *, 4) = var_r0;
        }
        temp_r26 = lbl_80386178;
        if (temp_r26 == NULL) {
            var_r27 = 0;
            var_r4 = -1U;
        } else {
            temp_r23 = *((u8 *)&lbl_802D3FE0 + (M2C_FIELD(temp_r29, s16 *, 0) * 2));
            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r26, -1, 0x400);
            temp_r3_2 = temp_ret;
            var_r27 = temp_r3_2;
            if (var_r27 == 0) {
                var_r27 = 0;
            } else {
                fn_800D664C(temp_r3_2, lbl_803862B4 + (temp_r23 * 4), (u32) (temp_r26 + 0x58), (u32) (temp_r26 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret)));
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
                    var_r0_3 = (u32) lbl_80386178;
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
                    fn_800D5B34((void *) var_r27, 0);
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
        arg_sp108 = var_r27;
        var_r3 = 0;
        arg_sp10C = var_r4;
        if ((var_r27 != 0) && ((u32) M2C_FIELD(var_r27, M2C_UNK *, 0) == var_r4)) {
            var_r3 = 1;
        }
        if (var_r3 != 0) {
            var_r3_2 = 0;
            arg_sp100 = arg_sp108;
            arg_sp104 = arg_sp10C;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_2 = 1;
            }
            if (var_r3_2 != 0) {
                var_r4_2 = 0;
                if ((arg_sp100 != 0) && ((u32) M2C_FIELD(arg_sp100, M2C_UNK *, 0) == arg_sp104)) {
                    var_r4_2 = 1;
                }
                if (var_r4_2 != 0) {
                    var_r3_3 = arg_sp100;
                } else {
                    var_r3_3 = 0;
                }
                fn_800D59A0((void *) var_r3_3, 0, (s32) arg_sp108, ((s32)0));
            }
            if (arg2 == 0) {
                var_r3_4 = 0;
                arg_spF8 = arg_sp108;
                arg_spFC = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_4 = 1;
                }
                if (var_r3_4 != 0) {
                    if (var_r30 != 0) {
                        var_r6 = &arg_sp1F4;
                        arg_sp1F4 = M2C_FIELD(var_r30, f32 *, 0);
                        arg_sp1F8 = M2C_FIELD(var_r30, f32 *, 4);
                        arg_sp1FC = M2C_FIELD(var_r30, f32 *, 8);
                        arg_sp200 = M2C_FIELD(var_r30, f32 *, 0x10);
                        arg_sp204 = M2C_FIELD(var_r30, f32 *, 0x14);
                        arg_sp208 = M2C_FIELD(var_r30, f32 *, 0x18);
                        arg_sp20C = M2C_FIELD(var_r30, f32 *, 0x20);
                        arg_sp210 = M2C_FIELD(var_r30, f32 *, 0x24);
                        arg_sp214 = M2C_FIELD(var_r30, f32 *, 0x28);
                        arg_sp218 = M2C_FIELD(var_r30, f32 *, 0x30);
                        arg_sp21C = M2C_FIELD(var_r30, f32 *, 0x34);
                        arg_sp220 = M2C_FIELD(var_r30, f32 *, 0x38);
                    } else {
                        var_r6 = &lbl_802D270C;
                    }
                    var_r4_3 = 0;
                    arg_sp1C4 = M2C_FIELD(var_r6, f32 *, 0);
                    arg_sp1C8 = M2C_FIELD(var_r6, s32 *, 4);
                    arg_sp1CC = M2C_FIELD(var_r6, s32 *, 8);
                    arg_sp1D0 = M2C_FIELD(var_r6, s32 *, 0xC);
                    arg_sp1D4 = M2C_FIELD(var_r6, s32 *, 0x10);
                    arg_sp1D8 = M2C_FIELD(var_r6, s32 *, 0x14);
                    arg_sp1DC = M2C_FIELD(var_r6, s32 *, 0x18);
                    arg_sp1E0 = M2C_FIELD(var_r6, s32 *, 0x1C);
                    arg_sp1E4 = M2C_FIELD(var_r6, s32 *, 0x20);
                    arg_sp1E8 = M2C_FIELD(var_r6, s32 *, 0x24);
                    arg_sp1EC = M2C_FIELD(var_r6, s32 *, 0x28);
                    arg_sp1F0 = M2C_FIELD(var_r6, s32 *, 0x2C);
                    if ((arg_spF8 != 0) && ((u32) M2C_FIELD(arg_spF8, M2C_UNK *, 0) == arg_spFC)) {
                        var_r4_3 = 1;
                    }
                    if (var_r4_3 != 0) {
                        var_r3_5 = arg_spF8;
                    } else {
                        var_r3_5 = 0;
                    }
                    fn_800D63C8((void *) var_r3_5, &arg_sp1C4);
                }
            } else {
                var_r3_6 = 0;
                arg_spF0 = arg_sp108;
                arg_spF4 = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_6 = 1;
                }
                if (var_r3_6 != 0) {
                    var_r4_4 = 0;
                    if ((arg_spF0 != 0) && ((u32) M2C_FIELD(arg_spF0, M2C_UNK *, 0) == arg_spF4)) {
                        var_r4_4 = 1;
                    }
                    if (var_r4_4 != 0) {
                        var_r3_7 = arg_spF0;
                    } else {
                        var_r3_7 = 0;
                    }
                    fn_800D6560((void *) var_r3_7, (void *) var_r30);
                }
            }
            if (farg1 > lbl_8038938C) {
                var_r3_8 = 0;
                arg_spE8 = arg_sp108;
                arg_spEC = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_8 = 1;
                }
                if (var_r3_8 != 0) {
                    var_r4_5 = 0;
                    if ((arg_spE8 != 0) && ((u32) M2C_FIELD(arg_spE8, M2C_UNK *, 0) == arg_spEC)) {
                        var_r4_5 = 1;
                    }
                    if (var_r4_5 != 0) {
                        var_r3_9 = arg_spE8;
                    } else {
                        var_r3_9 = 0;
                    }
                    fn_800D5B6C((void *) var_r3_9, (s32) var_r4_5);
                }
            } else if ((u8) M2C_FIELD(temp_r29, u8 *, 6) != 0) {
                var_r3_10 = 0;
                arg_spE0 = arg_sp108;
                arg_spE4 = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_10 = 1;
                }
                if (var_r3_10 != 0) {
                    var_r4_6 = 0;
                    if ((arg_spE0 != 0) && ((u32) M2C_FIELD(arg_spE0, M2C_UNK *, 0) == arg_spE4)) {
                        var_r4_6 = 1;
                    }
                    if (var_r4_6 != 0) {
                        var_r3_11 = arg_spE0;
                    } else {
                        var_r3_11 = 0;
                    }
                    fn_800D5B6C((void *) var_r3_11, (s32) var_r4_6);
                }
            }
            if ((u8) M2C_FIELD(temp_r29, u8 *, 7) != 0) {
                var_r3_12 = 0;
                arg_spD8 = arg_sp108;
                arg_spDC = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_12 = 1;
                }
                if (var_r3_12 != 0) {
                    var_r4_7 = 0;
                    if ((arg_spD8 != 0) && ((u32) M2C_FIELD(arg_spD8, M2C_UNK *, 0) == arg_spDC)) {
                        var_r4_7 = 1;
                    }
                    if (var_r4_7 != 0) {
                        var_r3_13 = arg_spD8;
                    } else {
                        var_r3_13 = 0;
                    }
                    fn_800D5810((void *) var_r3_13, -1, (s32) arg_sp108);
                }
            }
            var_r3_14 = 0;
            arg_spD0 = arg_sp108;
            arg_spD4 = arg_sp10C;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_14 = 1;
            }
            if (var_r3_14 != 0) {
                var_r4_8 = 0;
                if ((arg_spD0 != 0) && ((u32) M2C_FIELD(arg_spD0, M2C_UNK *, 0) == arg_spD4)) {
                    var_r4_8 = 1;
                }
                if (var_r4_8 != 0) {
                    var_r3_15 = arg_spD0;
                } else {
                    var_r3_15 = 0;
                }
                M2C_FIELD(var_r3_15, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_15, u16 *, 0x44) | 8);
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
        fn_800CDEF4(arg2, (u32) M2C_FIELD(temp_r29, s16 *, 0), (u32) M2C_FIELD(temp_r29, u8 *, 3), (u32) &arg_sp1A0, (u32) &arg_sp190, 0U, lbl_803893D4, farg1, ((s32)0), ((s32)0), ((s32)0));
        break;
    case 4:                                         /* switch 1 */
        fn_800CAA44((u32) &arg_sp1A0, lbl_803893D4);
        break;
    }
    var_r4_9 = 0;
    if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
        var_r4_9 = 1;
    }
    if (var_r4_9 != 0) {
        temp_r0_2 = M2C_FIELD(temp_r29, s16 *, 0);
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0x19C:                                 /* switch 2 */
            fn_800B0F14(&arg_sp180, &arg_sp170, NULL);
            temp_f3 = arg_sp184 - M2C_FIELD(var_r30, f32 *, 0x34);
            temp_f1 = arg_sp180 - M2C_FIELD(var_r30, f32 *, 0x30);
            temp_f6 = (f32) temp_f3;
            temp_f4 = arg_sp188 - M2C_FIELD(var_r30, f32 *, 0x38);
            var_f5 = lbl_8038938C;
            temp_f7 = (f32) temp_f1;
            arg_sp134 = temp_f1;
            temp_f2 = (f32) temp_f4;
            arg_sp138 = temp_f3;
            arg_sp13C = temp_f4;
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
            var_r3_16 = 0;
            arg_spC8 = arg_sp108;
            arg_spCC = arg_sp10C;
            temp_r26_2 = (s8) var_f0_2;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_16 = 1;
            }
            if (var_r3_16 != 0) {
                var_r4_10 = 0;
                if ((arg_spC8 != 0) && ((u32) M2C_FIELD(arg_spC8, M2C_UNK *, 0) == arg_spCC)) {
                    var_r4_10 = 1;
                }
                if (var_r4_10 != 0) {
                    var_r3_17 = arg_spC8;
                } else {
                    var_r3_17 = 0;
                }
                fn_800D59A0((void *) var_r3_17, 0, (s32) arg_sp108, ((s32)0));
            }
            if ((s32) (M2C_FIELD(temp_r29, u16 *, 4) % 10) == 1) {
                arg_sp44 = lbl_8038B69C;
                arg_sp44 = 0xFF;
                var_r3_18 = 0;
                arg_sp44 = 0x73;
                arg_sp44 = 0x5A;
                arg_sp44 = (((u32) temp_r26_2 >> 1U) & 0x7F) + 0x80;
                arg_sp78 = arg_sp108;
                arg_sp7C = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_18 = 1;
                }
                if (var_r3_18 != 0) {
                    var_r5 = 0;
                    arg_sp28 = arg_sp44;
                    if ((arg_sp78 != 0) && ((u32) M2C_FIELD(arg_sp78, M2C_UNK *, 0) == arg_sp7C)) {
                        var_r5 = 1;
                    }
                    if (var_r5 != 0) {
                        var_r3_19 = arg_sp78;
                    } else {
                        var_r3_19 = 0;
                    }
                    fn_800D5908(var_r3_19, (u32) &arg_sp28, -1U);
                }
                arg_sp40 = lbl_8038B69C;
                arg_sp40 = 0xFF;
                var_r3_20 = 0;
                arg_sp40 = 0x73;
                arg_sp40 = 0x5A;
                arg_sp40 = temp_r26_2;
                arg_sp70 = arg_sp108;
                arg_sp74 = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_20 = 1;
                }
                if (var_r3_20 != 0) {
                    var_r5_2 = 0;
                    arg_sp24 = arg_sp40;
                    if ((arg_sp70 != 0) && ((u32) M2C_FIELD(arg_sp70, M2C_UNK *, 0) == arg_sp74)) {
                        var_r5_2 = 1;
                    }
                    if (var_r5_2 != 0) {
                        var_r3_21 = arg_sp70;
                    } else {
                        var_r3_21 = 0;
                    }
                    fn_800D5908(var_r3_21, (u32) &arg_sp24, 2U);
                }
            } else {
                arg_sp3C = lbl_8038B69C;
                arg_sp3C = 0x78;
                arg_sp3C = 0x78;
                var_r3_22 = 0;
                arg_sp3C = 0xFF;
                arg_sp3C = (((u32) temp_r26_2 >> 1U) & 0x7F) + 0x80;
                arg_sp68 = arg_sp108;
                arg_sp6C = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_22 = 1;
                }
                if (var_r3_22 != 0) {
                    var_r5_3 = 0;
                    arg_sp20 = arg_sp3C;
                    if ((arg_sp68 != 0) && ((u32) M2C_FIELD(arg_sp68, M2C_UNK *, 0) == arg_sp6C)) {
                        var_r5_3 = 1;
                    }
                    if (var_r5_3 != 0) {
                        var_r3_23 = arg_sp68;
                    } else {
                        var_r3_23 = 0;
                    }
                    fn_800D5908(var_r3_23, (u32) &arg_sp20, -1U);
                }
                arg_sp38 = lbl_8038B69C;
                var_r3_24 = 0;
                arg_sp38 = 0x78;
                arg_sp38 = 0x78;
                arg_sp38 = 0xFF;
                arg_sp38 = temp_r26_2;
                arg_sp60 = arg_sp108;
                arg_sp64 = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_24 = 1;
                }
                if (var_r3_24 != 0) {
                    var_r5_4 = 0;
                    arg_sp1C = arg_sp38;
                    if ((arg_sp60 != 0) && ((u32) M2C_FIELD(arg_sp60, M2C_UNK *, 0) == arg_sp64)) {
                        var_r5_4 = 1;
                    }
                    if (var_r5_4 != 0) {
                        var_r3_25 = arg_sp60;
                    } else {
                        var_r3_25 = 0;
                    }
                    fn_800D5908(var_r3_25, (u32) &arg_sp1C, 2U);
                }
            }
            break;
        case 0x19A:                                 /* switch 2 */
            arg_sp34 = lbl_8038B69C;
            arg_sp34 = 0xFF;
            var_r3_26 = 0;
            arg_sp34 = 0x6E;
            arg_sp34 = 0x32;
            arg_sp34 = 0xFF;
            arg_sp58 = arg_sp108;
            arg_sp5C = arg_sp10C;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_26 = 1;
            }
            if (var_r3_26 != 0) {
                var_r5_5 = 0;
                arg_sp18 = arg_sp34;
                if ((arg_sp58 != 0) && ((u32) M2C_FIELD(arg_sp58, M2C_UNK *, 0) == arg_sp5C)) {
                    var_r5_5 = 1;
                }
                if (var_r5_5 != 0) {
                    var_r3_27 = arg_sp58;
                } else {
                    var_r3_27 = 0;
                }
                fn_800D5908(var_r3_27, (u32) &arg_sp18, -1U);
            }
            break;
        case 0x11B:                                 /* switch 2 */
            var_r3_28 = 0;
            arg_spC0 = arg_sp108;
            arg_spC4 = arg_sp10C;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_28 = 1;
            }
            if (var_r3_28 != 0) {
                var_r4_11 = 0;
                if ((arg_spC0 != 0) && ((u32) M2C_FIELD(arg_spC0, M2C_UNK *, 0) == arg_spC4)) {
                    var_r4_11 = 1;
                }
                if (var_r4_11 != 0) {
                    var_r3_29 = arg_spC0;
                } else {
                    var_r3_29 = 0;
                }
                fn_800D5B64((void *) var_r3_29, (s32) var_r4_11);
            }
            var_r25 = 0;
            do {
                if (&lbl_80386170 != NULL) {
                    M2C_FIELD(&lbl_80386170, u32 *, 0) = 0U;
                    M2C_FIELD(&lbl_80386170, u32 *, 4) = -1U;
                }
                temp_r23_2 = lbl_80386178;
                if (temp_r23_2 != NULL) {
                    temp_r24 = M2C_FIELD(&lbl_802D3FE0, u16 *, 0x540);
                    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r23_2, -1, 0x400);
                    temp_r3_5 = temp_ret_2;
                    var_r27_2 = temp_r3_5;
                    if (var_r27_2 == 0) {
                        var_r27_2 = 0;
                    } else {
                        fn_800D664C(temp_r3_5, lbl_803862B4 + (temp_r24 * 4), (u32) (temp_r23_2 + 0x58), (u32) (temp_r23_2 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret_2)));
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
                        M2C_FIELD(var_r27_2, s32 **, 0x1AC) = (s32 *) lbl_80386178;
                        temp_r3_6 = M2C_FIELD(var_r27_2, s32 **, 0x1AC);
                        if (temp_r3_6 != NULL) {
                            var_r0_6 = *temp_r3_6;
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
                            fn_800D5B34((void *) var_r27_2, 0);
                        }
                        fn_800D59A0((void *) var_r27_2, 1, ((s32)0), ((s32)0));
                        M2C_FIELD(var_r27_2, u16 *, 0x44) = (u16) (M2C_FIELD(var_r27_2, u16 *, 0x44) | 0x100);
                    }
                }
                var_r4_12 = 0;
                if (((u32) M2C_FIELD(&lbl_80386170, u8 ***, 0) != 0) && ((u32) M2C_FIELD(M2C_FIELD(&lbl_80386170, u32 *, 0), M2C_UNK *, 0) == (u32) M2C_FIELD(&lbl_80386170, u32 *, 4))) {
                    var_r4_12 = 1;
                }
                if (var_r4_12 != 0) {
                    var_r3_30 = M2C_FIELD(&lbl_80386170, u32 *, 0);
                    var_r4_13 = 0;
                    arg_spB8 = var_r3_30;
                    arg_spBC = lbl_80386174;
                    if ((var_r3_30 != 0) && ((u32) M2C_FIELD(var_r3_30, M2C_UNK *, 0) == (u32) lbl_80386174)) {
                        var_r4_13 = 1;
                    }
                    if (var_r4_13 != 0) {
                        var_r5_6 = 0;
                        if ((var_r3_30 != 0) && ((u32) M2C_FIELD(var_r3_30, M2C_UNK *, 0) == arg_spBC)) {
                            var_r5_6 = 1;
                        }
                        if (var_r5_6 != 0) {

                        } else {
                            var_r3_30 = 0;
                        }
                        fn_800D6470((s32) var_r3_30, var_r30 + 0x30);
                    }
                    var_r3_31 = M2C_FIELD(&lbl_80386170, u32 *, 0);
                    var_r4_14 = 0;
                    temp_f3_3 = (lbl_803893A0 * (f32) fn_801F9500()) / lbl_803893F8;
                    arg_spB0 = var_r3_31;
                    arg_spB4 = lbl_80386174;
                    if ((var_r3_31 != 0) && ((u32) M2C_FIELD(var_r3_31, M2C_UNK *, 0) == (u32) lbl_80386174)) {
                        var_r4_14 = 1;
                    }
                    if (var_r4_14 != 0) {
                        if (((lbl_803893A0 * (f32) var_r25) + lbl_803893FC + (lbl_8038938C + temp_f3_3)) < lbl_8038938C) {

                        }
                        var_r5_7 = 0;
                        if (var_r3_31 != 0) {
                            var_r4_14 = (u8) M2C_FIELD(var_r3_31, M2C_UNK *, 0);
                            if (var_r4_14 == arg_spB4) {
                                var_r5_7 = 1;
                            }
                        }
                        if (var_r5_7 != 0) {

                        } else {
                            var_r3_31 = 0;
                        }
                        fn_800D5B80((void *) var_r3_31, (s32) var_r4_14);
                    }
                    arg_sp1AC = M2C_FIELD(&lbl_802129C0, f32 *, 0x10E0);
                    arg_sp1B0 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10E4);
                    arg_sp1B4 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10E8);
                    arg_sp1B8 = M2C_FIELD(&lbl_802129C0, f32 *, 0x10EC);
                    arg_sp1BC = M2C_FIELD(&lbl_802129C0, s32 *, 0x10F0);
                    arg_sp1C0 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10F4);
                    temp_f29_2 = (lbl_803893C8 * (f32) (var_r25 * var_r25)) + lbl_80389400;
                    arg_sp1AC = -(temp_f29_2 + (lbl_8038938C + ((lbl_803893BC * (f32) fn_801F9500()) / lbl_803893F8)));
                    var_r4_15 = 0;
                    var_r5_8 = M2C_FIELD(&lbl_80386170, u32 *, 0);
                    arg_sp1B8 = temp_f29_2 + (lbl_8038938C + ((lbl_803893BC * (f32) fn_801F9500()) / lbl_803893F8));
                    if ((var_r5_8 != 0) && ((u32) M2C_FIELD(var_r5_8, M2C_UNK *, 0) == (u32) M2C_FIELD(&lbl_80386170, u8 ***, 4))) {
                        var_r4_15 = 1;
                    }
                    if (var_r4_15 != 0) {

                    } else {
                        var_r5_8 = 0;
                    }
                    temp_r23_3 = M2C_FIELD(var_r5_8, void ***, 0x1D8);
                    fn_800EFBD0(temp_r23_3, 3, (s32) var_r5_8, ((s32)0));
                    fn_800EF1A0((u32) temp_r23_3, 2U, (u32) &arg_sp1AC, 7U, 1U, lbl_80389400, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800EF830((u32) temp_r23_3, lbl_803893D0, lbl_80389408);
                    M2C_FIELD(*temp_r23_3, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x1C)(temp_r23_3, 0xFF, 0xFF, 0x6E, 0xFF);
                }
                var_r25 += 1;
            } while (var_r25 < 3);
            break;
        case 0x49:                                  /* switch 2 */
            arg_sp30 = lbl_8038B69C;
            arg_sp30 = 0xFF;
            var_r3_32 = 0;
            arg_sp30 = 0x4C;
            arg_sp30 = 0x7F;
            arg_sp30 = 0x7F;
            arg_sp50 = arg_sp108;
            arg_sp54 = arg_sp10C;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_32 = 1;
            }
            if (var_r3_32 != 0) {
                var_r5_9 = 0;
                arg_sp14 = arg_sp30;
                if ((arg_sp50 != 0) && ((u32) M2C_FIELD(arg_sp50, M2C_UNK *, 0) == arg_sp54)) {
                    var_r5_9 = 1;
                }
                if (var_r5_9 != 0) {
                    var_r3_33 = arg_sp50;
                } else {
                    var_r3_33 = 0;
                }
                fn_800D5908(var_r3_33, (u32) &arg_sp14, -1U);
            }
            break;
        case 0xC7:                                  /* switch 2 */
            if (farg0 > lbl_8038940C) {
                var_r3_34 = 0;
                arg_spA8 = arg_sp108;
                arg_spAC = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_34 = 1;
                }
                if (var_r3_34 != 0) {
                    var_r4_16 = 0;
                    if ((arg_spA8 != 0) && ((u32) M2C_FIELD(arg_spA8, M2C_UNK *, 0) == arg_spAC)) {
                        var_r4_16 = 1;
                    }
                    if (var_r4_16 != 0) {
                        var_r3_35 = arg_spA8;
                    } else {
                        var_r3_35 = 0;
                    }
                    fn_800D624C((void *) var_r3_35, (s32) var_r4_16);
                }
                var_r3_36 = 0;
                arg_spA0 = arg_sp108;
                arg_spA4 = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_36 = 1;
                }
                if (var_r3_36 != 0) {
                    var_r4_17 = 0;
                    if ((arg_spA0 != 0) && ((u32) M2C_FIELD(arg_spA0, M2C_UNK *, 0) == arg_spA4)) {
                        var_r4_17 = 1;
                    }
                    if (var_r4_17 != 0) {
                        var_r3_37 = arg_spA0;
                    } else {
                        var_r3_37 = 0;
                    }
                    M2C_FIELD(var_r3_37, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_37, u16 *, 0x44) & 0xFFFFFFF7);
                }
            }
            var_r3_38 = 0;
            arg_sp98 = arg_sp108;
            arg_sp9C = arg_sp10C;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_38 = 1;
            }
            if (var_r3_38 != 0) {
                var_r4_18 = 0;
                if ((arg_sp98 != 0) && ((u32) M2C_FIELD(arg_sp98, M2C_UNK *, 0) == arg_sp9C)) {
                    var_r4_18 = 1;
                }
                if (var_r4_18 != 0) {
                    var_r3_39 = arg_sp98;
                } else {
                    var_r3_39 = 0;
                }
                fn_800D5B5C((void *) var_r3_39, (s32) var_r4_18);
            }
            break;
        case 0x1B1:                                 /* switch 2 */
            var_r3_40 = 0;
            arg_sp90 = arg_sp108;
            arg_sp94 = arg_sp10C;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_40 = 1;
            }
            if (var_r3_40 != 0) {
                var_r4_19 = 0;
                if ((arg_sp90 != 0) && ((u32) M2C_FIELD(arg_sp90, M2C_UNK *, 0) == arg_sp94)) {
                    var_r4_19 = 1;
                }
                if (var_r4_19 != 0) {
                    var_r3_41 = arg_sp90;
                } else {
                    var_r3_41 = 0;
                }
                if ((u16) **M2C_FIELD(var_r3_41, u16 ***, 0x38) == 0x2A5) {
                    var_r4_20 = 0;
                    if ((arg_sp90 != 0) && ((u32) M2C_FIELD(arg_sp90, M2C_UNK *, 0) == arg_sp94)) {
                        var_r4_20 = 1;
                    }
                    if (var_r4_20 != 0) {
                        var_r3_42 = arg_sp90;
                    } else {
                        var_r3_42 = 0;
                    }
                    if ((s32) M2C_FIELD(var_r3_42, u8 *, 0x1D6) > 0) {
                        var_r4_21 = 0;
                        if ((arg_sp90 != 0) && ((u32) M2C_FIELD(arg_sp90, M2C_UNK *, 0) == arg_sp94)) {
                            var_r4_21 = 1;
                        }
                        if (var_r4_21 != 0) {
                            var_r3_43 = arg_sp90;
                        } else {
                            var_r3_43 = 0;
                        }
                        fn_800D8FC8(M2C_FIELD(var_r3_43, void **, 0x1D8), 0x15AB, (s32) arg_sp108);
                    }
                }
            }
            break;
        case 0x28A:                                 /* switch 2 */
            arg_sp164 = lbl_8038938C;
            arg_sp168 = lbl_80389418;
            arg_sp16C = lbl_8038938C;
            fn_80089D18((u32) &arg_sp158, (u32) &arg_sp164, lbl_8038938C, ((s32)0), ((s32)0), ((s32)0));
            var_r3_44 = 0;
            temp_f5 = (f32) ((f64) arg_sp158 * lbl_80389420);
            temp_f2_2 = (f32) ((f64) arg_sp15C * lbl_80389420);
            temp_f0_2 = temp_f5 * lbl_803893C0;
            arg_sp158 = temp_f5;
            arg_sp15C = temp_f2_2;
            temp_f2_3 = temp_f2_2 * lbl_803893C0;
            arg_sp110 = temp_f0_2;
            temp_f5_2 = (f32) ((f64) arg_sp160 * lbl_80389420);
            arg_sp114 = temp_f2_3;
            temp_f2_4 = (f32) temp_f0_2 * lbl_803893A4;
            temp_f7_2 = temp_f5_2 * lbl_803893C0;
            arg_sp160 = temp_f5_2;
            temp_f5_3 = (f32) temp_f2_3 * lbl_803893A4;
            arg_sp11C = temp_f2_4;
            arg_sp118 = temp_f7_2;
            temp_f4_2 = (f32) temp_f7_2 * lbl_803893A4;
            arg_sp120 = temp_f5_3;
            arg_sp128 = (f32) temp_f2_4 * lbl_80389428;
            arg_sp12C = (f32) temp_f5_3 * lbl_80389428;
            arg_sp124 = temp_f4_2;
            arg_sp130 = (f32) temp_f4_2 * lbl_80389428;
            arg_sp14C = arg_sp128;
            arg_sp150 = arg_sp12C;
            arg_sp154 = arg_sp130;
            arg_sp88 = arg_sp108;
            arg_sp8C = arg_sp10C;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_44 = 1;
            }
            if (var_r3_44 != 0) {
                var_r4_22 = 0;
                if ((arg_sp88 != 0) && ((u32) M2C_FIELD(arg_sp88, M2C_UNK *, 0) == arg_sp8C)) {
                    var_r4_22 = 1;
                }
                if (var_r4_22 != 0) {
                    var_r3_45 = arg_sp88;
                } else {
                    var_r3_45 = 0;
                }
                fn_800D5BC8((void *) var_r3_45, &arg_sp14C, 1, 0);
            }
            break;
        case 0x14F:                                 /* switch 2 */
            if ((u16) M2C_FIELD(temp_r29, u16 *, 4) == 0x2711) {
                var_r3_46 = 0;
                arg_sp140 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10F8);
                arg_sp144 = M2C_FIELD(&lbl_802129C0, s32 *, 0x10FC);
                arg_sp148 = M2C_FIELD(&lbl_802129C0, s32 *, 0x1100);
                arg_sp80 = arg_sp108;
                arg_sp84 = arg_sp10C;
                if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                    var_r3_46 = 1;
                }
                if (var_r3_46 != 0) {
                    var_r4_23 = 0;
                    if ((arg_sp80 != 0) && ((u32) M2C_FIELD(arg_sp80, M2C_UNK *, 0) == arg_sp84)) {
                        var_r4_23 = 1;
                    }
                    if (var_r4_23 != 0) {
                        var_r3_47 = arg_sp80;
                    } else {
                        var_r3_47 = 0;
                    }
                    fn_800D5D08((void *) var_r3_47, &arg_sp140, 1, 1);
                }
            }
            break;
        default:                                    /* switch 2 */
            var_r3_48 = 0;
            arg_sp2C = lbl_8038B69C;
            arg_sp2C = 0xFF;
            arg_sp2C = 0xFF;
            arg_sp2C = 0xFF;
            arg_sp2C = lbl_803854F0;
            arg_sp48 = arg_sp108;
            arg_sp4C = arg_sp10C;
            if ((arg_sp108 != 0) && ((u32) M2C_FIELD(arg_sp108, M2C_UNK *, 0) == arg_sp10C)) {
                var_r3_48 = 1;
            }
            if (var_r3_48 != 0) {
                var_r5_10 = 0;
                arg_sp10 = arg_sp2C;
                if ((arg_sp48 != 0) && ((u32) M2C_FIELD(arg_sp48, M2C_UNK *, 0) == arg_sp4C)) {
                    var_r5_10 = 1;
                }
                if (var_r5_10 != 0) {
                    var_r3_49 = arg_sp48;
                } else {
                    var_r3_49 = 0;
                }
                fn_800D5908(var_r3_49, (u32) &arg_sp10, -1U);
            }
            break;
        }
    }
    lbl_80386180 = 0U;
    lbl_8038617C = 0U;
    M2C_FIELD(arg0, u32 *, 0) = arg_sp108;
    M2C_FIELD(arg0, u32 *, 4) = arg_sp10C;
    return arg_sp108;
}
