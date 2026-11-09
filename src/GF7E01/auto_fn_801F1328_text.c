#include "types.h"

u32 fn_801F1328(u32 arg0) {
    u8 *temp_r30;
    M2C_UNK *var_r0;
    u16 temp_r3;
    u32 var_r3;
    u8 temp_r5;
    u8 *temp_r4;
    void *temp_r4_2;
    u8 *var_p;

loop_1:
    temp_r4 = M2C_FIELD(arg0, void **, 8);
    if ((temp_r4 == NULL) || (temp_r5 = M2C_FIELD(temp_r4, u8 *, 0), (((temp_r5 & 0x80) == 0) == 0))) {
        temp_r3 = *M2C_FIELD(arg0, u16 **, 0);
        temp_r30 = (u8 *) (*M2C_FIELD(arg0, M2C_UNK **, 0x18));
        if (((s32) temp_r3 >> 0xB) != 0) {
            M2C_FIELD(arg0, M2C_UNK **, 0x20) = (M2C_UNK *) M2C_FIELD((temp_r30 - (((temp_r3 >> 6) & 0x1F) << 3)), M2C_UNK **, -4);
        }
        fn_801F14E8(M2C_FIELD(temp_r30, u32 *, 4), arg0);
        if ((u16 *) M2C_FIELD(arg0, u16 **, 0) == NULL) {
            fn_801EF760();
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x18) = (M2C_UNK *) temp_r30;
        if (((u16) *M2C_FIELD(arg0, u16 **, 0) >> 4U) & 1) {
            var_r0 = M2C_FIELD(arg0, M2C_UNK **, 0x20);
        } else {
            var_r0 = M2C_FIELD(arg0, M2C_UNK **, 0x18);
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_r0;
        if ((void *) M2C_FIELD(arg0, void **, 8) == NULL) {
            goto loop_1;
        }
    } else {
        switch (temp_r5) {
        case 2:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 8);
            break;
        case 3:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 0xC);
            break;
        case 4:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 8);
            break;
        case 5:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 0xC);
            break;
        case 6:
        case 7:
            M2C_FIELD(arg0, u8 **, 8) = (u8 *) (M2C_FIELD(arg0, u8 **, 8) + 0xC);
            break;
        case 8:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 0x10);
            break;
        case 9:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 0x14);
            break;
        case 10:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 8);
            break;
        case 11:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 0xC);
            break;
        case 12:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 0xC);
            break;
        case 16:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 0x10);
            break;
        case 13:
            M2C_FIELD(arg0, void **, 8) = (void *) (temp_r4 + 4);
            break;
        case 15:
            M2C_FIELD(arg0, void **, 8) = (void *) ((u8 *) temp_r4 + M2C_FIELD(temp_r4, u16 *, 2) * 4 + 0xC);
            break;
        default:
            fn_801EF760();
            break;
        }
    }
    temp_r4_2 = M2C_FIELD(arg0, void **, 8);
    var_r3 = M2C_FIELD(temp_r4_2, u8 *, 0) & 0x7F;
    if (var_r3 == 1) {
        M2C_FIELD(arg0, void **, 8) = (void *) (M2C_FIELD(arg0, u8 **, 0) + M2C_FIELD(temp_r4_2, u16 *, 2));
        var_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0) & 0x7F;
    }
    return var_r3;
}
