#include "types.h"

extern const f32 lbl_12_rodata_7E0;
extern const f32 lbl_12_rodata_7E4;
extern const f32 lbl_12_rodata_818;
extern const f32 lbl_12_rodata_81C;

extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D32DC(void *, u32, f32, f32);
extern s32 fn_8001EEC0(void *);
extern void fn_801149DC(void *);
extern void fn_80115344(void *);
extern void fn_80020FD4(void *, s32, void *, void *);
extern void fn_800EB088(u8 *, u32, s32, s32);

s32 fn_12_11D4C(u8 *self, u8 *a1, u8 *a2)
{
    u8 frame[0x2C];
    s32 c;

    if (a1[0x2A] == 5) {
        return 1;
    }
    if ((*(u16 *) (self + 0x100) & 0x6000) != 0) {
        return 0;
    }
    if (*(s16 *) (self + 0xDE) < 0) {
        return 0;
    }
    if (*(u8 *) (self + 0x1F1) == 0) {
        *(f32 *) (frame + 0x20) = *(f32 *) (a1 + 8) - *(f32 *) (self + 0x70);
        *(f32 *) (frame + 0x24) = *(f32 *) (a1 + 0xC) - *(f32 *) (self + 0x74);
        *(f32 *) (frame + 0x28) = *(f32 *) (a1 + 0x10) - *(f32 *) (self + 0x78);
        *(s32 *) (frame + 0x18) = 0;
        *(s32 *) (frame + 0x1C) = -1;
        fn_800D335C(frame + 0x10, frame + 0x18, self, 0xD5, frame + 0x20, 0, 2,
                    1, lbl_12_rodata_7E0);
        *(s32 *) (frame + 0x08) = *(s32 *) (frame + 0x18);
        *(s32 *) (frame + 0x0C) = *(s32 *) (frame + 0x1C);
        fn_800D2EF8(frame + 0x08, self + 0x40);
        *(s32 *) (frame + 0x00) = *(s32 *) (frame + 0x18);
        *(s32 *) (frame + 0x04) = *(s32 *) (frame + 0x1C);
        fn_800D32DC(frame + 0x00, 0, lbl_12_rodata_818, lbl_12_rodata_81C);
        return 0;
    }
    if ((*(u16 *) (self + 0x100) & 0x8000) != 0) {
    c = fn_8001EEC0(a1);
    if (c > *(s16 *) (self + 0xDE)) {
        *(u16 *) (self + 0xDE) = 0;
    } else {
        *(u16 *) (self + 0xDE) = (u16) (*(s16 *) (self + 0xDE) - c);
    }
    if (c > 0) {
        *(f32 *) (self + 0xE8) = lbl_12_rodata_7E4;
    }
    if (*(s16 *) (self + 0xDE) <= 0) {
        *(u16 *) (self + 0x100) |= 0x6000;
        fn_801149DC(a1 + 4);
        *(u8 *) (self + 0xFE) = 2;
        if ((*(u16 *) (self + 0x100) & 0x80) != 0) {
            fn_80115344(self);
        }
        fn_80020FD4(self, 6, a1, a2);
    } else {
        fn_800EB088(a2 + 8, a1[0x2A], 5, 0);
    }
    }
    return 0;
}
