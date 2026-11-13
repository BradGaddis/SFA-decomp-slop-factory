#include "types.h"

__declspec(section ".data") extern const f32 lbl_16_rodata_23C;
__declspec(section ".data") extern f32 lbl_16_rodata_240;
__declspec(section ".data") extern f32 lbl_16_rodata_244;
__declspec(section ".data") extern f32 lbl_16_rodata_248;
__declspec(section ".data") extern f32 lbl_16_rodata_24C;
extern f32 lbl_80385B08;

void fn_16_1DC(u8 * __restrict arg0) {
    u16 s0;
    u8 *self = arg0;
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    u32 *var_r5;

    if ((s32) M2C_FIELD(self, s32 *, 0xC8) < 4) {
        var_r5 = M2C_FIELD(self, u32 **, 0x100);
        if ((var_r5 != NULL) && ((u32) *var_r5 == (u32) M2C_FIELD(self, u32 *, 0x104))) {

        } else {
            var_r5 = NULL;
        }
        if (var_r5 != NULL) {
            M2C_FIELD(self, f32 *, 0xC0) = (f32) (M2C_FIELD(self, f32 *, 0xC0) - lbl_80385B08);
            if (!(M2C_FIELD(self, f32 *, 0xC0) > lbl_16_rodata_23C)) {
                fn_8015D214((s32) (var_r5 + 0x40));
                fn_8015EA1C(&arg_sp30, self + ((M2C_FIELD(self, s32 *, 0xC8) * 0xC) + 0xD0), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
                arg_sp20 = 0;
                arg_sp24 = -1;
                fn_800D335C((u32) &arg_sp18, (u32) &arg_sp20, (u32) self, 0x230U, (u32) (self + ((M2C_FIELD(self, s32 *, 0xC8) * 0xC) + 0xD0)), 0U, 0U, 1U, lbl_16_rodata_240);
                fn_8009145C(0x3AU, (u32) (self + ((M2C_FIELD(self, s32 *, 0xC8) * 0xC) + 0xD0)), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_16_rodata_244, lbl_16_rodata_23C);
                arg_sp10 = arg_sp20;
                arg_sp14 = arg_sp24;
                fn_800D2D78(&arg_sp10, (s32) (self + 0x70));
                M2C_FIELD(self, f32 *, 0xC0) = (f32) ((lbl_16_rodata_24C * (f32) fn_800203E4(0x64)) + lbl_16_rodata_248);
                M2C_FIELD(self, s32 *, 0xC8) = (s32) (M2C_FIELD(self, s32 *, 0xC8) + 1);
            }
        }
    }
}
