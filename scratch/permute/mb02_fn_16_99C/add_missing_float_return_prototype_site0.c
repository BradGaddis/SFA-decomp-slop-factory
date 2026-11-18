#include "types.h"

__declspec(section ".data") extern f32 lbl_16_rodata_23C;
__declspec(section ".data") extern f32 lbl_16_rodata_248;
__declspec(section ".data") extern f32 lbl_16_rodata_264;
__declspec(section ".data") extern f32 lbl_16_rodata_270;
__declspec(section ".data") extern const f32 lbl_16_rodata_27C;
__declspec(section ".data") extern f32 lbl_16_rodata_280;
__declspec(section ".data") extern f32 lbl_16_rodata_284;
extern M2C_UNK lbl_802A2B50;
extern f32 lbl_80385B08;

void fn_16_99C(u8 * __restrict arg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 *self = arg0;
    u8 sp_frame[24] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(f32 *)(sp_frame + 0x0))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp30 (*(f32 *)(sp_frame + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f1;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f2;
    s32 temp_r0;
    s32 temp_r30;
    s32 temp_r30_2;
    u32 *var_r30;
    u32 *var_r3;
    u32 *var_r4;
    u8 *temp_r4;

    var_f2 = farg1;
    var_r30 = M2C_FIELD(self, u32 **, 0x17C);
    if (var_r30 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r30 != (u32) M2C_FIELD(self, u32 *, 0x180)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r30 = NULL;
block_4:
    if (var_r30 == NULL) {
        goto block_6;
    }
    arg_sp30 = M2C_FIELD(var_r30, f32 *, 0x80);
    temp_f1 = M2C_FIELD(var_r30, f32 *, 0x84);
    arg_sp34 = temp_f1;
    var_f1 = M2C_FIELD(var_r30, f32 *, 0x88);
    arg_sp38 = var_f1;
    arg_sp34 = temp_f1 + lbl_16_rodata_27C;
    goto block_7;
block_6:
    var_f2 = M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    var_f1 = M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    *((s32 *) &arg_sp30) = var_f2;
    arg_sp34 = var_f1;
    arg_sp38 = M2C_FIELD(&lbl_802A2B50, f32 *, 8);
block_7:
    temp_r4 = self + 0x100;
    fn_800208FC((u32) self, (u32) temp_r4, (u32) temp_r4, (u32) &arg_sp10, var_f1, var_f2, farg2, farg3, farg4);
    fn_8001F770((u32) self);
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_14;
    }
    if (temp_r0 >= 1) {
        goto block_11;
    }
    if (temp_r0 >= 0) {
        goto block_13;
    }
    goto block_21;
block_11:
    if (temp_r0 >= 3) {
        goto block_21;
    }
    goto block_18;
block_13:
    temp_r30 = fn_800203E4(0x1000) * 0x10;
    extern f32 fn_8015F068(s32);  /* declare once at file scope; the implicit int return forces an int->float conversion */

    M2C_FIELD(...) = (f32) ((lbl_16_rodata_270 * fn_8015F068(temp_r30)) + arg_sp30);
    M2C_FIELD(self, f32 *, 0x104) = (f32) (arg_sp34 + (lbl_16_rodata_280 + (f32) fn_800203E4(0x28)));
    M2C_FIELD(self, f32 *, 0x108) = (f32) ((lbl_16_rodata_270 * fn_8015EFD0(temp_r30)) + arg_sp38);
    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    goto block_21;
block_14:
    if (arg_sp10 > lbl_16_rodata_264) {
        goto block_21;
    }
    if ((s16) M2C_FIELD(var_r30, s16 *, 0xEA) != 1) {
        goto block_17;
    }
    M2C_FIELD(self, s32 *, 0x34) = 0;
    goto block_21;
block_17:
    M2C_FIELD(self, s32 *, 0x34) = 2;
    M2C_FIELD(self, f32 *, 0x100) = arg_sp30;
    M2C_FIELD(self, f32 *, 0x104) = arg_sp34;
    M2C_FIELD(self, f32 *, 0x108) = arg_sp38;
    goto block_21;
block_18:
    M2C_FIELD(self, f32 *, 0x100) = arg_sp30;
    M2C_FIELD(self, f32 *, 0x104) = arg_sp34;
    M2C_FIELD(self, f32 *, 0x108) = arg_sp38;
    if (M2C_FIELD(self, f32 *, 0x84) < lbl_16_rodata_284) {
        goto block_20;
    }
    if (M2C_FIELD(var_r30, s16 *, 0xEA) == 0) {
        goto block_21;
    }
block_20:
    temp_r30_2 = fn_800203E4(0x1000) * 0x10;
    M2C_FIELD(self, f32 *, 0x100) = (f32) ((lbl_16_rodata_270 * fn_8015F068(temp_r30_2)) + arg_sp30);
    M2C_FIELD(self, f32 *, 0x104) = (f32) (lbl_16_rodata_270 + arg_sp34);
    M2C_FIELD(self, f32 *, 0x108) = (f32) ((lbl_16_rodata_270 * fn_8015EFD0(temp_r30_2)) + arg_sp38);
    M2C_FIELD(self, s32 *, 0x34) = 1;
block_21:
    fn_8015E8A8(&arg_sp20, &arg_sp30, self + 0x80);
    fn_80020510(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    temp_f31 = fn_8015ECBC(self + 0x120, &arg_sp20);
    if (!(temp_f31 > fn_8015EFD0(0x1000))) {
        goto block_29;
    }
    M2C_FIELD(self, f32 *, 0x170) = (f32) (M2C_FIELD(self, f32 *, 0x170) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(self, f32 *, 0x170) != lbl_16_rodata_23C) {
        goto block_29;
    }
    var_r3 = M2C_FIELD(self, u32 **, 0x174);
    if (var_r3 == NULL) {
        goto block_26;
    }
    if ((u32) *var_r3 != (u32) M2C_FIELD(self, u32 *, 0x178)) {
        goto block_26;
    }
    goto block_27;
block_26:
    var_r3 = NULL;
block_27:
    if (var_r3 == NULL) {
        goto block_29;
    }
    fn_800469A8((u32) var_r3);
    M2C_FIELD(self, f32 *, 0x170) = (f32) lbl_16_rodata_248;
block_29:
    var_r4 = M2C_FIELD(self, u32 **, 0x174);
    if (var_r4 == NULL) {
        goto block_32;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(self, u32 *, 0x178)) {
        goto block_32;
    }
    goto block_33;
block_32:
    var_r4 = NULL;
block_33:
    if (var_r4 == NULL) {
        goto block_35;
    }
    M2C_FIELD(var_r4, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 0x80);
    M2C_FIELD(var_r4, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 0x84);
    M2C_FIELD(var_r4, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 0x88);
    M2C_FIELD(var_r4, s32 *, 0x90) = (s32) M2C_FIELD(self, s32 *, 0x90);
    M2C_FIELD(var_r4, s32 *, 0x94) = (s32) M2C_FIELD(self, s32 *, 0x94);
    M2C_FIELD(var_r4, s32 *, 0x98) = (s32) M2C_FIELD(self, s32 *, 0x98);
    fn_8010B150(self + 0x80, (s32) M2C_FIELD(self, s16 *, 0x184));
    fn_800FE83C(M2C_FIELD(self, s32 *, 0x94), (s32) M2C_FIELD(self, s16 *, 0x186), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
block_35:
    return;
}
