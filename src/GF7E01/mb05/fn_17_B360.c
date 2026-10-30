#include "types.h"

extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_F4;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

void fn_17_B360(u8 *arg0) {
    s32 v;
    f32 f;

    *(f32 *)(arg0 + 0xE8) = *(f32 *)(*(u8 **)(arg0 + 0x10) + 0xE8);

    switch (*(s32 *)(arg0 + 0x34)) {
    case 0:
        if (*((u8 *)(*(s32 *)(arg0 + 0x10C)) + *(s32 *)(arg0 + 0x100) + 0x17E) == 5) {
            *(f32 *)(arg0 + 0x110) = lbl_17_rodata_F4;
            *(s32 *)(arg0 + 0x34) = *(s32 *)(arg0 + 0x34) + 1;
        }
        return;
    case 1:
        *(f32 *)(arg0 + 0x110) = *(f32 *)(arg0 + 0x110) - lbl_80385B08;
        if (*(f32 *)(arg0 + 0x110) <= lbl_17_rodata_C0) {
            *(s32 *)(arg0 + 0x34) = *(s32 *)(arg0 + 0x34) + 1;
        }
        return;
    case 2:
        *(s32 *)(arg0 + 0x90) = *(s32 *)(arg0 + 0x90) + ((lbl_80385AFC << 0xB) >> 8);
        v = *(s32 *)(arg0 + 0x90);
        v = (v > 0x8000) ? 0x8000 : v;
        *(s32 *)(arg0 + 0x90) = v;
        if (*((u8 *)(*(s32 *)(arg0 + 0x10C)) + *(s32 *)(arg0 + 0x100) + 0x17E) == 4) {
            *(s32 *)(arg0 + 0x34) = *(s32 *)(arg0 + 0x34) + 1;
        }
        return;
    case 3:
        *(s32 *)(arg0 + 0x90) = *(s32 *)(arg0 + 0x90) - ((lbl_80385AFC << 0xB) >> 8);
        v = *(s32 *)(arg0 + 0x90);
        v = (v < 0) ? 0 : v;
        *(s32 *)(arg0 + 0x90) = v;
        if (*(s32 *)(arg0 + 0x90) <= 0) {
            *(s32 *)(arg0 + 0x34) = 0;
        }
        return;
    }
}
