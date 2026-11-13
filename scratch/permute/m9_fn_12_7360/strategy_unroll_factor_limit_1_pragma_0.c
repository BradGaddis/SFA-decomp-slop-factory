#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern const f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern f32 lbl_12_rodata_3BC;
__declspec(section ".data") extern f32 lbl_12_rodata_3C4;
__declspec(section ".data") extern f32 lbl_12_rodata_3D0;
__declspec(section ".data") extern f32 lbl_12_rodata_3D4;
__declspec(section ".data") extern f32 lbl_12_rodata_3D8;
__declspec(section ".data") extern f32 lbl_12_rodata_3DC;
__declspec(section ".data") extern f32 lbl_12_rodata_3E0;
__declspec(section ".data") extern f32 lbl_12_rodata_3E4;
extern M2C_UNK lbl_8021D22C;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_7360(u8 *arg0) {
    u8 sp_frame[176] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp18 (*(s32 *)(sp_frame + 0x8))
#define arg_sp1C (*(s32 *)(sp_frame + 0xC))
#define arg_sp20 (*(s32 *)(sp_frame + 0x10))
#define arg_sp24 (*(s32 *)(sp_frame + 0x14))
#define arg_sp28 (*(s32 *)(sp_frame + 0x18))
#define arg_sp2C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp30 (*(s32 *)(sp_frame + 0x20))
#define arg_sp34 (*(s32 *)(sp_frame + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))
#define arg_sp3C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x30))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp5C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x50))
#define arg_sp64 (*(f32 *)(sp_frame + 0x54))
#define arg_sp68 (*(f32 *)(sp_frame + 0x58))
#define arg_sp70 (*(f32 *)(sp_frame + 0x60))
#define arg_sp74 (*(f32 *)(sp_frame + 0x64))
#define arg_sp78 (*(f32 *)(sp_frame + 0x68))
#define arg_sp7C (*(M2C_UNK *)(sp_frame + 0x6C))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    s32 temp_r0;
    u16 temp_r3_2;
    u8 temp_r3;
    f32 phi_f1;
    u32 phi_r30;

    temp_f31 = M2C_FIELD(arg0, f32 *, 0x84);
    if (fn_80122B14((u32) arg0) != 0) {
        if ((s32) M2C_FIELD(arg0, u8 *, 0x177) >= (s32) (fn_80108DA4((s32) M2C_FIELD(arg0, u8 *, 0x175)) - 1)) {
            M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((M2C_FIELD(arg0, f32 *, 0x1F8) * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x180));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x180) == lbl_12_rodata_3B8) {
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_3B8;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_3D0 * (M2C_FIELD(arg0, f32 *, 0x1F8) * lbl_80385B08)) + M2C_FIELD(arg0, f32 *, 0x180));
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x1F8);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x180) == temp_f1) {
                M2C_FIELD(arg0, f32 *, 0x180) = temp_f1;
            }
        }
        fn_80123B4C((s32) arg0, arg0 + 0x80, (s32) &arg_sp7C, M2C_ERROR(/* Read from unset register $r6 */));
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
        temp_r3 = M2C_FIELD(arg0, u8 *, 0x1FD);
        if ((s8) temp_r3 == 0) {
            M2C_FIELD(arg0, u8 *, 0x1FD) = (u8) (temp_r3 + 1);
            if ((s32) M2C_FIELD(arg0, s32 *, 0xA8) == 0x58A) {
                arg_sp70 = lbl_12_rodata_3B8;
                arg_sp74 = lbl_12_rodata_3D4;
                arg_sp78 = lbl_12_rodata_3B8;
            } else {
                arg_sp70 = lbl_12_rodata_3B8;
                arg_sp74 = lbl_12_rodata_3BC;
                arg_sp78 = lbl_12_rodata_3B8;
            }
            arg_sp30 = 0;
            arg_sp34 = -1;
            fn_800D335C((u32) &arg_sp28, 0U, (u32) arg0, 0x3AU, (u32) &arg_sp70, 0U, 0U, 1U, lbl_12_rodata_3D8);
            arg_sp30 = arg_sp28;
            arg_sp34 = arg_sp2C;
            arg_sp20 = arg_sp28;
            arg_sp24 = arg_sp2C;
            fn_800D2EF8(&arg_sp20, (s32) (arg0 + 0x40));
            arg_sp18 = arg_sp30;
            arg_sp1C = arg_sp34;
            fn_800D32DC(&arg_sp18, 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1F8) * lbl_12_rodata_3D0);
        }
    }
    arg_sp60 = M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(&lbl_80223CE8, f32 *, 0xEE0);
    arg_sp64 = M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(&lbl_80223CE8, f32 *, 0xEE4);
    arg_sp68 = M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(&lbl_80223CE8, f32 *, 0xEE8);
    fn_80124060((s32) arg0, (s32) &arg_sp60, 0x40, (s32) &lbl_80223CE8);
    temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_2 & ~0xFFFFBFFF) {
        if (temp_r3_2 & 0x2000) {
            arg_sp70 = M2C_FIELD(arg0, f32 *, 0x80);
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x84);
            arg_sp74 = temp_f2;
            arg_sp78 = M2C_FIELD(arg0, f32 *, 0x88);
            arg_sp74 = temp_f2 + lbl_12_rodata_3DC;
            fn_8009145C(0x46U, (u32) &arg_sp70, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_3C4, lbl_12_rodata_3B8);
            fn_80160E14((u32) M2C_FIELD(arg0, s32 *, 0xA8), -1U, (u32) &arg_sp50);
            if (lbl_12_rodata_3B8 != arg_sp5C) {
                phi_f1 = lbl_12_rodata_3E0 * arg_sp5C;
            } else {
                phi_f1 = lbl_12_rodata_3C4;
            }
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) &arg_sp70, 0U, 0U, 1U, phi_f1);
            arg_sp38 = M2C_FIELD(arg0, f32 *, 0x70);
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x74);
            arg_sp3C = temp_f1_2;
            arg_sp40 = M2C_FIELD(arg0, f32 *, 0x78);
            arg_sp3C = temp_f1_2 + lbl_12_rodata_3E4;
            temp_r0 = M2C_FIELD(arg0, s32 *, 0xA8);
            if (temp_r0 != 0x58A) {
                if (temp_r0 < 0x58A) {
                    if (temp_r0 != 0x587) {
                        goto block_26;
                    }
                    phi_r30 = 8U;
                } else {
block_26:
                    phi_r30 = 7U;
                }
            } else {
                phi_r30 = 9U;
            }
            fn_80121C0C((u32) &arg_sp38, (u32) &lbl_8021D22C, phi_r30);
            if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
                arg_sp3C += lbl_12_rodata_3BC;
                fn_80121C0C((u32) &arg_sp38, (u32) &lbl_8021D22C, (u32) (s8) (phi_r30 - 3));
            }
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x1FF) != 0) {
                fn_80121A08((s32) (arg0 + 0x80), 0x18);
            }
        } else {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    }
}
