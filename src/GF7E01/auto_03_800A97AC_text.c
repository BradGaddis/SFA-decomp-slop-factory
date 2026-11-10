#include "types.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad[9];
    u8 flag;
    u8 pad2[2];
} Slot;

extern Slot lbl_8024923C[36];
extern Pair lbl_802D1D60[0x25];

extern s32 lbl_80386050;
extern s32 lbl_80386054;
extern s32 lbl_80386058;
extern s32 lbl_8038605C;
extern s32 lbl_80386060;
extern s32 lbl_80386064;

void fn_800A97AC(void) {
    s32 i;

    for (i = 0; i < 36; i++) {
        lbl_8024923C[i].flag = 0;
    }
}

void fn_800A984C(void) {
    s32 i;

    lbl_80386064 = 0;
    lbl_80386050 = 0x4FF000;
    lbl_80386058 = 0xB00000;
    lbl_80386054 = 0xB00000;
    lbl_8038605C = 0;
    lbl_80386060 = 0;
    for (i = 0; i < 0x25; i++) {
        lbl_802D1D60[i].b = 0;
        lbl_802D1D60[i].a = 0;
    }
}
