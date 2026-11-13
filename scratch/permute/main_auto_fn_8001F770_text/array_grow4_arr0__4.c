#include "types.h"

extern const f32 lbl_80386EFC;

void fn_8001F770(u32 arg0) {
    u8 sp_frame[20] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f1;
    f32 temp_f2;

    if (M2C_FIELD(arg0, u16 *, 6) & 2) {
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x88);
        temp_f1 = temp_f2 + M2C_FIELD(arg0, f32 *, 0xD8);
        M2C_FIELD(arg0, f32 *, 0x88) = temp_f1;
        M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_80386EFC;
        M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_80386EFC;
        M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_80386EFC;
        fn_80024194(arg0, (u32) &arg_sp10, temp_f1, temp_f2, M2C_ERROR(/* Read from unset register $f3 */));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp10);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp14);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp18);
    }
}