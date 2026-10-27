#include "types.h"

s32 fn_8001D1C4();                                  /* extern */
M2C_UNK fn_800328A8(void *, M2C_UNK, void *);       /* extern */
M2C_UNK fn_800472AC(void *);                        /* extern */
M2C_UNK fn_80047C28(void *);                        /* extern */
M2C_UNK fn_8004827C(void *);                        /* extern */
M2C_UNK fn_80067B58(s16);                           /* extern */
s32 fn_80090D98(s32);                               /* extern */
s32 fn_80091020(s32, f32);                          /* extern */
M2C_UNK fn_800D31D8(void *, M2C_UNK, f32);          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802279D8;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_8038780C;
extern f32 lbl_80387810;

void fn_8004AB50(u8 *arg0) {
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && (fn_8001D1C4() != 0)) {
        fn_80047C28(arg0);
    }
    fn_800472AC(arg0);
    if (((s32) M2C_FIELD(arg0, s32 *, 0x3D4) >= 0) && (fn_80090D98(M2C_FIELD(arg0, s32 *, 0x3D4)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020(M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
    }
    fn_800328A8(arg0, 0, (u8 *)&lbl_802279D8 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18));
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDC) >= 0) {
        fn_80067B58(M2C_FIELD(arg0, s16 *, 0xDC));
    }
    fn_8004827C(arg0);
    fn_800D31D8(arg0 + 0x3DC, 1, lbl_80387810);
    if (((s32) M2C_FIELD(arg0, s32 *, 0x3D4) >= 0) && (fn_80090D98(M2C_FIELD(arg0, s32 *, 0x3D4)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020(M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
    }
    fn_80091020(M2C_FIELD(arg0, s32 *, 0x3D8), lbl_8038780C);
}
