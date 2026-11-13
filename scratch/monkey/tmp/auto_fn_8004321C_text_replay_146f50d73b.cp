#pragma ppc_unroll_factor_limit 1
#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80012900(M2C_UNK, void *, M2C_UNK);
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800131C4(void *, void *, void *);
extern "C" M2C_UNK fn_8003C754(void *, void *);
extern "C" M2C_UNK fn_80040028(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8004059C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040898(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040BC0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80040EE0(void *);

extern "C" u32 fn_8004321C(u32 arg0) {
    u16 s0;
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
    s32 var_r3;
    void *temp_r6;

    u8 *sp24;
    u8 *sp20;
    var_r3 = fn_80040EE0((void *) arg0);
    if ((u32) var_r3 == 0U) {
        goto block_2;
    }
    fn_80040BC0(arg0 + 0x110, 0);
    fn_8004059C(arg0 + 0x17C, 0U);
    sp8 = 0;
    spC = 0;
    spA = M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 4) + 0x8000;
    fn_8001295C((s32) &sp64, (s32) &sp8, 4);
    fn_80012900((s32) &sp40, &sp8, 4);
    fn_800131C4(&sp34, (void *)(M2C_UNK)(arg0 + 0x2B8) , &sp40);
    temp_r6 = M2C_FIELD(arg0, void **, 0x84);
    sp28 = M2C_FIELD(temp_r6, f32 *, 0);
    sp2C = M2C_FIELD(temp_r6, f32 *, 4);
    sp30 = M2C_FIELD(temp_r6, f32 *, 8);
    fn_800131C4(&sp28, &sp28, &sp40);
    fn_80040898((u32) &sp28, (u32) &sp34, (u32) &sp28, arg0 + 0x17C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800131C4( (void *)(M2C_UNK)(arg0 + 0x2B8) , &sp28, &sp64);
    fn_800131C4(&sp1C, (void *)(M2C_UNK)(arg0 + 0x110) , &sp64);
    M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2B8) + sp1C);
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2BC) + (u32) sp20);
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C0) + (u32) sp24);
    sp10 = spA + M2C_FIELD(arg0, s32 *, 0x11C);
    sp14 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 0) + M2C_FIELD(arg0, s32 *, 0x120);
    sp18 = M2C_FIELD(arg0, f32 *, 0x124);
    fn_8003C754(&sp1C, &sp10);
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C4) + sp1C);
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C8) + (u32) sp20);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2CC);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (temp_f1 + (u32) sp24);
    M2C_FIELD(arg0, s32 *, 0x50) = (s32) -sp14;
    M2C_FIELD(arg0, s32 *, 0x54) = sp10;
    M2C_FIELD(arg0, s32 *, 0x58) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
    var_r3 = fn_80040028(arg0, 0U, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_2:
    return (u32) var_r3;
}
