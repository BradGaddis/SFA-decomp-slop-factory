#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800A0984(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" f32 lbl_80385AF8;
extern "C" f32 lbl_80387A98;
extern "C" const f32 lbl_80387AAC;
extern "C" const f32 lbl_80387AB0;
extern "C" f32 lbl_80387AB4;
extern "C" f32 lbl_80387AC4;
extern "C" const f32 lbl_80387AE4;

extern "C" u32 fn_80058A14(u32 arg0) {
    s32 temp_r0;
    s32 temp_r3;
    u32 temp_r30;
    u32 var_r3;
    void *temp_r31;

    var_r3 = arg0;
    temp_r30 = var_r3;
    temp_r0 = M2C_FIELD(var_r3, s32 *, 0x34);
    temp_r31 = M2C_FIELD(var_r3, void **, 0x10);
    switch (temp_r0) {                              /* irregular */
    case 0:
        M2C_FIELD(temp_r30, s32 *, 0xE4) = 0;
        M2C_FIELD(temp_r30, s32 *, 0xE8) = 0;
        M2C_FIELD(temp_r30, f32 *, 0xCC) = (f32) lbl_80387A98;
        M2C_FIELD(temp_r31, s32 *, 0x40) = 0;
        var_r3 = (u32) M2C_FIELD(temp_r30, s32 *, 0x34);
        M2C_FIELD(temp_r30, u32 *, 0x34) = (u32) (var_r3 + 1);
        break;
    case 1:
        var_r3 = (u32) &lbl_802A2B60;
        if (!(M2C_FIELD((u32) &lbl_802A2B60, u16 *, 0x148) & 0x100)) {
            if ((fn_800A0984(M2C_FIELD(temp_r30, u32 *, 0xE0), 8U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0) || (fn_800A0984(M2C_FIELD(temp_r30, u32 *, 0xE0), 4U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0)) {
                M2C_FIELD(temp_r30, s32 *, 0xE8) = 0;
                M2C_FIELD(temp_r30, s32 *, 0xE4) = (s32) (1 - M2C_FIELD(temp_r30, s32 *, 0xE4));
            }
            temp_r3 = M2C_FIELD(temp_r30, s32 *, 0xE8) + (s32) (lbl_80387AB0 * (lbl_80387AB4 / lbl_80385AF8));
            M2C_FIELD(temp_r30, s32 *, 0xE8) = temp_r3;
            M2C_FIELD(temp_r30, f32 *, 0xCC) = (f32) ((lbl_80387AAC * fn_8015EFD0(temp_r3)) + lbl_80387AAC);
            var_r3 = M2C_FIELD(((u8 *)&lbl_8029A8B0 + (M2C_FIELD(temp_r30, u32 *, 0xE0) * 0x98)), u32 *, 0x10);
            if ((var_r3 & 0x100) && ((s32) M2C_FIELD(temp_r30, s32 *, 0xE4) == 1)) {
                M2C_FIELD(temp_r30, f32 *, 0xCC) = (f32) lbl_80387AAC;
                M2C_FIELD(temp_r31, s32 *, 0x38) = 0;
                M2C_FIELD(temp_r31, s32 *, 0x44) = 1;
                var_r3 = M2C_FIELD(temp_r30, u32 *, 0x34);
                M2C_FIELD(temp_r30, u32 *, 0x34) = (u32) (var_r3 + 1);
            } else if (var_r3 & 0x1300) {
                M2C_FIELD(temp_r31, s32 *, 0x3C) = 1;
            }
        }
        break;
    case 2:
        M2C_FIELD(temp_r31, s32 *, 0x40) = 1;
        var_r3 = (u32) &lbl_802A2B60;
        if (!(M2C_FIELD((u32) &lbl_802A2B60, u16 *, 0x148) & 0x100)) {
            if ((fn_800A0984(M2C_FIELD(temp_r30, u32 *, 0xE0), 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0) || (fn_800A0984(M2C_FIELD(temp_r30, u32 *, 0xE0), 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */)) != 0)) {
                M2C_FIELD(temp_r31, s32 *, 0x44) = (s32) (1 - M2C_FIELD(temp_r31, s32 *, 0x44));
            }
            var_r3 = M2C_FIELD(((u8 *)&lbl_8029A8B0 + (M2C_FIELD(temp_r30, u32 *, 0xE0) * 0x98)), u32 *, 0x10);
            if ((var_r3 & 0x100) && ((s32) M2C_FIELD(temp_r31, s32 *, 0x44) == 0)) {
                var_r3 = (u32) &lbl_802A2B60;
                M2C_FIELD((u32) &lbl_802A2B60, s8 *, 0x14C) = 1;
            } else if (var_r3 & 0x1300) {
                var_r3 = 1;
                M2C_FIELD(temp_r31, s32 *, 0x38) = 1;
                M2C_FIELD(temp_r30, u32 *, 0x34) = 0U;
            }
        }
        break;
    }
    M2C_FIELD(temp_r30, f32 *, 0x40) = (f32) M2C_FIELD(temp_r31, f32 *, 0x48);
    M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) M2C_FIELD(temp_r31, f32 *, 0x4C);
    M2C_FIELD(temp_r30, f32 *, 0x90) = (f32) M2C_FIELD(temp_r31, f32 *, 0x48);
    M2C_FIELD(temp_r30, f32 *, 0x94) = (f32) ((lbl_80387AE4 * (f32) M2C_FIELD(temp_r30, s32 *, 0xE4)) + (M2C_FIELD(temp_r31, f32 *, 0x4C) - lbl_80387AC4));
    return var_r3;
}
