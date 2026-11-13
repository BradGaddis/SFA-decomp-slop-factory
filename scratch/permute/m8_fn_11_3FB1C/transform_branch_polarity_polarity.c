#include "types.h"

extern M2C_UNK fn_11_3C504(); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1658;
__declspec(section ".data") extern f32 lbl_11_rodata_165C;
__declspec(section ".data") extern f32 lbl_11_rodata_1664;
__declspec(section ".data") extern f32 lbl_11_rodata_1668;

s32 fn_11_3FB1C(u8 *arg0, void const *arg1, u8 *arg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    s16 temp_r0;
    u32 temp_r3;

    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        return 1;
    }
    if (!(arg1 == NULL)) {
        return 0;
    }
        return 0;
        }
        if (fn_8001CFEC() != 0) {
        return 0;
        }
        temp_r3 = fn_8001EEC0((u32) arg1, (u32) (u64) fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U));
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_11_rodata_165C;
        M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - temp_r3);
        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        M2C_FIELD(arg0, s32 *, 0x110) = (s32) (M2C_FIELD(arg0, s32 *, 0x110) | 1);
        fn_80020FD4((u32) arg0);
        return 1;
        }
        fn_8009145C(0x36U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_165C, lbl_11_rodata_1658);
        arg_sp10 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg2, f32 *, 8);
        arg_sp14 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg2, f32 *, 0xC);
        arg_sp18 = M2C_FIELD(arg0, f32 *, 0x88) - M2C_FIELD(arg2, f32 *, 0x10);
        temp_r0 = M2C_FIELD(arg0, s16 *, 0xF4);
        if (temp_r0 != 0x32) {
        if (temp_r0 != 0x4B) {
        fn_11_3C504(arg0 + 0x130, &arg_sp10, 0, lbl_11_rodata_1664, lbl_11_rodata_1668);
        }
}
