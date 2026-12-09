#include "types.h"

u32 fn_80040EE0(void* arg0);
void fn_80013454(void* dst, void* src, void* n);
s32 fn_80091A44(s32, s32, s32, s32, u32, f32, f32);
f32 fn_8003C180(u32, f32, f32, f32);

typedef struct { u8 pad[0x10]; u32 v; u8 rest[0x84]; } Rec98;
extern Rec98 lbl_8029A8B0[];
extern u8 lbl_80226960[];
extern f32 lbl_80385B08;
extern const f32 lbl_803875C0;
extern const f32 lbl_803875E8;
extern f32 lbl_80387610;
extern const f32 lbl_80387614;
extern const f32 lbl_80387618;

void fn_80041E90(u8* arg0) {
    u8* p;
    u8 sp8[0x10];
    u32 v;
    f32 f;
    f32 c18, c14;
    s8 a;

    if (fn_80040EE0(arg0) == 0) {
        return;
    }
    p = *(u8**)(arg0 + 0x80);
    if (*(u32*)(arg0 + 0x74) != 0) {
        *(u32*)(arg0 + 0x110) = 0;
        *(f32*)(arg0 + 0x114) = lbl_803875C0;
        *(u32*)(arg0 + 0x74) = 0;
    }
    if ((lbl_8029A8B0[*(s32*)(arg0 + 0x78)].v & 0x40) != 0) {
        if (*(f32*)(arg0 + 0x114) <= lbl_803875C0 || *(f32*)(arg0 + 0x114) >= lbl_803875E8) {
            *(u32*)(arg0 + 0x110) = 1 - *(u32*)(arg0 + 0x110);
            a = p[0x1FA];
            v = 0xB8;
            if (*(u32*)(arg0 + 0x110) != 0) {
                v = 0xB7;
            }
            fn_80091A44(a, v, 0, 0, 0, lbl_803875E8, lbl_803875C0);
        }
    }
    if (*(u32*)(arg0 + 0x110) != 0) {
        *(f32*)(arg0 + 0x114) = *(f32*)(arg0 + 0x114) + (lbl_80385B08 / lbl_80387610);
        f = *(f32*)(arg0 + 0x114);
        *(f32*)(arg0 + 0x114) = (f > lbl_803875E8) ? lbl_803875E8 : f;
    } else {
        *(f32*)(arg0 + 0x114) = *(f32*)(arg0 + 0x114) - (lbl_80385B08 / lbl_80387610);
        f = *(f32*)(arg0 + 0x114);
        *(f32*)(arg0 + 0x114) = (lbl_803875C0 > f) ? lbl_803875C0 : f;
    }
    fn_80013454(sp8, lbl_80226960, (void*)(*(u32*)(p + 0x32C) + 0xB88));
    fn_80013454(arg0 + 0x40, sp8, p + 0x2A4);
    c14 = lbl_80387614;
    c18 = lbl_80387618;
    *(s32*)(arg0 + 0x50) = -((s32)*(s16*)(p + 0x154) + (s32)*(s16*)(p + 0x1E6));
    *(s32*)(arg0 + 0x54) = (s32)*(s16*)(p + 0x156) + (s32)*(s16*)(p + 0x1E8) + 0x8000;
    *(s32*)(arg0 + 0x58) = 0;
    *(f32*)(arg0 + 0x60) = fn_8003C180(2, c14, c18, lbl_803875E8 - *(f32*)(arg0 + 0x114));
}
