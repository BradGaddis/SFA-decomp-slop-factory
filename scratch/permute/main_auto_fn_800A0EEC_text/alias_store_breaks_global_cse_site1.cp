#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8016F89C(M2C_UNK);

extern "C" u32 lbl_80386008;
extern "C" f32 lbl_80388B30;
extern "C" const f32 lbl_80388B34;
extern "C" const f32 lbl_80388B38;

extern "C" u32 fn_800A0EEC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[72] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame + 0x18))
#define arg_sp10 (*(f32 *)(sp_frame + 0x28))
#define arg_sp14 (*(f32 *)(sp_frame + 0x2C))
#define arg_sp18 (*(f32 *)(sp_frame + 0x30))
#define arg_sp20 (*(f32 *)(sp_frame + 0x38))
#define arg_sp24 (*(f32 *)(sp_frame + 0x3C))
#define arg_sp28 (*(f32 *)(sp_frame + 0x40))
#define arg_sp2C (*(f32 *)(sp_frame + 0x44))
#define arg_sp30 (*(f32 *)(sp_frame + 0x48))
#define arg_sp34 (*(f32 *)(sp_frame + 0x4C))
#define arg_sp38 (*(s32 *)(sp_frame + 0x50))
#define arg_sp3C (*(s32 *)(sp_frame + 0x54))
#define arg_sp40 (*(f32 *)(sp_frame + 0x58))
#define arg_sp44 (*(f32 *)(sp_frame + 0x5C))
#define arg_sp48 (*(f32 *)(sp_frame + 0x60))
#define arg_sp4C (*(f32 *)(sp_frame + 0x64))
#define arg_sp50 (*(s32 *)(sp_frame + 0x68))
#define arg_sp54 (*(s32 *)(sp_frame + 0x6C))

    arg_sp10 = (f32) arg0;
    arg_sp14 = (f32) arg1;
    *((s32 *) &arg_sp18) = lbl_80388B30;
    arg_sp20 = lbl_80388B34;
    *((s32 *) &arg_sp24) = lbl_80388B34;
    arg_sp28 = lbl_80388B38;
    arg_sp2C = lbl_80388B38;
    arg_sp30 = (f32) arg2;
    arg_sp34 = (f32) arg3;
    arg_sp38 = 0;
    arg_sp3C = 0;
    arg_sp40 = farg0;
    arg_sp44 = farg1;
    arg_sp48 = farg2;
    arg_sp4C = farg3;
    arg_sp50 = 0x01000704;
    if ((u32) lbl_80386008 == 0U) {
        goto block_2;
    }
    arg_sp50 = 0x01000704 | 0x20000;
block_2:
    arg_sp54 = 0x10000002;
    return fn_8016F89C((u32) &arg_sp10);
}
