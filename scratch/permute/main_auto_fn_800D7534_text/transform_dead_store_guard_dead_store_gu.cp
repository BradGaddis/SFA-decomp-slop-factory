#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern "C" const f32 lbl_8038946C;
extern "C" const f32 lbl_80389470;

extern "C" void fn_800D7534(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))

    arg_sp10 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10)));
    arg_sp14 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14)));
    arg_sp18 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18)));
    arg_sp1C = lbl_8038946C;
    arg_sp20 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10)));
    arg_sp24 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14)));
    arg_sp28 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18)));
    arg_sp2C = lbl_8038946C;
    arg_sp30 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10)));
    arg_sp34 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14)));
    arg_sp38 = (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18)));
    arg_sp3C = lbl_8038946C;
    arg_sp40 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10))));
    arg_sp4C = lbl_80389470;
  arg_sp48 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18))));
     arg_sp44 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24)) + ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)) + (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14))));
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f64) arg_sp10;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f64) arg_sp18;
    if (M2C_FIELD(&lbl_802FA0B0, f32 *, 8)) M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f64) arg_sp20;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f64) arg_sp28;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = (f64) arg_sp30;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f64) arg_sp38;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = (f64) arg_sp40;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = (f64) arg_sp48;
}
