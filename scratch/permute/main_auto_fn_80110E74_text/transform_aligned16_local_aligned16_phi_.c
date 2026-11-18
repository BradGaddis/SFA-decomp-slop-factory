#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802159F8;
__declspec(section ".data") extern M2C_UNK lbl_80223CE8;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A348;
extern const f32 lbl_8038A34C;
extern const f32 lbl_8038A360;
extern const f32 lbl_8038A370;

extern f32 fn_800284DC();
extern f32 fn_8003C180();
extern f32 fn_8003C92C();
extern f32 fn_8015F068();
u32 fn_80110E74(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[160] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(s32 *)(sp_frame + 0x60))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp88 (*(s32 *)(sp_frame + 0x68))
#define arg_sp90 (*(M2C_UNK *)(sp_frame + 0x70))
#define arg_spB4 (*(M2C_UNK *)(sp_frame + 0x94))

    s16 temp_r0;
    s32 __attribute__((aligned(16))) temp_r3_2;
    s32 __attribute__((aligned(16))) temp_r6;
    u16 __attribute__((aligned(16))) temp_r3_5;
    u32 __attribute__((aligned(16))) temp_r3;
    u32 temp_r3_3;
    u32 temp_ret;
    u8 *temp_r3_4;
    u8 *phi_r5;
    s32 __attribute__((aligned(16))) phi_r4;
    u32 phi_r3;
    u32 phi_r30;
    u32 phi_r29;
    u32 phi_r3_2;

    if ((u8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
        fn_800F9FC0((u32) M2C_FIELD(arg0, u8 *, 0x175), arg0 + 0x208, arg0 + 0x20C, 2U, 1U, M2C_FIELD(arg0, f32 *, 0x180), farg1, farg2, ((s32)0), ((s32)0));
        ((s32)0);
        phi_r3_2 = 0x43300000U;
        if (((f32) M2C_FIELD(arg0, s32 *, 0x208) + M2C_FIELD(arg0, f32 *, 0x20C)) == ((f32) M2C_FIELD(arg0, s32 *, 0x200) + M2C_FIELD(arg0, f32 *, 0x204))) {
            M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
            goto block_4;
        }
        /* Duplicate return node #36. Try simplifying control flow for better match */
        return phi_r3_2;
    }
block_4:
    if ((fn_80122B14(arg0) != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1)) {
        fn_8015D1C4();
        fn_80108CD8((s32) M2C_FIELD(arg0, u8 *, 0x175), (s32) M2C_FIELD(arg0, u8 *, 0x177));
        fn_800FA9E0((u32) &arg_sp80, M2C_FIELD(arg0, f32 *, 0x178));
        temp_r6 = arg_sp84;
        arg_sp80 = 0;
        arg_sp88 = 0;
        arg_sp84 = (s32) (u16) temp_r6;
        arg_sp18 = 0;
        arg_sp18 = (s16) temp_r6;
        arg_sp1C = 0;
        arg_sp70 = M2C_FIELD(arg0, f32 *, 0x220);
        arg_sp74 = M2C_FIELD(arg0, f32 *, 0x224);
        arg_sp78 = M2C_FIELD(arg0, f32 *, 0x228);
        fn_8001295C((s32) &arg_spB4, (s32) &arg_sp18, 4);
        fn_80013228(&arg_sp90, &arg_spB4, arg0 + 0x120);
        fn_800131C4(&arg_sp70, &arg_sp70, &arg_sp90);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp70);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp74);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp78);
        M2C_FIELD(arg0, s32 *, 0x26C) = (s32) (M2C_FIELD(arg0, s32 *, 0x26C) + (lbl_80385AFC * M2C_FIELD(arg0, s32 *, 0x270)));
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x26C);
        if (temp_r3_2 >= 0x10000) {
            M2C_FIELD(arg0, f32 *, 0x274) = fn_8003C92C(temp_r3_2, lbl_80385AFC);
            M2C_FIELD(arg0, s32 *, 0x270) = (s32) (fn_8003C9A4(1, 2) * 2);
        }
        M2C_FIELD(arg0, s32 *, 0x26C) = (s32) (u16) M2C_FIELD(arg0, s32 *, 0x26C);
        M2C_FIELD(arg0, f32 *, 0x264) = (f32) (M2C_FIELD(arg0, f32 *, 0x274) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x26C)));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x260));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x264));
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0x268));
        fn_80124060((s32) arg0, arg0 + 0x80, 0x3F, (s32) &lbl_80223CE8);
        temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x214);
        if (temp_r3_3 != 0U) {
            phi_r5 = (unsigned char *) (temp_r3_3 + (M2C_FIELD(arg0, s16 *, 0x22E) * 0x18));
loop_21:
            if ((s16) M2C_FIELD(arg0, s16 *, 0x22E) < (s16) M2C_FIELD(arg0, s16 *, 0x22C)) {
                if (!(((f32) M2C_FIELD(arg0, u8 *, 0x177) + M2C_FIELD(arg0, f32 *, 0x178)) < ((f32) M2C_FIELD(phi_r5, s16 *, 2) + M2C_FIELD(phi_r5, f32 *, 4)))) {
                    temp_r0 = M2C_FIELD(phi_r5, s16 *, 0);
                    if (temp_r0 != 9) {
                        if (temp_r0 < 9) {
                            if (temp_r0 < 8) {

                            } else {
                                M2C_FIELD(arg0, u8 *, 0x231) = 1U;
                                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A34C;
                            }
                        } else if (temp_r0 < 0xB) {
                            M2C_FIELD(arg0, u8 *, 0x232) = 1U;
                            M2C_FIELD(arg0, f32 *, 0x234) = (f32) M2C_FIELD(arg0, f32 *, 0x180);
                            M2C_FIELD(arg0, f32 *, 0x238) = (f32) M2C_FIELD(phi_r5, s32 *, 8);
                            M2C_FIELD(arg0, f32 *, 0x23C) = (f32) ((f32) M2C_FIELD(phi_r5, s32 *, 0xC) / lbl_8038A348);
                            M2C_FIELD(arg0, f32 *, 0x240) = (f32) lbl_8038A34C;
                        }
                    } else {
                        M2C_FIELD(arg0, u8 *, 0x231) = 0U;
                    }
                    M2C_FIELD(arg0, s16 *, 0x22E) = (s16) (M2C_FIELD(arg0, s16 *, 0x22E) + 1);
                    phi_r5 += 0x18;
                    goto loop_21;
                }
            }
        }
  arg_sp64 = M2C_FIELD(&lbl_802159F8, s32 *, 4);
   arg_sp60 = M2C_FIELD(&lbl_802159F8, s32 *, 0);
        arg_sp68 = M2C_FIELD(&lbl_802159F8, s32 *, 8);
        phi_r4 = M2C_FIELD(&lbl_802159F8, s32 *, 0);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x231) != 0) {
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x11C) < lbl_8038A34C) {
                temp_r3_4 = (unsigned char *) (fn_80108CD8((s32) M2C_FIELD(arg0, u8 *, 0x175), (s32) M2C_FIELD(arg0, u8 *, 0x177)));
                fn_800FA944(&arg_sp50, temp_r3_4, temp_r3_4 + 0xC, temp_r3_4 + 0x18, temp_r3_4 + 0x24, ((s32)0));
                fn_800FA944(&arg_sp40, temp_r3_4, temp_r3_4 + 0xC, temp_r3_4 + 0x18, temp_r3_4 + 0x24, ((s32)0));
                arg_sp50 = arg_sp40 - arg_sp50;
                arg_sp54 = arg_sp44 - arg_sp54;
                arg_sp58 = arg_sp48 - arg_sp58;
                fn_8015E904(&arg_sp50, &arg_sp50);
                arg_sp20 = arg_sp50;
                arg_sp24 = arg_sp54;
                arg_sp28 = arg_sp58;
                fn_800131C4(&arg_sp20, &arg_sp20, arg0 + 0x120);
                arg_sp50 = arg_sp20;
                arg_sp54 = arg_sp24;
                arg_sp58 = arg_sp28;
                fn_80124194(&arg_sp30, &arg_sp60, arg0 + 0x70, arg0 + 0x90);
                temp_ret = fn_800284DC(arg0, (u32) &arg_sp30, (u32) &arg_sp50, (u32) M2C_FIELD(arg0, s16 *, 0x1C4));
                M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(void *)&(temp_ret));
                phi_r4 = (s32) (u32) (u64) temp_ret;
            }
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x232) != 0) {
            M2C_FIELD(arg0, f32 *, 0x240) = (f32) (M2C_FIELD(arg0, f32 *, 0x240) + lbl_80385B08);
            ((s32)0);
            if ((M2C_FIELD(arg0, f32 *, 0x240) / M2C_FIELD(arg0, f32 *, 0x23C)) == lbl_8038A360) {
                M2C_FIELD(arg0, f32 *, 0x240) = (f32) lbl_8038A360;
                M2C_FIELD(arg0, u8 *, 0x232) = 0U;
            }
            M2C_FIELD(arg0, f32 *, 0x180) = fn_8003C180(1, phi_r4, ((s32)0), ((s32)0));
        }
    }
    fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), 2, ((s32)0), ((s32)0), ((s32)0));
    temp_r3_5 = M2C_FIELD(arg0, u16 *, 0x100);
    phi_r3_2 = (u32) temp_r3_5;
    if (temp_r3_5 & 0x4000) {
        if (temp_r3_5 & 0x2000) {
            if ((s32) M2C_FIELD(arg0, u8 *, 0x210) == 1) {
                phi_r3 = 0x46U;
                phi_r30 = 0x222U;
                phi_r29 = 0U;
            } else {
                phi_r3 = 0x39U;
                phi_r30 = 0x230U;
                phi_r29 = 2U;
            }
            fn_8009145C(phi_r3, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_8038A360, lbl_8038A34C);
            fn_800D335C((u32) &arg_sp10, 0U, 0U, phi_r30, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A370);
            temp_r3 = fn_80121C0C(arg0 + 0x80, arg0 + 0x110, phi_r29);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            return temp_r3;
        }
        phi_r3_2 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
        /* Duplicate return node #36. Try simplifying control flow for better match */
        return phi_r3_2;
    }
    return phi_r3_2;
}
