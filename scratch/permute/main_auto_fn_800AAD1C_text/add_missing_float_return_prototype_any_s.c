#include "types.h"

extern f32 fn_800A375C();
extern s32 fn_8015D974();
extern void fn_8008C92C(...);
extern void fn_800A2C14(...);
extern void fn_800A2C7C();
extern void fn_800A2CDC();
extern void fn_800A2D3C();
extern void fn_800AA8A4();
extern void fn_800AFD24();
extern void fn_8015CD34();
extern void fn_8015CD98();
extern const f32 lbl_80388E8C;
extern s32 lbl_80386040;
extern u8 lbl_8020B908[];
extern u8 lbl_802FA0B0[];

void fn_800AAD1C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[112] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))
#define arg_sp30 (*(s32 *)(sp_frame + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame + 0x24))
#define arg_sp34w (*(s32 *)(sp_frame + 0x24))
#define arg_sp38 (*(s32 *)(sp_frame + 0x28))
#define arg_sp3C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x30))
#define arg_sp44 (*(f32 *)(sp_frame + 0x34))
#define arg_sp48 (*(f32 *)(sp_frame + 0x38))
#define arg_sp50 (*(f32 *)(sp_frame + 0x40))
#define arg_sp54 (*(f32 *)(sp_frame + 0x44))
#define arg_sp58 (*(f32 *)(sp_frame + 0x48))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x50))

    u8 *gp;
    u32 temp_r0;
    u8 temp_r3;

    arg_sp30 = ((const s32 *) (const void *) lbl_8020B908)[0];
    arg_sp34w = M2C_FIELD(lbl_8020B908, s32 *, 4);
    arg_sp38 = M2C_FIELD(lbl_8020B908, s32 *, 8);
    arg_sp3C = M2C_FIELD(lbl_8020B908, s32 *, 0xC);
    gp = (u8 *) lbl_80386040;
    temp_r3 = *(u8 *) (gp + 0x8B);
    if ((((s32) temp_r3 != 0x13) || ((u32) *(u32 *) (gp + 0x120) != 2U)) && (((s8) temp_r3 != 0x19) || ((u32) *(u32 *) (gp + 0x120) != 9U))) {
        if ((s8) temp_r3 == 8) {
            temp_r0 = *(u32 *) (gp + 0x120);
            if (temp_r0 != 4U) {
                if (temp_r0 == 6U) {
                    return;
                }
                goto block_8;
            }
        } else {
block_8:
            arg_sp50 = M2C_FIELD(lbl_802FA0B0, f32 *, 0x30);
            arg_sp54 = M2C_FIELD(lbl_802FA0B0, f32 *, 0x34);
            arg_sp58 = M2C_FIELD(lbl_802FA0B0, f32 *, 0x38);
            fn_8008C92C((s32) &arg_sp50, (s32) &arg_sp60, (s32) &arg_sp20, (s32) &arg_sp10, 0, 6, 0, M2C_FIELD(lbl_802FA0B0, f32 *, 0x34), M2C_FIELD(lbl_802FA0B0, f32 *, 0x30));
            /* add `extern f32 fn_800A375C(s32);` at file scope if retail shows a bare `bl` with no conversion */
            arg_sp34 = fn_800A375C(&arg_sp60, &arg_sp10);
            arg_sp40 = arg_sp20;
            arg_sp44 = arg_sp24;
            arg_sp48 = arg_sp28;
            fn_800A2D3C(0, 0, 0, (s32) &arg_sp50, (s32) &arg_sp40, (s32) &arg_sp30, lbl_80388E8C, arg_sp24, arg_sp20);
            fn_800AA8A4(arg0, arg3, 2);
            fn_800AFD24((u32) arg1, (u32) arg2, (u32) arg3);
            fn_8015CD34();
            fn_8015D974(arg3 + 0x1C0);
            fn_800A2CDC((void *)0x1F65);
            fn_8015CD98();
            fn_800A2C7C((u32) arg0, (u32) arg3);
            fn_800A2C14();
        }
    }
}
