#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80012900(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800131C4(void *, void *, void *);
extern "C" M2C_UNK fn_80013454(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003C754(void *, void *);
extern "C" M2C_UNK fn_8004059C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040898(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040BC0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040EE0(void *);

extern "C" const f32 lbl_80387608;
extern "C" f32 lbl_8038760C;

extern "C" void fn_80041BC8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    u32 sp24;
    s16 temp_r29_2;
    u32 sp48;
    u32 sp44;
    s32 spA4;
    s32 spA0;
    M2C_UNK sp70;
    s16 temp_r31;
    f32 sp40;
    M2C_UNK sp34;
    M2C_UNK sp28;
    f32 sp1C;
    f32 sp18;
    s32 sp14;
    s32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    u32 sp20;
    M2C_UNK sp4C;
    s16 temp_r3;
    s32 temp_ret;
    void *temp_r29;

    /* add `extern f32 fn_80040EE0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_80040EE0((void *) arg0);
    if (temp_ret != 0U) {
        temp_r29 = M2C_FIELD(arg0, void **, 0x80);
        fn_80013454(M2C_BITWISE(f32, fn_80013454(M2C_BITWISE(f32, temp_ret), 0, 0, 0, 0, 0)), 0, 0, 0, 0, 0);
        temp_r3 = M2C_FIELD(temp_r29, s16 *, 0x154);
        temp_r31 = M2C_FIELD(temp_r29, s16 *, 0x158) + M2C_FIELD(temp_r29, s16 *, 0x1EA);
        spA4 = temp_r3 ^ 0x80000000;
        spA0 = 0x43300000;
        sp8 = 0;
        spC = 0;
        spA = (s32) ((lbl_8038760C * (f32) M2C_FIELD(temp_r29, s16 *, 0x1E8)) + (f32) M2C_FIELD(temp_r29, s16 *, 0x156)) + 0x8000;
        temp_r29_2 = (s16) ((lbl_80387608 * (f32) M2C_FIELD(temp_r29, s16 *, 0x1E6)) + (f32) temp_r3);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x74) != 0U) {
            M2C_FIELD(arg0, f32 *, 0x2B8) = sp40;
            M2C_FIELD(arg0, f32 *, 0x2BC) = sp44;
            M2C_FIELD(arg0, f32 *, 0x2C0) = sp48;
            M2C_FIELD(arg0, u32 *, 0x74) = 0U;
        }
        fn_80040BC0(arg0 + 0x110, 0);
        fn_8004059C(arg0 + 0x17C, 0U);
        fn_8001295C((s32) &sp70, (s32) &sp8, 4);
        fn_80012900((u32) &sp4C, (u32) &sp8, 4U);
        fn_800131C4(&sp34, (void *)(M2C_UNK)(arg0 + 0x2B8) , &sp4C);
        fn_800131C4(&sp28, &sp40, &sp4C);
        fn_80040898((u32) &sp28, (u32) &sp34, (u32) &sp28, arg0 + 0x17C, 0, 0, 0, 0, 0);
        fn_800131C4( (void *)(M2C_UNK)(arg0 + 0x2B8) , &sp28, &sp70);
        fn_800131C4(&sp1C, (void *)(M2C_UNK)(arg0 + 0x110) , &sp70);
        sp10 = spA + M2C_FIELD(arg0, s32 *, 0x11C);
        temp_f31 = M2C_FIELD(arg0, f32 *, 0x2B8) + sp1C;
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x2BC) + sp20;
        sp14 = temp_r29_2 + M2C_FIELD(arg0, s32 *, 0x120);
        temp_f29 = M2C_FIELD(arg0, f32 *, 0x2C0) + sp24;
        sp18 = M2C_FIELD(arg0, f32 *, 0x124);
        fn_8003C754(&sp1C, &sp10);
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (temp_f31 + sp1C);
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (temp_f30 + sp20);
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) (temp_f29 + sp24);
        M2C_FIELD(arg0, s32 *, 0x50) = (s32) -sp14;
        M2C_FIELD(arg0, s32 *, 0x54) = sp10;
        M2C_FIELD(arg0, s32 *, 0x58) = (s32) temp_r31;
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
    }
}
