#include "types.h"

M2C_UNK fn_80019808(M2C_UNK, void *, void *);       /* extern */
M2C_UNK fn_80019898(M2C_UNK, M2C_UNK);              /* extern */
M2C_UNK fn_800198B8();                              /* extern */
M2C_UNK fn_80019A1C(M2C_UNK);                       /* extern */
M2C_UNK fn_80019B90();                              /* extern */
M2C_UNK fn_80019BE0();                              /* extern */
M2C_UNK fn_80019C50(void *);                        /* extern */
f32 fn_80070990(M2C_UNK, void *, f32);              /* extern */
M2C_UNK fn_8015D214(void *);                        /* extern */
M2C_UNK fn_8015D484(M2C_UNK);                       /* extern */
M2C_UNK fn_801621B0(M2C_UNK, f32);                  /* extern */
extern f32 lbl_8038A5D4;
extern f32 lbl_8038A5D8;

void fn_80116FBC(u8 *arg0) {
    f32 temp_f1;

    if (M2C_FIELD(arg0, u8 *, 0xF4) & 0x10) {
        temp_f1 = fn_80070990(0x1FBD, arg0 + 0x40, lbl_8038A5D4);
        if (lbl_8038A5D8 != temp_f1) {
            fn_8015D214(arg0 + 0x40);
            fn_80019BE0();
            fn_80019A1C(0);
            fn_80019A1C(1);
            fn_80019C50(arg0 + 0x170);
            fn_80019808(0, arg0 + 0x198, arg0 + 0x180);
            fn_80019898(0, 1);
            fn_8015D484(0x8000);
            fn_801621B0(0x1FBD, temp_f1);
            fn_800198B8();
            fn_800198B8();
            fn_80019B90();
        }
    }
}
