#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80146830(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8014683C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80149C6C(M2C_UNK);
extern "C" M2C_UNK fn_80149CDC(M2C_UNK);
extern "C" M2C_UNK fn_80149D28(M2C_UNK);
extern "C" M2C_UNK fn_8014A9E0(M2C_UNK);
extern "C" M2C_UNK fn_8014AA4C(M2C_UNK);
extern "C" M2C_UNK fn_8014AA98(M2C_UNK);
extern "C" M2C_UNK fn_8014AEC0(M2C_UNK);
extern "C" M2C_UNK fn_8014B108(M2C_UNK);
extern "C" M2C_UNK fn_8014B158(M2C_UNK);
extern "C" M2C_UNK fn_8014B788(M2C_UNK);
extern "C" M2C_UNK fn_8014BA50(void *);
extern "C" M2C_UNK fn_8014BA98(M2C_UNK);
extern "C" M2C_UNK fn_8018A20C(M2C_UNK);
extern "C" M2C_UNK fn_8018CE8C(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_8014B5B8();
extern "C" u32 fn_8014B268();
extern "C" u32 fn_80149DA0();
extern "C" u32 fn_8014AB0C();

__declspec(section ".data") extern M2C_UNK lbl_80333AB8;
extern "C" M2C_UNK lbl_80386B38;

extern "C" u32 fn_80191224(u32 arg0) {
    s32 temp_r0;
    u32 temp_ret;
    void *__restrict temp_r3;
    void *__restrict temp_r3_2;
    void *__restrict temp_r4;
    void *__restrict temp_r4_2;

    /* add `extern f32 fn_8018A20C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8018A20C((s32) (u8) arg0);
    temp_r3 = (void *)(temp_ret);
    fn_8018CE8C(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r0 = M2C_FIELD(temp_r3, s32 *, 8);
    switch (temp_r0) {                              /* irregular */
    case 0:
        M2C_FIELD(&lbl_80333AB8, s8 *, 0x13C) = 0;
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x140) = (f32) M2C_FIELD(temp_r3, f32 *, 0xC);
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x144) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x148) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x14C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
        M2C_FIELD(&lbl_80333AB8, f32 *, 0x150) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
        if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 0) == 1) {
            fn_80146830(0, (M2C_UNK)((void *)(M2C_UNK)(0)) );
            fn_80149CDC( (M2C_UNK)((u32) ((u8 *)&lbl_80333AB8 + 0x154)) );
        }
        if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 0) != 0) {
            fn_8014A9E0((u32) &lbl_80333AB8);
            fn_80146830((s32) fn_8014AB0C, (M2C_UNK)((void *)(M2C_UNK)((s32) &lbl_80333AB8)) );
        } else {
            fn_8014AA98((u32) &lbl_80333AB8);
        }
        M2C_FIELD(&lbl_80386B38, s32 *, 0) = 0;
        fn_8018CE8C( (f32)(M2C_ERROR(/* Read from unset register $f1 */)) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        break;
    case 1:
        temp_r3_2 = (u8 *)&lbl_80333AB8 + 0x154;
        M2C_FIELD(temp_r3_2, s8 *, 0x1C4) = 0;
        M2C_FIELD(temp_r3_2, f32 *, 0x1C8) = (f32) M2C_FIELD(temp_r3, f32 *, 0xC);
        M2C_FIELD(temp_r3_2, f32 *, 0x1CC) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
        M2C_FIELD(temp_r3_2, f32 *, 0x1D0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
        M2C_FIELD(temp_r3_2, f32 *, 0x1D4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
        M2C_FIELD(temp_r3_2, f32 *, 0x1D8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
        M2C_FIELD(temp_r3_2, f32 *, 0x1DC) = (f32) M2C_FIELD(temp_r3, f32 *, 0x20);
        if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 0) == 0) {
            fn_80146830(0, (M2C_UNK)((void *)(M2C_UNK)(0)) );
            fn_8014AA4C((u32) &lbl_80333AB8);
        }
        if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 0) != 1) {
            fn_80149C6C( (M2C_UNK)((u32) ((u8 *)&lbl_80333AB8 + 0x154)) );
            fn_80146830((s32) fn_80149DA0, (M2C_UNK)((s32) ((u8 *)&lbl_80333AB8 + 0x154)) );
        } else {
            fn_80149D28( (M2C_UNK)((u32) ((u8 *)&lbl_80333AB8 + 0x154)) );
        }
        M2C_FIELD(&lbl_80386B38, s32 *, 0) = 1;
        fn_8018CE8C( (f32)(M2C_ERROR(/* Read from unset register $f1 */)) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        break;
    case 2:
        temp_r4 = (u8 *)&lbl_80333AB8 + 0x334;
        M2C_FIELD(temp_r4, f32 *, 0x90) = (f32) M2C_FIELD(temp_r3, f32 *, 0xC);
        M2C_FIELD(temp_r4, f32 *, 0x94) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
        M2C_FIELD(temp_r4, f32 *, 0x98) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
        if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 4) == 3) {
            fn_8014683C(0, (M2C_UNK)((void *)(M2C_UNK)(0)) );
            fn_8014B108( (M2C_UNK)((u32) ((u8 *)&lbl_80333AB8 + 0x334)) );
        }
        if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 4) != 2) {
            fn_8014AEC0( (M2C_UNK)((u32) ((u8 *)&lbl_80333AB8 + 0x334)) );
            fn_8014683C((s32) fn_8014B268, (M2C_UNK)((s32) ((u8 *)&lbl_80333AB8 + 0x334)) );
        } else {
            fn_8014B158( (M2C_UNK)((u32) ((u8 *)&lbl_80333AB8 + 0x334)) );
        }
        M2C_FIELD(&lbl_80386B38, s32 *, 4) = 2;
        fn_8018CE8C( (f32)(M2C_ERROR(/* Read from unset register $f1 */)) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        break;
    case 3:
        temp_r4_2 = (u8 *)&lbl_80333AB8 + 0x3D0;
        M2C_FIELD(temp_r4_2, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r3, f32 *, 0xC);
        M2C_FIELD(temp_r4_2, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
        M2C_FIELD(temp_r4_2, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
        M2C_FIELD(temp_r4_2, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
        M2C_FIELD(temp_r4_2, f32 *, 0x4C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
        M2C_FIELD(temp_r4_2, f32 *, 0x50) = (f32) M2C_FIELD(temp_r3, f32 *, 0x20);
        M2C_FIELD(temp_r4_2, s32 *, 0x54) = (s32) M2C_FIELD(temp_r3, s32 *, 0x24);
        M2C_FIELD(temp_r4_2, s32 *, 0x58) = (s32) M2C_FIELD(temp_r3, s32 *, 0x28);
        M2C_FIELD(temp_r4_2, s32 *, 0x5C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2C);
        if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 4) == 2) {
            fn_8014683C(0, (M2C_UNK)((void *)(M2C_UNK)(0)) );
            fn_8014BA98( (M2C_UNK)((u32) ((u8 *)&lbl_80333AB8 + 0x3D0)) );
        }
        if ((s32) M2C_FIELD(&lbl_80386B38, s32 *, 4) != 3) {
            fn_8014BA50((u8 *)&lbl_80333AB8 + 0x3D0);
            fn_8014683C((s32) fn_8014B5B8, (M2C_UNK)((s32) ((u8 *)&lbl_80333AB8 + 0x3D0)) );
        } else {
            fn_8014B788( (M2C_UNK)((u32) ((u8 *)&lbl_80333AB8 + 0x3D0)) );
        }
        M2C_FIELD(&lbl_80386B38, s32 *, 4) = 3;
        fn_8018CE8C( (f32)(M2C_ERROR(/* Read from unset register $f1 */)) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        break;
    }
    return 0U;
}
