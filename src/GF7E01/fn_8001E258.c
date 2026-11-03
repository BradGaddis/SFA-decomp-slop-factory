#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern u8 fn_8001E2E8[];

u8 fn_8001E258(void) {
    u32 r = 0;
    if (lbl_802A2B60[0x13D] == 1 && lbl_802A2E54[5] == 6) r = 1;
    return (u8)r;
}


u8* jumptable_80223518[17] = {
    (u8*) fn_8001E2E8 + 0x30, (u8*) fn_8001E2E8 + 0x74,
    (u8*) fn_8001E2E8 + 0x38, (u8*) fn_8001E2E8 + 0x74,
    (u8*) fn_8001E2E8 + 0x40, (u8*) fn_8001E2E8 + 0x48,
    (u8*) fn_8001E2E8 + 0x58, (u8*) fn_8001E2E8 + 0x74,
    (u8*) fn_8001E2E8 + 0x74, (u8*) fn_8001E2E8 + 0x60,
    (u8*) fn_8001E2E8 + 0x68, (u8*) fn_8001E2E8 + 0x70,
    (u8*) fn_8001E2E8 + 0x74, (u8*) fn_8001E2E8 + 0x74,
    (u8*) fn_8001E2E8 + 0x74, (u8*) fn_8001E2E8 + 0x74,
    (u8*) fn_8001E2E8 + 0x50,
};
