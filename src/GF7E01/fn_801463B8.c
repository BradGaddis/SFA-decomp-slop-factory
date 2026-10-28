#include "types.h"

extern s32 lbl_80386788;
extern s32 lbl_8038678C;
extern s32 lbl_80386790;
extern s32 lbl_80386794;
extern s32 lbl_803867A8;
extern s32 lbl_803867AC;
extern s32 lbl_803867B0;
extern s32 lbl_803867B4;
extern s32 lbl_803867B8;
extern s32 lbl_802DEA40[];
extern s32 lbl_802E00C0[];

void fn_801463B8(void) {
    s32* a;
    s32* b;
    s32 i;

    lbl_80386788 = 0;
    lbl_8038678C = 0;
    lbl_80386790 = 0;
    lbl_80386794 = 0;
    lbl_803867A8 = 0;
    lbl_803867AC = 1;
    lbl_803867B0 = 0;
    lbl_803867B4 = 1;
    lbl_803867B8 = 2;
    a = lbl_802DEA40;
    b = lbl_802E00C0;
    for (i = 0; i < 0x1E; i++) {
        a[0] = 0;  b[0] = 0;
        a[1] = 0;  b[1] = 0;
        a[2] = 0;  b[2] = 0;
        a[3] = 0;  b[3] = 0;
        a[4] = 0;  b[4] = 0;
        a[5] = 0;  b[5] = 0;
        a[6] = 0;  b[6] = 0;
        a[7] = 0;  b[7] = 0;
        a[8] = 0;  b[8] = 0;
        a[9] = 0;  b[9] = 0;
        a[10] = 0; b[10] = 0;
        a[11] = 0; b[11] = 0;
        a[12] = 0; b[12] = 0;
        a[13] = 0; b[13] = 0;
        a[14] = 0; b[14] = 0;
        a[15] = 0; b[15] = 0;
        a += 16;
        b += 16;
    }
}
