#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2980;

void fn_8003B274(s32 arg0) {
    if (arg0 < 2) {
        if (arg0 < 0) {
            return;
        }
        M2C_FIELD(&lbl_802B2980, s32 *, 0) = arg0;
        M2C_FIELD(&lbl_802B2980, s32 *, 0x14) = 0x10;
        M2C_FIELD(&lbl_802B2980, s32 *, 0x18) = 0x10;
        switch (arg0) {
        case 0:
            fn_8009F604(0x10, 0x10);
            break;
        case 1:
            fn_8015F4D8(0x10, 0x10);
            break;
        }
        M2C_FIELD(&lbl_802B2980, s32 *, 0x10) = 0;
        M2C_FIELD(&lbl_802B2980, s32 *, 4) = 0;
        M2C_FIELD(&lbl_802B2980, s32 *, 8) = 0;
        M2C_FIELD(&lbl_802B2980, u8 *, 0x24) = 0xFF;
        M2C_FIELD(&lbl_802B2980, u8 *, 0x25) = 0xFF;
        M2C_FIELD(&lbl_802B2980, u8 *, 0x26) = 0xFF;
        switch (M2C_FIELD(&lbl_802B2980, s32 *, 0)) {
        case 0:
            fn_8009F618(0xFF, 0xFF, 0xFF);
            break;
        case 1:
            fn_8015F4C0(0xFF, 0xFF, 0xFF);
            break;
        }
    }
}
