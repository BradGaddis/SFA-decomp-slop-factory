#include "types.h"

typedef struct {
    u8 pad_00[0x3C];
    s32 f_3C;
    u32 f_40;
    u8 pad_44[4];
    s32 f_48;
    u8 pad_4C[8];
    s32 f_54;
    s32 f_58;
} Entry;

__declspec(section ".data") extern Entry lbl_803358E8[];

u32 fn_801952E4(u32 arg0);
s32 fn_8013C994(u32 arg0, s32 arg1, u32 arg2);

u32 fn_80194BD4(u32 arg0, u32 arg1, u32 arg2) {
    s32 val;
    s32 res;

    val = 0;
    if ((s32) arg0 < 0 || (s32) arg0 >= 0x10) {
        return -1U;
    }
    if (lbl_803358E8[arg0].f_3C == -1) {
        return -1U;
    }
    switch (arg2) {
    case 0:
        val = arg1;
        break;
    case 1:
        val = arg1 + lbl_803358E8[arg0].f_48;
        break;
    case 2:
        val = arg1 + fn_801952E4(arg0);
        break;
    }
    switch (lbl_803358E8[arg0].f_58) {
    case 0:
    case 1: {
        if (lbl_803358E8[arg0].f_54 != 1) {
            lbl_803358E8[arg0].f_54 = 1;
            res = fn_8013C994((u32) &lbl_803358E8[arg0], val, lbl_803358E8[arg0].f_40);
            lbl_803358E8[arg0].f_54 = 0;
            if (res < 0) {
                return -1U;
            }
        } else {
            return -1U;
        }
        break;
    }
    }
    lbl_803358E8[arg0].f_48 = val;
    return lbl_803358E8[arg0].f_48;
}
