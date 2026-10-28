#include "types.h"

typedef struct {
    u8 pad0[0x90];
    s32 unk90;
    s32 unk94;
    u8 pad1[4];
    s32 unk9C;
    u8 pad2[4];
    f32 unkA4;
} Unk80386418;

extern Unk80386418* lbl_80386418;
extern u8 lbl_802A2B60[];
extern f32 lbl_8038A4D8;
extern f32 lbl_8038A534;
extern f32 lbl_8038A554;

extern u8 fn_8011424C[];

s32 fn_80114188(void) {
    if (lbl_80386418 == 0) {
        return -1;
    }
    lbl_80386418->unk90 = 3;
    lbl_80386418->unk94 = 3;
    lbl_80386418->unk9C = 0;

    switch (lbl_802A2B60[0x13C]) {
    case 9:
        lbl_80386418->unkA4 = lbl_8038A4D8;
        break;
    case 14:
        lbl_80386418->unkA4 = lbl_8038A534;
        break;
    case 19:
        lbl_80386418->unkA4 = lbl_8038A4D8;
        break;
    case 25:
        lbl_80386418->unkA4 = lbl_8038A554;
        break;
    case 26:
        lbl_80386418->unkA4 = lbl_8038A554;
        break;
    default:
        lbl_80386418->unkA4 = lbl_8038A4D8;
        break;
    }
    return 1;
}

u32 jumptable_8025F5C8[28] = {
    (u32) &fn_8011424C[0xD8],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0xE8],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0xF8],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x104],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x114],
    (u32) &fn_8011424C[0x124],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x130],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x140],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x150],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x16C],
    (u32) &fn_8011424C[0x15C],
};

u32 jumptable_8025F638[28] = {
    (u32) &fn_8011424C[0x4C],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x4C],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x4C],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x4C],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x4C],
    (u32) &fn_8011424C[0x4C],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x4C],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x4C],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x4C],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x44],
    (u32) &fn_8011424C[0x4C],
};
