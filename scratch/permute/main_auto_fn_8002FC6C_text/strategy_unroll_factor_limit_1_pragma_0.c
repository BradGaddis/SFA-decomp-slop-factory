#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
extern f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern const f32 lbl_80387200;

    extern M2C_UNK fn_8002D590;
void fn_8002FC6C(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f1;

    M2C_FIELD(arg0, s8 *, 0xF8) = 1;
    M2C_FIELD(arg0, f32 *, 0x330) = (f32) lbl_80387200;
    M2C_FIELD(arg0, f32 *, 0x334) = (f32) lbl_80387200;
    M2C_FIELD(arg0, f32 *, 0x338) = (f32) lbl_80387200;
    M2C_FIELD(arg0, f32 *, 0x33C) = (f32) lbl_80387200;
    M2C_FIELD(arg0, f32 *, 0x340) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x344) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x348) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (temp_f1 + M2C_FIELD(arg0, f32 *, 0xD8));
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    fn_80024194(arg0, (u32) &arg_sp10, temp_f1, ((s32)0), ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp10);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp14);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp18);
    M2C_FIELD(arg0, f32 *, 0x3B0) = (f32) (M2C_FIELD(arg0, f32 *, 0x3B0) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x3B0) == lbl_803871EC) {
        M2C_FIELD(arg0, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_8002D590);
        M2C_FIELD(arg0, s8 *, 0xF8) = 0;
    }
    fn_80032044(arg0 + 0x40, arg0 + 0x1F4, arg0 + 0x200, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) lbl_803871EC;
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) lbl_80387200;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
}
