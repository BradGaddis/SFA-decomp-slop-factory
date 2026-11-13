#include "types.h"


extern "C" {
extern M2C_UNK fn_8015ECE4(void *);
extern M2C_UNK fn_8015E8A8(void *, void *, void *);
extern M2C_UNK arg_sp18;
extern M2C_UNK arg_sp14;
__declspec(section ".data") extern M2C_UNK lbl_802A65A0;

void fn_8002516C(u8 * __restrict arg0, f32 farg0, void const * __restrict arg_sp0, f32 arg_sp10) {
    u16 s0;
    u8 *self = arg0;
    s16 temp_r29;
    s32 var_r30;
    void *temp_r4;
    u8 *var_r31;

    var_r30 = 0;
    var_r31 = (unsigned char *)(M2C_FIELD(&lbl_802A65A0, void **, 0));
    temp_r29 = M2C_FIELD(&lbl_802A65A0, s16 *, 8);
loop_8:
    if ((var_r30 >= temp_r29) != 0) {
        return;
    }
    temp_r4 = M2C_FIELD(var_r31, void **, 0);
    if ((temp_r4 != NULL) && ((u32) M2C_FIELD(temp_r4, u32 *, 0) == (u32) M2C_FIELD(var_r31, u32 *, 4)) && ((u32) M2C_FIELD(self, u32 *, 0) != (u32) temp_r4) && (M2C_FIELD(self, s32 *, 0x24) & M2C_FIELD(temp_r4, u16 *, 0xC8))) {
        arg_sp10 = M2C_FIELD(var_r31, f32 *, 0x40);
        arg_sp14 = M2C_FIELD(var_r31, f32 *, 0x44);
        arg_sp18 = M2C_FIELD(var_r31, f32 *, 0x48);
        fn_8015E8A8(&arg_sp10, &arg_sp10, self + 4);
        if (M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */))) < M2C_FIELD(self, f32 *, 0x10)) {
            return;
        }
    }
    var_r30 += 1;
    var_r31 += 0xA0;
    goto loop_8;
}
}
