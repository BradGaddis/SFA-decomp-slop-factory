#include "types.h"

__declspec(section ".data") extern const f32 lbl_17_rodata_104;
__declspec(section ".data") extern f32 lbl_17_rodata_1F4;
__declspec(section ".data") extern f32 lbl_17_rodata_1F8;
__declspec(section ".data") extern f32 lbl_17_rodata_1FC;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern const f32 lbl_17_rodata_C8;
__declspec(section ".data") extern const f32 lbl_17_rodata_CC;
__declspec(section ".data") extern f32 lbl_17_rodata_E0;
extern f32 lbl_80385B00;
extern volatile f32 lbl_80385B08;

void fn_17_9B88(void const *arg0, void *arg3) {
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_ret;
    f32 var_f2;
    s32 temp_r3;
    void *temp_r5;
    void *var_r6;

    var_r6 = arg3;
    temp_r5 = M2C_FIELD(arg0, void **, 0x100);
    if ((u8) M2C_FIELD(temp_r5, u8 *, 0x1FF) == 2) {
        if ((u8) M2C_FIELD(temp_r5, u8 *, 0x20C) != 0) {
            var_f2 = lbl_17_rodata_C0;
            M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) - lbl_17_rodata_1F4);
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x118);
            if (var_f2 > temp_f0) {

            } else {
                var_f2 = temp_f0;
            }
            M2C_FIELD(arg0, f32 *, 0x118) = var_f2;
        } else {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x118);
            if (temp_f2 < lbl_17_rodata_1F8) {
                M2C_FIELD(arg0, f32 *, 0x118) = (f32) (temp_f2 + lbl_17_rodata_1FC);
                if (M2C_FIELD(arg0, f32 *, 0x118) > lbl_17_rodata_1F8) {
                    M2C_FIELD(arg0, f32 *, 0x118) = (f32) lbl_17_rodata_1F8;
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s8 *, 0x23D) = 1;
                }
            }
        }
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) -((M2C_FIELD(arg0, f32 *, 0x118) * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x114));
        M2C_FIELD(arg0, f32 *, 0x114) = fn_8003C844((s32) &lbl_80385B00);
    } else {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
        switch (temp_r3) {                          /* irregular */
        case 0:
            if ((u8) M2C_FIELD(temp_r5, u8 *, 0x19C) != 0) {
                M2C_FIELD(arg0, s32 *, 0x34) = (s32) (temp_r3 + 1);
            }
            break;
        case 1:
            M2C_FIELD(temp_r5, f32 *, 0x1A0) = (f32) (M2C_FIELD(temp_r5, f32 *, 0x1A0) - lbl_80385B08);
            var_r6 = M2C_FIELD(arg0, void **, 0x100);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(var_r6, f32 *, 0x1A0) == lbl_17_rodata_C0) {
                M2C_FIELD(var_r6, f32 *, 0x1A0) = (f32) lbl_17_rodata_CC;
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s8 *, 0x19C) = 0;
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + lbl_17_rodata_104);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x110) == lbl_17_rodata_C8) {
                    M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_17_rodata_C0;
                }
                M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) - 1);
            }
            break;
        }
        /* add `extern f32 fn_8003C180(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_8003C180(1, (s32) &lbl_17_rodata_C0, (s32) &lbl_17_rodata_104, (s32) var_r6);
        M2C_FIELD(arg0, f32 *, 0x114) = temp_ret;
        M2C_FIELD(arg0, f32 *, 0x114) = fn_8003C844(M2C_BITWISE(s32, temp_ret));
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) -(s32) (lbl_17_rodata_E0 * M2C_FIELD(arg0, f32 *, 0x114));
}
