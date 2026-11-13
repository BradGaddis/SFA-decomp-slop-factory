#include "types.h"
extern u32 sp14;
extern u32 sp10;
extern u32 spC;

typedef struct S_fn_8_3258C_1 {
    void * f_000;
    u8 pad_004[0x24];
    s32 f_028;
    void * f_02C;
    u8 pad_030[0x4];
    void * f_034;
} S_fn_8_3258C_1;
extern void fn_8_27C08(s32, s32, s32, s32);
extern void fn_8_7634(s32, s32);

void fn_8_3258C(s32 arg0, void const *arg1) {
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp8;
    s32 temp_r31_2;
    void **temp_r31;
    void **temp_r3;
    void **temp_r4;
    void *temp_r6;

    temp_r6 = M2C_FIELD(arg1, void **, 0x34);
    temp_r4 = M2C_FIELD(temp_r6, void ***, 0);
    temp_r31 = M2C_FIELD(temp_r6, void ***, 8);
    M2C_FIELD(*temp_r4, M2C_UNK (**)(s32 *, void **, s32, void *), 0x54)(&sp8, temp_r4, M2C_FIELD(arg1, s32 *, 0x28), temp_r6);
    sp18 = sp8;
    sp1C = spC;
    sp20 = sp10;
    sp24 = sp14;
    temp_r31_2 = M2C_FIELD(*temp_r31, s32 (**)(void **, s32, s32, s32), 0x60)(temp_r31, sp10, spC, sp8);
    temp_r3 = M2C_FIELD(arg1, void ***, 0x2C);
    fn_8_27C08(M2C_FIELD(arg1, s32 *, 0x28), M2C_FIELD(*temp_r3, s32 (**)(void **), 0x28)(temp_r3), (s32) &sp18, temp_r31_2);
    fn_8_7634(arg0, 0);
}
