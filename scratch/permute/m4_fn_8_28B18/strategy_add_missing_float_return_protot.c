#include "types.h"

void *fn_8_3A2C0(s32, u32 *);                       /* extern */
extern M2C_UNK fn_8_3A820();            /* extern */
extern M2C_UNK fn_8_3B378();          /* extern */
extern M2C_UNK fn_8_42200();                     /* extern */
extern M2C_UNK fn_8_42C08();     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_13A4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FF0;

void fn_8_28B18(s32 arg0, void *arg1) {
    u32 sp28;
    u32 sp24;
    u32 sp20;
    void *sp1C;
    void *sp18;
    void *sp14;
    u32 sp10;
    void *spC;
    void *sp8;
    s32 temp_r5;
    u32 temp_r0;
    u32 temp_r30;

    sp8 = arg1;
    fn_8_3A820(&sp20, arg0 + 0x150, &sp8);
    sp28 = sp20;
    if (sp20 == (u32) (arg0 + 0x154)) {
        goto block_6;
    }
    temp_r0 = M2C_FIELD(sp8, u32 *, 0x14);
    sp24 = temp_r0;
    if (temp_r0 == 0U) {
        goto block_5;
    }
    /* add `extern f32 fn_801EF850(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r30 = fn_801EF850(M2C_FIELD(fn_8_3A2C0(arg0 + 0x150, &sp24), u32 *, 0x14), 0U, (u32) &lbl_8_data_13A4, (u32) &lbl_8_data_FF0, 0U);
    sp14 = sp8;
    fn_8_3B378(&sp1C, temp_r30 + 0x2C, &sp14);
    sp18 = sp1C;
    if ((u32) sp1C == (u32) (temp_r30 + 0x30)) {
        goto block_4;
    }
    temp_r5 = M2C_FIELD(temp_r30, s32 *, 0x28);
    M2C_FIELD(temp_r5 + (M2C_FIELD(sp1C, s32 *, 0x10) * 4), M2C_UNK *, 0) = 0;
    spC = sp1C;
    fn_8_42C08(temp_r30 + 0x2C, &spC, temp_r5, 0);
block_4:
    M2C_FIELD(M2C_FIELD(temp_r30, void **, 0), M2C_UNK (**)(u32, s32), 0x44)(temp_r30, sp28 + 0x10);
block_5:
    sp10 = sp28;
    fn_8_42200(arg0 + 0x150, &sp10);
block_6:
    return;
}
