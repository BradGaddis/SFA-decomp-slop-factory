#include "types.h"

extern u8 *lbl_80386418;
extern u8 lbl_802A2B60[];
extern const f32 lbl_8038A4D8;
extern const f32 lbl_8038A4DC;
extern const f32 lbl_8038A530;
extern const f32 lbl_8038A53C;
extern const f32 lbl_8038A540;
extern const f32 lbl_8038A554;
extern const f32 lbl_8038A558;
extern const f32 lbl_8038A55C;
extern const f32 lbl_8038A560;

s32 fn_8011424C(void) {
    s32 v;

    if (lbl_80386418 == 0) {
        return -1;
    }
    v = lbl_802A2B60[0x13C];
    switch (v) {
    default:
        return 0;
    case 4:
    case 8:
    case 10:
    case 14:
    case 18:
    case 19:
    case 22:
    case 26:
    case 28:
    case 31:
        *(u32 *)(lbl_80386418 + 0x90) = 1;
        *(u32 *)(lbl_80386418 + 0x94) = 1;
        *(u32 *)(lbl_80386418 + 0x9C) = 0;
        *(f32 *)(lbl_80386418 + 0xA8) = lbl_8038A530;
        *(f32 *)(lbl_80386418 + 0xAC) = lbl_8038A53C;
        *(f32 *)(lbl_80386418 + 0xB0) = lbl_8038A53C;
        *(f32 *)(lbl_80386418 + 0xB4) = lbl_8038A554;
        *(f32 *)(lbl_80386418 + 0xB8) = lbl_8038A554;
        *(f32 *)(lbl_80386418 + 0xBC) = lbl_8038A4D8;
        *(f32 *)(lbl_80386418 + 0xC0) = lbl_8038A4D8;
        break;
    }
    switch (lbl_802A2B60[0x13C]) {
    case 4:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A558;
        break;
    case 8:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A540;
        break;
    case 10:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A4D8;
        break;
    case 14:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A55C;
        break;
    case 18:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A560;
        break;
    case 19:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A4D8;
        break;
    case 22:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A560;
        break;
    case 26:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A4DC;
        break;
    case 28:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A4D8;
        break;
    case 31:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A560;
        break;
    default:
        *(f32 *)(lbl_80386418 + 0xA4) = lbl_8038A4D8;
        break;
    }
    return 1;
}

s32 fn_801143CC(void) {
    if (lbl_80386418 == 0) {
        return -1;
    }
    *(u32 *)(lbl_80386418 + 0x90) = 2;
    *(u32 *)(lbl_80386418 + 0x94) = 2;
    *(u32 *)(lbl_80386418 + 0x9C) = 0;
    return 1;
}

s32 fn_80114404(void) {
    if (lbl_80386418 == 0) {
        return 0;
    }
    return *(u32 *)(lbl_80386418 + 0x94) == 3;
}

s32 fn_8011442C(void) {
    if (lbl_80386418 == 0) {
        return 0;
    }
    return *(u32 *)(lbl_80386418 + 0x94) == 2;
}

void fn_80114454(void) {
    if (lbl_80386418 == 0) {
        return;
    }
    *(u32 *)(lbl_80386418 + 0x90) = 0;
    *(u32 *)(lbl_80386418 + 0x94) = 0;
    *(u32 *)(lbl_80386418 + 0x98) = 0;
    *(u32 *)(lbl_80386418 + 0x9C) = 0;
    *(f32 *)(lbl_80386418 + 0xA0) = lbl_8038A4D8;
}
