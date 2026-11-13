#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001747C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8008B614(M2C_UNK, M2C_UNK);

extern "C" u8 *lbl_80385EEC;
extern "C" const f32 lbl_8038850C;
extern "C" f32 lbl_80388530;

extern "C" u32 fn_8008C074(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    f32 var_f1;
    void *temp_r8;
    void *temp_r7;
    u32 b0;

    var_f1 = farg0;
    if ((void *) lbl_80385EEC != NULL) {
        temp_r8 = M2C_FIELD(lbl_80385EEC, void **, 0x3C);
        if (temp_r8 != NULL) {
            temp_r7 = lbl_80385EEC + 0x84;
            if (arg0 != 0) {
                M2C_FIELD(lbl_80385EEC, s16 *, 0x84) = (s16) M2C_FIELD(arg0, s16 *, 0);
                M2C_FIELD(temp_r7, s16 *, 2) = (s16) M2C_FIELD(arg0, s16 *, 2);
                M2C_FIELD(temp_r7, s16 *, 4) = (s16) M2C_FIELD(arg0, s16 *, 4);
            } else {
                M2C_FIELD(lbl_80385EEC, s16 *, 0x84) = (s16) M2C_FIELD(temp_r8, s16 *, 0x11C);
                M2C_FIELD(temp_r7, s16 *, 2) = (s16) M2C_FIELD(temp_r8, s16 *, 0x11E);
                M2C_FIELD(temp_r7, s16 *, 4) = (s16) M2C_FIELD(temp_r8, s16 *, 0x120);
            }
            if (arg1) {
                M2C_FIELD(temp_r7, s32 *, 8) = (s32) M2C_FIELD(arg1, s32 *, 0);
                M2C_FIELD(temp_r7, s32 *, 0xC) = (s32) M2C_FIELD(arg1, s32 *, 4);
                M2C_FIELD(temp_r7, s32 *, 0x10) = (s32) M2C_FIELD(arg1, s32 *, 8);
                M2C_FIELD(temp_r7, s32 *, 0x14) = (s32) M2C_FIELD(arg1, s32 *, 0xC);
                M2C_FIELD(temp_r7, s32 *, 0x18) = (s32) M2C_FIELD(arg1, s32 *, 0x10);
                M2C_FIELD(temp_r7, s32 *, 0x1C) = (s32) M2C_FIELD(arg1, s32 *, 0x14);
            } else {
                M2C_FIELD(temp_r7, s32 *, 8) = (s32) M2C_FIELD(temp_r8, s32 *, 0x38);
                M2C_FIELD(temp_r7, s32 *, 0xC) = (s32) M2C_FIELD(temp_r8, s32 *, 0x3C);
                M2C_FIELD(temp_r7, s32 *, 0x10) = (s32) M2C_FIELD(temp_r8, s32 *, 0x40);
                M2C_FIELD(temp_r7, s32 *, 0x14) = (s32) M2C_FIELD(temp_r8, s32 *, 0x44);
                M2C_FIELD(temp_r7, s32 *, 0x18) = (s32) M2C_FIELD(temp_r8, s32 *, 0x48);
                M2C_FIELD(temp_r7, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r8, s32 *, 0x4C);
            }
            if (arg2) {
                M2C_FIELD(temp_r7, f32 *, 0x20) = (f32) M2C_FIELD(arg2, f32 *, 0);
                M2C_FIELD(temp_r7, f32 *, 0x24) = (f32) M2C_FIELD(arg2, f32 *, 4);
                M2C_FIELD(temp_r7, f32 *, 0x28) = (f32) M2C_FIELD(arg2, f32 *, 8);
            } else {
                M2C_FIELD(temp_r7, f32 *, 0x20) = (f32) M2C_FIELD(temp_r8, f32 *, 0x50);
                M2C_FIELD(temp_r7, f32 *, 0x24) = (f32) M2C_FIELD(temp_r8, f32 *, 0x54);
                M2C_FIELD(temp_r7, f32 *, 0x28) = (f32) M2C_FIELD(temp_r8, f32 *, 0x58);
            }
            if (arg3 != 0) {
                M2C_FIELD(temp_r7, f32 *, 0x2C) = (f32) M2C_FIELD(arg3, f32 *, 0);
                M2C_FIELD(temp_r7, f32 *, 0x30) = (f32) M2C_FIELD(arg3, f32 *, 4);
                M2C_FIELD(temp_r7, f32 *, 0x34) = (f32) M2C_FIELD(arg3, f32 *, 8);
                M2C_FIELD(temp_r7, f32 *, 0x38) = (f32) M2C_FIELD(arg3, f32 *, 0xC);
            } else {
                M2C_FIELD(temp_r7, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r8, f32 *, 0xD4);
                M2C_FIELD(temp_r7, f32 *, 0x30) = (f32) M2C_FIELD(temp_r8, f32 *, 0xD8);
                M2C_FIELD(temp_r7, f32 *, 0x34) = (f32) M2C_FIELD(temp_r8, f32 *, 0xDC);
                M2C_FIELD(temp_r7, f32 *, 0x38) = (f32) M2C_FIELD(temp_r8, f32 *, 0xE0);
            }
            M2C_FIELD(temp_r7, f32 *, 0x3C) = var_f1;
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (var_f1 == lbl_8038850C) {
                M2C_FIELD(temp_r7, f32 *, 0x3C) = (f32) lbl_80388530;
                var_f1 = M2C_BITWISE(f32, fn_8008B614((u32) temp_r8, (u32) temp_r7));
            }
            return fn_8001747C(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        }
        return fn_8001747C(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    }
    return fn_8001747C(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
}
