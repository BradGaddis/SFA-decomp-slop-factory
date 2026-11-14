#include "types.h"

extern M2C_UNK fn_80011CCC();          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802BD0EC;
extern u32 lbl_80385DCC;
extern s32 lbl_80385DE4;

extern s16 lbl_80385E6C;
extern s16 lbl_80385E6E;
extern f32 lbl_80385E70;
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern f32 lbl_80387ED4;
extern f32 lbl_80387ED8;

    extern M2C_UNK lbl_80385E40;
    extern M2C_UNK fn_8006DFFC;
u32 fn_8006A884(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    f32 temp_f3;
    u32 var_r3;

    *((s32 *) &var_r3) = arg0;
    if ((s32) var_r3 == 2) {
    return var_r3;
    }
    if ((s32) var_r3 >= 2) {
        goto block_3;
    }
    return var_r3;
block_3:
    if ((s32) var_r3 >= 4) {
        goto block_16;
    }
    goto block_6;
block_5:
    fn_80011CCC(&arg_sp10, &lbl_802BD0EC);
    return fn_8007017C(lbl_80385DCC, arg1, (u32) &arg_sp10, lbl_80387DE8);
block_6:
    if ((s32) arg1 >= 0x18) {
        goto block_11;
    }
    if ((s32) arg1 == 0x15) {
        goto block_13;
    }
    if ((s32) arg1 >= 0x15) {
        goto block_14;
    }
    if ((s32) arg1 >= 0x14) {
        goto block_15;
    }
    goto block_13;
block_11:
    if ((s32) arg1 >= 0x24) {
        goto block_13;
    }
    if ((s32) arg1 >= 0x21) {
        goto block_16;
    }
block_13:
    return fn_8006F414(lbl_80385DCC, arg1, (u32) &lbl_802BD0EC, lbl_80387DE8, farg1);
block_14:
  lbl_80385E78 = lbl_80387ED8;
     temp_f3 = __fres(lbl_80387ED4);
    *((s32 *) &lbl_80385E40) = fn_8006DFFC;
    lbl_80385E74 = lbl_80387DEC;
    lbl_80385E70 = lbl_80387DEC;
    lbl_80385E6E = 0x5000;
    lbl_80385E6C = (s16) ((f32) lbl_80385DE4 * temp_f3);
    return fn_8006F414(lbl_80385DCC, arg1, (u32) &lbl_802BD0EC, lbl_80387DE8, lbl_80387DEC);
block_15:
    /* add `extern f32 fn_8006E888(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8006E888(arg1, 0x3BEU, 0x3BFU, 0U);
block_16:
        goto block_5;
}
