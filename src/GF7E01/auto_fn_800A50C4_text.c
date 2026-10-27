#include "types.h"

M2C_UNK fn_8003D75C();                              /* extern */
M2C_UNK fn_8015D214(s32);                           /* extern */
M2C_UNK fn_8015D25C(s32);                           /* extern */
M2C_UNK fn_8015D2A4(M2C_UNK);                       /* extern */
M2C_UNK fn_8015D660(M2C_UNK);                       /* extern */
M2C_UNK fn_8015D840(f32, f32, f32);                 /* extern */
extern f32 lbl_80388C38;
extern f32 lbl_80388DC8;

void fn_800A50C4(s32 arg0) {
    fn_8003D75C();
    fn_8015D214(arg0 + 0x40);
    fn_8015D660(0x4000);
    fn_8015D840(lbl_80388DC8, lbl_80388C38, lbl_80388C38);
    fn_8015D25C(arg0 + 0x130);
    fn_8015D214(arg0 + 0x40);
    fn_8015D840(lbl_80388C38, lbl_80388DC8, lbl_80388C38);
    fn_8015D2A4(0x4000);
    fn_8015D25C(arg0 + 0xF0);
}
