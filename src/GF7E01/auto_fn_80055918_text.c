#include "types.h"

M2C_UNK fn_80047394(void *);                        /* extern */
M2C_UNK fn_800493AC(void *, f32, f32);              /* extern */
M2C_UNK fn_8004980C(void *);                        /* extern */
f32 fn_80070B80();                                  /* extern */
M2C_UNK fn_80070C78(void *, f32, f32);              /* extern */
M2C_UNK fn_8008C238();                              /* extern */
M2C_UNK fn_8008C260(void *, void *, void *, M2C_UNK); /* extern */
extern const f32 lbl_803879E4;
extern f32 lbl_80387A04;

typedef struct {
    u8 pad10D[0x10D];
    u8 pad : 7;
    u8 b0 : 1;
} BF_10D;

void fn_80055918(u8 *arg0) {
    f32 temp_f31;

    if ((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) {
        fn_80070C78(arg0 + 0x80, lbl_80387A04, M2C_FIELD(arg0, f32 *, 0x19C));
        M2C_FIELD(arg0, f32 *, 0x330) = fn_80070B80();
        temp_f31 = M2C_FIELD(arg0, f32 *, 0x330) * M2C_FIELD(arg0, f32 *, 0x334);
        if (temp_f31 > lbl_803879E4) {
            fn_8008C260(arg0 + 0x2E0, arg0 + 0x310, arg0 + 0x2D0, 2);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 2) {
                fn_80047394(arg0);
            } else {
                M2C_FIELD(arg0, s8 *, 0x15B) = 0;
            }
            fn_8004980C(arg0);
            fn_800493AC(arg0, temp_f31, lbl_803879E4);
            fn_8008C238();
        }
        ((BF_10D *) arg0)->b0 = 1;
    }
}
