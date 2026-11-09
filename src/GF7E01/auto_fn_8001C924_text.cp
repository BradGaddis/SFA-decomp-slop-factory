#include "types.h"

extern "C" {

extern void *memset(void *dst, s32 val, u32 n);
extern u32 fn_801FA8E4(u32 arg0, u32 arg1, s32 arg2, s32 arg3);
__declspec(section ".data") extern u8 lbl_802A2A38;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern s32 lbl_80385C80;
extern s32 lbl_80385C84;

u32 fn_8001C924(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));


    s32 var_r5;
    s32 var_r6;
    u8 *var_r4;
    u8 *var_r7;
    u8 temp_r3;

    if ((s32) arg0 < -2) {
        goto block_2;
    }
    if ((s32) arg0 < 0x14) {
        goto block_3;
    }
block_2:
    return 0U;
block_3:
    memset(&lbl_802A2A38, 0, 0x11);
    if ((s32) arg0 >= 0) {
        goto block_5;
    }
    fn_801FA8E4((u32) &lbl_802A2A38, lbl_80385C84 + ((-1 - arg0) * 0x1B4), ((s32)0), ((s32)0));
    goto block_11;
block_5:
    var_r5 = 6;
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        goto block_7;
    }
    var_r5 = 0xC;
block_7:
    var_r6 = 0;
    var_r7 = &lbl_802A2A38;
    var_r4 = (unsigned char *) (lbl_80385C80 + (arg0 * 0x1B4));
    goto loop_9;
block_8:
    var_r6 += 1;
loop_9:
    if (var_r6 >= var_r5) {
        goto block_11;
    }
    temp_r3 = *var_r4;
    var_r4 += 1;
    *var_r7 = temp_r3;
    var_r7 += 1;
    if ((s8) temp_r3 != 0) {
        goto block_8;
    }
block_11:
    return (u32) &lbl_802A2A38;
}

}
