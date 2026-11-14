#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020B908;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern void *lbl_80386040;
extern const f32 lbl_80388E8C;

void fn_800AAD1C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x20))
#define arg_sp20 (*(f32 *)(sp_frame - 0x10))
#define arg_sp24 (*(f32 *)(sp_frame - 0xC))
#define arg_sp28 (*(f32 *)(sp_frame - 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x0))
#define arg_sp34 (*(f32 *)(sp_frame + 0x4))
#define arg_sp38 (*(s32 *)(sp_frame + 0x8))
#define arg_sp3C (*(s32 *)(sp_frame + 0xC))
#define arg_sp40 (*(f32 *)(sp_frame + 0x10))
#define arg_sp44 (*(f32 *)(sp_frame + 0x14))
#define arg_sp48 (*(f32 *)(sp_frame + 0x18))
#define arg_sp50 (*(f32 *)(sp_frame + 0x20))
#define arg_sp54 (*(f32 *)(sp_frame + 0x24))
#define arg_sp58 (*(f32 *)(sp_frame + 0x28))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x30))

    u32 temp_r0;
    u8 temp_r3;

    arg_sp30 = M2C_FIELD(&lbl_8020B908, s32 *, 0);
    arg_sp34 = M2C_FIELD(&lbl_8020B908, f32 *, 4);
    arg_sp38 = M2C_FIELD(&lbl_8020B908, s32 *, 8);
    arg_sp3C = M2C_FIELD(&lbl_8020B908, s32 *, 0xC);
    temp_r3 = M2C_FIELD(lbl_80386040, u8 *, 0x8B);
    if ((s32) temp_r3 == 0x13) {
        if ((u32) M2C_FIELD(lbl_80386040, u32 *, 0x120) != 2U) {
            goto block_2;
        }
    } else {
block_2:
        if ((s8) temp_r3 == 0x19) {
            if ((u32) M2C_FIELD(lbl_80386040, u32 *, 0x120) != 9U) {
                goto block_4;
            }
        } else {
block_4:
            if ((s8) temp_r3 == 8) {
                temp_r0 = M2C_FIELD(lbl_80386040, u32 *, 0x120);
                if (temp_r0 != 4U) {
                    if (temp_r0 == 6U) {
                        return;
                    }
                    goto block_8;
                }
            } else {
block_8:
                arg_sp50 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30);
                arg_sp54 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34);
                arg_sp58 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38);
                fn_8008C92C((u32) &arg_sp50, (u32) &arg_sp60, (u32) &arg_sp20, (u32) &arg_sp10, 0U, 6U, 0U, M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34), M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                arg_sp34 = fn_800A375C(&arg_sp60, &arg_sp10);
                arg_sp40 = arg_sp20;
                arg_sp44 = arg_sp24;
                arg_sp48 = arg_sp28;
                fn_800AA8A4(arg0, arg3, 2U, M2C_BITS_F32(fn_800A2D3C(0U, 0U, 0U, (u32) &arg_sp50, (u32) &arg_sp40, lbl_80388E8C, arg_sp24, arg_sp20, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))), M2C_ERROR(/* Read from unset register $f2 */));
                fn_800AFD24((s32) arg1, (s32) arg2, (s32) arg3);
                fn_8015CD34();
                fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
                fn_800A2CDC((void *)0x1F65);
                fn_8015CD98();
                fn_800A2C7C((s32) arg0, (s32) arg3);
                fn_800A2C14();
            }
        }
    }
}