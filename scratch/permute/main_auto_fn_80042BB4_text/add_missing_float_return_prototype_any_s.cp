#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80012900(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800131C4(f32, M2C_UNK);
extern "C" M2C_UNK fn_8003C754(void *, void *);
extern "C" M2C_UNK fn_80040028(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8004059C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040898(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040BC0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040EE0(void *);

extern "C" u32 sp24;
extern "C" u32 sp20;

extern "C" u32 fn_80042BB4(u32 arg0) {
    M2C_UNK sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp1C;
    f32 sp18;
    s32 sp14;
    s32 sp10;
    s16 spC;
    s16 spA;
    u32 b0;
    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f29;
    s32 var_r3;
    void *__restrict temp_r6;
    s16 sp8;

    var_r3 = fn_80040EE0((void *) arg0);
    if ((u32) var_r3 != 0U) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x74) != 0U) {
            M2C_FIELD(arg0, s16 *, 0x318) = (s16) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 4) + 0x8000);
            sp8 = 0;
            spA = M2C_FIELD(arg0, s16 *, 0x318);
            spC = 0;
            fn_8001295C(arg0 + 0x2B8, (u32) &sp8, 4U);
            fn_80012900(arg0 + 0x2DC, (u32) &sp8, 4U);
            M2C_FIELD(arg0, f32 *, 0x300) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 0);
            M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 4);
            M2C_FIELD(arg0, f32 *, 0x308) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 8);
            M2C_FIELD(arg0, u32 *, 0x74) = 0U;
        }
        fn_80040BC0(arg0 + 0x110, 0);
        temp_f1 = M2C_BITWISE(f32, fn_800131C4(M2C_BITWISE(f32, fn_8004059C(arg0 + 0x17C, 0U)), M2C_ERROR(/* Read from unset register $f2 */)));
        temp_r6 = M2C_FIELD(arg0, void **, 0x84);
        sp28 = M2C_FIELD(temp_r6, f32 *, 0);
        sp2C = M2C_FIELD(temp_r6, f32 *, 4);
        sp30 = M2C_FIELD(temp_r6, f32 *, 8);
        fn_800131C4(M2C_BITWISE(f32, fn_800131C4(M2C_BITWISE(f32, fn_80040898((u32) &sp28, (u32) &sp34, (u32) &sp28, arg0 + 0x17C, M2C_BITWISE(f32, fn_800131C4( (f32)(temp_f1) , M2C_ERROR(/* Read from unset register $f2 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))), M2C_ERROR(/* Read from unset register $f2 */))), M2C_ERROR(/* Read from unset register $f2 */));
        sp10 = M2C_FIELD(arg0, s16 *, 0x318) + M2C_FIELD(arg0, s32 *, 0x11C);
        temp_f31 = M2C_FIELD(arg0, f32 *, 0x300) + sp1C;
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x304) + sp20;
        sp14 = M2C_FIELD(arg0, s32 *, 0x120);
        temp_f29 = M2C_FIELD(arg0, f32 *, 0x308) + sp24;
        sp18 = M2C_FIELD(arg0, f32 *, 0x124);
        fn_8003C754(&sp1C, &sp10);
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (temp_f31 + sp1C);
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (temp_f30 + sp20);
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) (temp_f29 + sp24);
        M2C_FIELD(arg0, s32 *, 0x50) = (s32) -sp14;
        M2C_FIELD(arg0, s32 *, 0x54) = sp10;
        M2C_FIELD(arg0, s32 *, 0x58) = 0;
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
        M2C_FIELD(arg0, f32 *, 0x30C) = (f32) M2C_FIELD(arg0, f32 *, 0x40);
        M2C_FIELD(arg0, f32 *, 0x310) = (f32) M2C_FIELD(arg0, f32 *, 0x44);
        M2C_FIELD(arg0, f32 *, 0x314) = (f32) M2C_FIELD(arg0, f32 *, 0x48);
        /* add `extern f32 fn_80040028(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_80040028(arg0, 0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    }
    return (u32) var_r3;
}
