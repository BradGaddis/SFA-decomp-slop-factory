#include "types.h"

M2C_UNK fn_80019808(M2C_UNK, void *, void *);       /* extern */
M2C_UNK fn_80019898(M2C_UNK, M2C_UNK);              /* extern */
M2C_UNK fn_800198B8();                              /* extern */
M2C_UNK fn_80019A1C(M2C_UNK);                       /* extern */
M2C_UNK fn_80019B90();                              /* extern */
M2C_UNK fn_80019BE0();                              /* extern */
M2C_UNK fn_80019C50(void *);                        /* extern */
M2C_UNK fn_8001FCF0(void *);                        /* extern */
M2C_UNK fn_8001FD28(void *);                        /* extern */
f32 fn_80070990(f32, s32, void *);                  /* extern */
M2C_UNK fn_8015D214(void *);                        /* extern */
M2C_UNK fn_801621B0(s32, f32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_8038A6D8;

void fn_801207D0(u8 *arg0) {
    f32 temp_f0;
    f32 var_f31;
    void *temp_r31;

    temp_r31 = arg0 + 0x40;
    var_f31 = fn_80070990(M2C_FIELD(arg0, f32 *, 0xF0), M2C_FIELD(arg0, s32 *, 0xA8), temp_r31);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x108);
    if (temp_f0 < var_f31) {
        var_f31 = temp_f0;
    }
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && (lbl_8038A6D8 == var_f31)) {
        M2C_FIELD(arg0, s8 *, 0x114) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x114) = 1;
    fn_8015D214(temp_r31);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    if (lbl_8038A6D8 == M2C_FIELD(arg0, f32 *, 0xE8)) {
        fn_80019C50(arg0 + 0x120);
        fn_80019808(0, arg0 + 0x148, arg0 + 0x130);
        fn_80019898(0, 1);
    } else {
        fn_8001FD28(arg0);
    }
    fn_801621B0(M2C_FIELD(temp_r31, s32 *, 0x68), var_f31);
    fn_8001FCF0(arg0);
    fn_800198B8();
    fn_800198B8();
    fn_80019B90();
}
