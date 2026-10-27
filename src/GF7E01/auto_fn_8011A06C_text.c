#include "types.h"

M2C_UNK fn_80019808(M2C_UNK, void *, void *);       /* extern */
M2C_UNK fn_800198B8();                              /* extern */
M2C_UNK fn_80019A1C(M2C_UNK);                       /* extern */
M2C_UNK fn_80019B90();                              /* extern */
M2C_UNK fn_80019BE0();                              /* extern */
M2C_UNK fn_80019C50(void *);                        /* extern */
f32 fn_80070990(s32, void *, f32);                  /* extern */
M2C_UNK fn_8011A198();                              /* extern */
M2C_UNK fn_8015CD34();                              /* extern */
M2C_UNK fn_8015CD98();                              /* extern */
M2C_UNK fn_8015D214(void *);                        /* extern */
M2C_UNK fn_8015D484(s32);                           /* extern */
M2C_UNK fn_8015D660(s32);                           /* extern */
M2C_UNK fn_8015D840(f32, f32, f32);                 /* extern */
M2C_UNK fn_801621B0(M2C_UNK, f32);                  /* extern */
extern f32 lbl_8038A5D4;
extern f32 lbl_8038A5D8;
extern f32 lbl_8038A698;
extern f32 lbl_8038A69C;
extern f32 lbl_8038A6A0;

void fn_8011A06C(u8 *arg0) {
    f32 temp_f1;
    s32 var_r31;
    s32 var_r30;

    fn_8011A198();
    var_r30 = 0;
    temp_f1 = fn_80070990(M2C_FIELD(arg0, s32 *, 0xA8), arg0 + 0x40, lbl_8038A5D4);
    if ((lbl_8038A5D8 != temp_f1) && ((s32) M2C_FIELD(arg0, u8 *, 0xEC) == 1)) {
        fn_8015D214(arg0 + 0x40);
        fn_80019BE0();
        fn_80019A1C(0);
        fn_80019C50(arg0 + 0x1E0);
        fn_80019808(0, arg0 + 0x208, arg0 + 0x1F0);
        fn_8015CD34();
        fn_8015D840(lbl_8038A5D8, lbl_8038A5D8, lbl_8038A698);
        fn_801621B0(0x250, temp_f1);
        fn_8015CD98();
        var_r31 = 0;
        do {
            fn_8015CD34();
            fn_8015D840(lbl_8038A69C, lbl_8038A5D8, lbl_8038A6A0);
            fn_8015D840(lbl_8038A5D8, lbl_8038A5D8, lbl_8038A698);
            fn_8015D484(M2C_FIELD(arg0, s32 *, 0x134));
            fn_801621B0(0x251, temp_f1);
            fn_8015CD98();
            var_r30 += 0x4000;
            fn_8015D660(var_r30);
            var_r31 += 1;
        } while (var_r31 < 4);
        fn_800198B8();
        fn_80019B90();
    }
}
