#define fn_80067EA4__Fv fn_80067EA4
#define fn_80067EA4__Fv fn_80067EA4
#define fn_80067EA4__Fv fn_80067EA4
#define fn_80067EA4__Fv fn_80067EA4
#include "types.h"

typedef struct {
    u8 pad0[0x18];
    s16 f18;
    u8 pad1[0x6];
    s16 f20;
    u8 pad2[0x2];
} Entry;

extern Entry lbl_802B3A70[512];
extern u16 lbl_802B8270[512];
extern float lbl_80387DA4;
extern s16 lbl_80385D80;
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern float lbl_80385D94;
extern s16 lbl_80385D98;

void fn_80067EA4(void) {
    s32 i;

    lbl_80385D80 = 0;
    for (i = 0; i < 512; i++) {
        lbl_802B8270[i] = i;
        lbl_802B3A70[i].f18 = -1;
        lbl_802B3A70[i].f20 = 0;
    }
    lbl_80385D84 = -1;
    lbl_80385D88 = 0;
    lbl_80385D94 = lbl_80387DA4;
    lbl_80385D98 = 0;
}
