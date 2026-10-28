#include "types.h"

extern "C" {

extern "C" void fn_80091A44(s32, s32, s32, s32, u32, f32, f32);

typedef struct Elem {
    u8 pad[0x1C];
    s16 idx;
    u8 rest[10];
} Elem;

__declspec(section ".data") extern Elem lbl_802A3050[];
__declspec(section ".data") extern s16 lbl_80223A50[];
extern const f32 lbl_803870C8;
extern const f32 lbl_803870B8;

void fn_80026448(u32 arg0, u32 arg1, s32 arg2) {
    s32 v = lbl_80223A50[lbl_802A3050[arg2].idx];

    if (v > 0 && v < 277) {
        fn_80091A44(arg1 & 0xFF, v, 0, 0, arg0, lbl_803870C8, lbl_803870B8);
    }
}
}
