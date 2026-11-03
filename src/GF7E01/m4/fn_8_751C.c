#include "types.h"

M2C_UNK fn_801EF254(void *, M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fn_8_7634(void *, M2C_UNK);                 /* extern */
M2C_UNK fn_8_9060(void *);                          /* extern */
M2C_UNK fn_8_AAF8(void *, M2C_UNK *, M2C_UNK *);    /* extern */
M2C_UNK fn_8_B708(void *, M2C_UNK *, M2C_UNK *);    /* extern */
extern M2C_UNK fn_8_6578;
extern M2C_UNK fn_8_7610;
extern M2C_UNK fn_8_789C;
extern M2C_UNK lbl_8_data_C00;
extern M2C_UNK lbl_8_data_D38;

M2C_UNK **fn_8_751C(M2C_UNK **arg0) {
    M2C_UNK sp14;
    M2C_UNK sp10;
    M2C_UNK spC;
    M2C_UNK sp8;

    *arg0 = &lbl_8_data_C00;
    *arg0 = &lbl_8_data_D38;
    fn_8_AAF8((u8 *)arg0 + 8, &sp10, &sp14);
    fn_801EF254((u8 *)arg0 + 0x14, &fn_8_789C, NULL, 0x10, 0xE);
    fn_8_7634((u8 *)arg0 + 0xF4, 0);
    fn_8_7634((u8 *)arg0 + 0xFC, 0);
    fn_8_7634((u8 *)arg0 + 0x104, 0);
    fn_8_7634((u8 *)arg0 + 0x10C, 0);
    fn_801EF254((u8 *)arg0 + 0x114, &fn_8_7610, &fn_8_6578, 8, 4);
    fn_8_9060((u8 *)arg0 + 0x134);
    fn_8_9060((u8 *)arg0 + 0x144);
    fn_8_B708((u8 *)arg0 + 0x150, &sp8, &spC);
    fn_8_9060((u8 *)arg0 + 0x160);
    fn_8_7634((u8 *)arg0 + 0x16C, 0);
    return arg0;
}
