#include "types.h"


typedef struct S0 { s32 f_000; s32 f_004; s32 f_008; s32 f_00C; s32 f_010; u32 *f_014; } S0;
typedef struct S1 { s32 f_000; s32 f_004; s32 f_008; s32 f_00C; } S1;
typedef struct S2 { u8 *f_000; s32 f_004; } S2;

S0 *fn_8_28ACC(S0 *__restrict arg0, S1 *__restrict arg1, S2 *__restrict arg2) {
    u32 *temp;
    arg0->f_000 = arg1->f_000;
    arg0->f_004 = arg1->f_004;
    arg0->f_008 = arg1->f_008;
    arg0->f_00C = arg1->f_00C;
    arg0->f_010 = (s32) arg2->f_000;
    arg0->f_014 = (u32 *) arg2->f_004;
    temp = arg0->f_014;
    if (temp) (*temp)++;
    return arg0;
}
