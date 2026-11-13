#include "types.h"
extern u32 fn_80113080();

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_8038A470;
extern const f32 lbl_8038A474;
extern const f32 lbl_8038A478;
extern const f32 lbl_8038A47C;

u32 fn_80112F24(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 s0;
    u16 s0;
    u32 temp_r3;
    u32 b0;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x80U);
    if (temp_r3 != 0) {
        fn_80020288((s32) temp_r3, 0);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_80113080;
        M2C_FIELD(temp_r3, f32 *, 0x40) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) M2C_FIELD(arg1, f32 *, 8);
        switch ((s32) arg2) {                       /* irregular */
        default:
        case 21:
            M2C_FIELD(temp_r3, f32 *, 0x60) = (f32) lbl_8038A470;
            M2C_FIELD(temp_r3, f32 *, 0x68) = (f32) lbl_8038A474;
            M2C_FIELD(temp_r3, f32 *, 0x70) = (f32) lbl_8038A470;
            M2C_FIELD(temp_r3, f32 *, 0x74) = (f32) lbl_8038A478;
            M2C_FIELD(temp_r3, f32 *, 0x7C) = (f32) lbl_8038A470;
            M2C_FIELD(temp_r3, f32 *, 0x78) = (f32) lbl_8038A47C;
            M2C_FIELD(temp_r3, s32 *, 0x5C) = 0x109;
            if (arg3 != 0) {
                M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) M2C_FIELD(arg3, f32 *, 0);
                M2C_FIELD(temp_r3, f32 *, 0x54) = (f32) M2C_FIELD(arg3, f32 *, 4);
                M2C_FIELD(temp_r3, f32 *, 0x58) = (f32) M2C_FIELD(arg3, f32 *, 8);
            }
            break;
        case 6:
            M2C_FIELD(temp_r3, f32 *, 0x60) = (f32) lbl_8038A470;
            M2C_FIELD(temp_r3, f32 *, 0x68) = (f32) lbl_8038A474;
            M2C_FIELD(temp_r3, f32 *, 0x70) = (f32) lbl_8038A470;
            M2C_FIELD(temp_r3, f32 *, 0x74) = (f32) lbl_8038A478;
            M2C_FIELD(temp_r3, f32 *, 0x7C) = (f32) lbl_8038A470;
            M2C_FIELD(temp_r3, f32 *, 0x78) = (f32) lbl_8038A47C;
            M2C_FIELD(temp_r3, s32 *, 0x5C) = 0x236;
            if (arg3 != 0) {
                M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) M2C_FIELD(arg3, f32 *, 0);
                M2C_FIELD(temp_r3, f32 *, 0x54) = (f32) M2C_FIELD(arg3, f32 *, 4);
                M2C_FIELD(temp_r3, f32 *, 0x58) = (f32) M2C_FIELD(arg3, f32 *, 8);
            }
            break;
        }
    }
    return temp_r3;
}
