#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025EEA0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802DCB10;
extern s32 lbl_80385B14;
extern const f32 lbl_8038A0D8;
extern const f32 lbl_8038A0DC;
extern const f32 lbl_8038A0E0;
extern const f32 lbl_8038A0E4;
extern f32 lbl_8038A0E8;
extern const f32 lbl_8038A0EC;
extern const f32 lbl_8038A0F0;
extern f32 lbl_8038A0F4;
extern f32 lbl_8038A0F8;
extern const f32 lbl_8038A0FC;
extern f32 lbl_8038A100;
extern const f32 lbl_8038A104;
extern const f32 lbl_8038A108;
extern const f32 lbl_8038A10C;
extern const f32 lbl_8038A110;
extern f32 lbl_8038A114;
extern const f32 lbl_8038A118;
extern f32 lbl_8038A11C;
extern f32 lbl_8038A120;
extern f32 lbl_8038A124;

u32 fn_8010A85C(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x60))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x50))

    f32 temp_f1;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f25_4;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f31;
    s32 var_r29;
    u32 temp_r28;
    u32 var_r30;
    u32 var_r3;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;

  temp_r28 = var_r3;
     var_r3 = arg0;
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10) {
        goto block_14;
    }
    if ((s32) M2C_FIELD(temp_r28, s32 *, 0xA0) == 0) {
        goto block_14;
    }
    if ((s32) lbl_80385B14 > 4) {
        goto block_14;
    }
    var_r3 = (u32) &lbl_802DCB10;
    temp_f27 = lbl_8038A0DC;
    temp_f28 = lbl_8038A0E0;
    var_r30 = (u32) &lbl_802DCB10;
    var_r29 = 0;
    temp_f30 = lbl_8038A0D8;
    temp_f31 = lbl_8038A0E4;
    goto loop_13;
block_4:
    fn_8001DA20(0U, (u32) &arg_sp10);
    fn_8015E8A8(&arg_sp10, &arg_sp10, (void *) var_r30);
    fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_8015D1C4();
    fn_8015EB54(var_r30 + 0x10, var_r30, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    var_r3 = var_r29 ^ 0x80000000;
    temp_f26 = (temp_f27 * (temp_f28 * (f32) var_r29)) + temp_f30;
    if (!(M2C_FIELD(var_r30, f32 *, 0x18) < temp_f31)) {
        goto block_9;
    }
    temp_f1 = M2C_FIELD(var_r30, f32 *, 0x10);
    if (!(temp_f1 < lbl_8038A0E8)) {
        goto block_7;
    }
    temp_f25 = (lbl_8038A0F4 * (f32) var_r29) + lbl_8038A0F0;
    fn_800FADE0(lbl_8038A0EC, temp_f25, temp_f27 + temp_f26, lbl_8038A0F8, lbl_8038A0FC);
    temp_r4 = (u8 *)&lbl_8025EEA0 + (M2C_FIELD(var_r30, s32 *, 0x1C) * 0x10);
    M2C_FIELD(temp_r28, f32 *, 0x70) = (f32) M2C_FIELD(temp_r4, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0x74) = (f32) M2C_FIELD(temp_r4, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0x78) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0x7C) = (f32) M2C_FIELD(temp_r4, f32 *, 0xC);
    fn_8016F89C(temp_r28 + 0x40);
    fn_800FADE0(lbl_8038A0EC, lbl_8038A0FC + temp_f25, temp_f26, lbl_8038A0F8, lbl_8038A100);
    fn_8016F89C(temp_r28 + 0x40);
    fn_800FADE0(lbl_8038A104, (lbl_8038A108 + temp_f25) - lbl_8038A10C, temp_f26, lbl_8038A110, lbl_8038A0EC);
    var_r3 = fn_8016F89C(temp_r28 + 0x40);
    goto block_12;
block_7:
    if (!(temp_f1 > lbl_8038A114)) {
        goto block_12;
    }
    temp_f25_2 = (lbl_8038A0F4 * (f32) var_r29) + lbl_8038A0F0;
    fn_800FADE0(lbl_8038A118, temp_f25_2, temp_f27 + temp_f26, lbl_8038A0F8, lbl_8038A0FC);
    temp_r4_2 = (u8 *)&lbl_8025EEA0 + (M2C_FIELD(var_r30, s32 *, 0x1C) * 0x10);
    M2C_FIELD(temp_r28, f32 *, 0x70) = (f32) M2C_FIELD(temp_r4_2, f32 *, 0);
    if (M2C_FIELD(temp_r28, f32 *, 0x70)) M2C_FIELD(temp_r28, f32 *, 0x74) = (f32) M2C_FIELD(temp_r4_2, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0x78) = (f32) M2C_FIELD(temp_r4_2, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0x7C) = (f32) M2C_FIELD(temp_r4_2, f32 *, 0xC);
    M2C_FIELD(temp_r28, f32 *, 0x60) = (f32) lbl_8038A11C;
    fn_8016F89C(temp_r28 + 0x40);
    fn_800FADE0(lbl_8038A118, lbl_8038A0FC + temp_f25_2, temp_f26, lbl_8038A0F8, lbl_8038A100);
    fn_8016F89C(temp_r28 + 0x40);
    fn_800FADE0(lbl_8038A120, (lbl_8038A108 + temp_f25_2) - lbl_8038A10C, temp_f26, lbl_8038A110, lbl_8038A0EC);
    /* add `extern f32 fn_8016F89C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8016F89C(temp_r28 + 0x40);
    goto block_12;
block_9:
    if (!(M2C_FIELD(var_r30, f32 *, 0x10) > lbl_8038A124)) {
        goto block_11;
    }
    temp_f25_3 = (lbl_8038A0F4 * (f32) var_r29) + lbl_8038A0F0;
    fn_800FADE0(lbl_8038A0EC, temp_f25_3, temp_f27 + temp_f26, lbl_8038A0F8, lbl_8038A0FC);
    temp_r4_3 = (u8 *)&lbl_8025EEA0 + (M2C_FIELD(var_r30, s32 *, 0x1C) * 0x10);
    M2C_FIELD(temp_r28, f32 *, 0x70) = (f32) M2C_FIELD(temp_r4_3, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0x74) = (f32) M2C_FIELD(temp_r4_3, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0x78) = (f32) M2C_FIELD(temp_r4_3, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0x7C) = (f32) M2C_FIELD(temp_r4_3, f32 *, 0xC);
    fn_8016F89C(temp_r28 + 0x40);
    fn_800FADE0(lbl_8038A0EC, lbl_8038A0FC + temp_f25_3, temp_f26, lbl_8038A0F8, lbl_8038A100);
    fn_8016F89C(temp_r28 + 0x40);
    fn_800FADE0(lbl_8038A104, (lbl_8038A108 + temp_f25_3) - lbl_8038A10C, temp_f26, lbl_8038A110, lbl_8038A0EC);
    var_r3 = fn_8016F89C(temp_r28 + 0x40);
    goto block_12;
block_11:
    temp_f25_4 = (lbl_8038A0F4 * (f32) var_r29) + lbl_8038A0F0;
    fn_800FADE0(lbl_8038A118, temp_f25_4, temp_f27 + temp_f26, lbl_8038A0F8, lbl_8038A0FC);
    temp_r4_4 = (u8 *)&lbl_8025EEA0 + (M2C_FIELD(var_r30, s32 *, 0x1C) * 0x10);
    M2C_FIELD(temp_r28, f32 *, 0x70) = (f32) M2C_FIELD(temp_r4_4, f32 *, 0);
    M2C_FIELD(temp_r28, f32 *, 0x74) = (f32) M2C_FIELD(temp_r4_4, f32 *, 4);
    M2C_FIELD(temp_r28, f32 *, 0x78) = (f32) M2C_FIELD(temp_r4_4, f32 *, 8);
    M2C_FIELD(temp_r28, f32 *, 0x7C) = (f32) M2C_FIELD(temp_r4_4, f32 *, 0xC);
    M2C_FIELD(temp_r28, f32 *, 0x60) = (f32) lbl_8038A11C;
    fn_8016F89C(temp_r28 + 0x40);
    fn_800FADE0(lbl_8038A118, lbl_8038A0FC + temp_f25_4, temp_f26, lbl_8038A0F8, lbl_8038A100);
    fn_8016F89C(temp_r28 + 0x40);
    fn_800FADE0(lbl_8038A120, (lbl_8038A108 + temp_f25_4) - lbl_8038A10C, temp_f26, lbl_8038A110, lbl_8038A0EC);
    var_r3 = fn_8016F89C(temp_r28 + 0x40);
block_12:
    var_r30 += 0x20;
    var_r29 += 1;
loop_13:
    if (var_r29 < (s32) M2C_FIELD(temp_r28, s32 *, 0x90)) {
        goto block_4;
    }
block_14:
    return var_r3;
}
