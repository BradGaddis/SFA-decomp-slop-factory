#include "types.h"
extern u32 sp24;
extern u32 sp20;

u32 fn_8004321C(u32 arg0) {
    M2C_UNK sp64;
    M2C_UNK sp40;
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
    s16 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_r3;
    void __restrict[0] temp_r6;

    var_r3 = fn_80040EE0((void *) arg0);
    if ((u32) var_r3 != 0U) {
        fn_80040BC0(arg0 + 0x110, 0);
        fn_8004059C(arg0 + 0x17C, 0U);
        sp8 = 0;
        spC = 0;
        spA = M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 4) + 0x8000;
        fn_8001295C((u32) &sp64, (u32) &sp8, 4U);
        temp_f1 = M2C_BITWISE(f32, fn_800131C4(M2C_BITWISE(f32, fn_80012900((u32) &sp40, (u32) &sp8, 4U)), M2C_ERROR(/* Read from unset register $f2 */)));
        temp_r6 = M2C_FIELD(arg0, void **, 0x84);
        sp28 = M2C_FIELD(temp_r6, f32 *, 0);
        sp2C = M2C_FIELD(temp_r6, f32 *, 4);
        sp30 = M2C_FIELD(temp_r6, f32 *, 8);
        fn_800131C4(M2C_BITWISE(f32, fn_800131C4(M2C_BITWISE(f32, fn_80040898((u32) &sp28, (u32) &sp34, (u32) &sp28, arg0 + 0x17C, M2C_BITWISE(f32, fn_800131C4(temp_f1, M2C_ERROR(/* Read from unset register $f2 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))), M2C_ERROR(/* Read from unset register $f2 */))), M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2B8) + sp1C);
        M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2BC) + sp20);
        M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C0) + sp24);
        sp10 = M2C_FIELD + spA(arg0, s32 *, 0x11C);
        sp14 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 0) + M2C_FIELD(arg0, s32 *, 0x120);
        sp18 = M2C_FIELD(arg0, f32 *, 0x124);
        fn_8003C754(&sp1C, &sp10);
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C4) + sp1C);
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C8) + sp20);
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2CC);
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) (temp_f1_2 + sp24);
        M2C_FIELD(arg0, s32 *, 0x50) = (s32) -sp14;
        M2C_FIELD(arg0, s32 *, 0x54) = sp10;
        M2C_FIELD(arg0, s32 *, 0x58) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 8);
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
        var_r3 = fn_80040028(arg0, 0U, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    }
    return (u32) var_r3;
}
