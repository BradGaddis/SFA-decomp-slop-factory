#include "types.h"

/* Retail .text fragment 0x80106CEC..0x80106DE0.  The 32-entry switch in
 * fn_80106D18 lowers to jumptable_8025EA30, which dtk carved into the sibling
 * unit auto_03_80106CA8_text; the object this compiles to therefore owns a
 * private .data table that tools/jumptable_sym.py retargets at the module
 * symbol. */

extern u8* lbl_80386360;
extern u8 lbl_802A2B60[];

s32 fn_80106CEC(s32 index) {
    if (lbl_80386360 == 0 || index < 0) {
        return 0;
    }
    return *(s32*)(lbl_80386360 + 0xe4) + index * 0x6c;
}

s32 fn_80106D18(void) {
    u8 mode;

    if (lbl_80386360 == 0) {
        return -1;
    }

    mode = lbl_802A2B60[0x13c];
    switch (mode) {
    case 0:
        return 0x25;
    case 2:
        return 0x4f;
    case 3:
        return 0x5a;
    case 4:
        return 0x5a;
    case 15:
        return 0x23;
    case 17:
        return 0x23;
    case 18:
        return 0x2e;
    case 21:
        return 0x22;
    case 22:
        return 0x49;
    case 29:
        return 0x24;
    case 31:
        return 0x2f;
    default:
        return *(s32*)(*(u32*)(lbl_80386360 + 0xe0) + 4);
    }
}

void fn_80106DBC(u32* out, f32* value) {
    if (lbl_80386360 == 0) {
        return;
    }
    *out = *(u32*)(lbl_80386360 + 0x1c0);
    *value = *(f32*)(lbl_80386360 + 0x1d0);
}
