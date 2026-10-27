#include "types.h"

M2C_UNK fn_800D6B68(void *, void *, f32);           /* extern */
M2C_UNK fn_800D6CA0(void *);                        /* extern */
M2C_UNK fn_800D6D7C(void *, s32, s32);              /* extern */
M2C_UNK fn_800D6DB4();                              /* extern */
M2C_UNK fn_800EC358(void *);                        /* extern */
extern s32 lbl_80386230;
extern s32 lbl_80386234;

void fn_800EC820(void *arg0) {
    void *temp_r4;

    fn_800D6DB4();
    fn_800D6D7C(arg0, lbl_80386230, lbl_80386234);
    fn_800D6CA0(arg0);
    fn_800EC358(arg0);
    temp_r4 = M2C_FIELD(arg0, void **, 4);
    fn_800D6B68(arg0, temp_r4, M2C_FIELD(temp_r4, f32 *, 0x188));
}
