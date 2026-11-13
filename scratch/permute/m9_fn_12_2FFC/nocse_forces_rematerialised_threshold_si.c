#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_data_280;
__declspec(section ".data") extern f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern f32 lbl_12_rodata_254;
__declspec(section ".data") extern f32 lbl_12_rodata_260;
__declspec(section ".data") extern f32 lbl_12_rodata_27C;
extern M2C_UNK lbl_8021D22C;
extern M2C_UNK lbl_80223470;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern u8 lbl_80385C90;

void fn_12_2FFC(u8 const *arg0) {
    u8 sp_frame[84] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))

    u16 temp_r3;
    u32 *temp_r4;
    u32 temp_r0;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 temp_r4_2;
    u8 *temp_r3_2;
    s32 phi_r3;
    s32 phi_r0;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) M2C_FIELD((u32) arg0, u32 *, 0x15C) != (u32) temp_r4) || ((u32) M2C_FIELD(arg0, u32 *, 0x160) != (u32) *temp_r4)) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    fn_801243BC(arg0 + 0xE8);
    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if ((temp_r3 & ~0xFFFFBFFF) && (temp_r3 & ~0xFFFFDFFF)) {
        M2C_FIELD(arg0, u32 *, 0x34) = 7U;
    }
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    switch (temp_r0) {
    default:
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_234;
        M2C_FIELD(arg0, u8 *, 0x159) = 0U;
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x150) = (s32) ((lbl_12_rodata_254 * (lbl_12_rodata_27C * lbl_80385B08)) + (f32) M2C_FIELD(arg0, s32 *, 0x150));
        if ((s32) M2C_FIELD(arg0, s32 *, 0x150) >= 0x4000) {
            M2C_FIELD(arg0, s32 *, 0x150) = 0x4000;
            M2C_FIELD(arg0, u32 *, 0x34) = 2U;
        }
        phi_r3 = -1;
        if ((s8) M2C_FIELD(arg0, u8 *, 0x158) != 0) {
            phi_r3 = 1;
        }
        M2C_FIELD(arg0, u32 *, 0x94) = (u32) (M2C_FIELD(arg0, s32 *, 0x150) * phi_r3);
        return;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x154) = (s32) ((lbl_12_rodata_254 * (lbl_12_rodata_27C * lbl_80385B08)) + (f32) M2C_FIELD(arg0, s32 *, 0x154));
        if ((s32) M2C_FIELD(arg0, s32 *, 0x154) >= 0x4000) {
            M2C_FIELD(arg0, s32 *, 0x154) = 0x4000;
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
            return;
        }
        return;
    case 5:
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x11C) == lbl_12_rodata_260) {
            temp_r3_2 = (unsigned char *) (fn_80114BE8());
            if (temp_r3_2 != NULL) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x158) != 0) {
                    phi_r0 = 0xB - (s8) M2C_FIELD(arg0, u8 *, 0x159);
                } else {
                    phi_r0 = (s32) (s8) M2C_FIELD(arg0, u8 *, 0x159);
                }
                *((s32 *) &arg_sp10) = phi_r0;
                fn_8015D214((s32) (M2C_FIELD(arg0, u32 **, 0x10) + 0x40));
                temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x158);
                if ((s8) temp_r4_2) {

                }
                if ((s8) temp_r4_2 != 0) {

                }
                fn_8015D840((s32) ((u8 *)&lbl_12_data_280 + (arg_sp10 * 0xC)), (s32) &lbl_12_data_280, arg_sp10 * 0xC);
                temp_ret = fn_8015D660(M2C_FIELD(arg0, u32 *, 0x98), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_ret_2 = fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8015D8DC((s32) &lbl_12_rodata_240, (s32) (u32) (u64) fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0));
                fn_8015D25C(&arg_sp50);
                arg_sp30 = arg_sp80;
                arg_sp34 = arg_sp84;
                arg_sp38 = arg_sp88;
                keep the source, add -opt nocse so 6 is reloaded per chain {

                }
                fn_8015E8DC(&arg_sp40, &lbl_80223470, ((s32)0));
                if ((s8) M2C_FIELD(arg0, u8 *, 0x158) != 0) {
                    fn_8015E8DC(&arg_sp40, &arg_sp40, ((s32)0));
                }
                fn_800CF3D0((u32) arg0, 0x3CU, 0U, (u32) &arg_sp30, 1U, lbl_12_rodata_240);
                if ((u8) !lbl_80385C90) {
                    if (!(M2C_FIELD(arg0, u8 *, 0x159) & 1)) {
                        fn_80125C0C((u32) temp_r3_2, (u32) &arg_sp30, (u32) &arg_sp40, 0x3CU);
                    }
                } else {
                    fn_80125C0C((u32) temp_r3_2, (u32) &arg_sp30, (u32) &arg_sp40, 0x3CU);
                }
                fn_8009145C(3U, (u32) &arg_sp30, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_240, lbl_12_rodata_234);
                M2C_FIELD(arg0, u8 *, 0x159) = (u8) (M2C_FIELD(arg0, u8 *, 0x159) + 1);
                if ((s8) M2C_FIELD(arg0, u8 *, 0x159) >= 0xC) {
                    M2C_FIELD(arg0, u8 *, 0x159) = 0U;
                    M2C_FIELD(arg0, u32 *, 0x34) = 6U;
                }
            }
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_234;
            return;
        }
        break;
    case 7:
        fn_8009145C(0x46U, (u32) (arg0 + 0x70), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_240, lbl_12_rodata_234);
        fn_800D335C((u32) &arg_sp1C, 0U, 0U, 0x223U, (u32) (arg0 + 0x70), 0U, 0U, 1U, lbl_12_rodata_254);
        arg_sp24 = arg_sp1C;
        arg_sp28 = arg_sp20;
        arg_sp14 = arg_sp1C;
        arg_sp18 = arg_sp20;
        fn_800D2044(&arg_sp14, 1);
        M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
        M2C_FIELD(arg0, u32 *, 0x34) = 8U;
        fn_80121C0C((u32) (arg0 + 0x70), (u32) &lbl_8021D22C, 0xFU);
        return;
    case 8:
        M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x4000);
        M2C_FIELD(arg0, u32 *, 0x34) = 9U;
        return;
    case 9:
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        break;
    }
}
