#include "types.h"
extern u8 lbl_802A2B60[];
__declspec(section ".rodata") extern const f32 lbl_15_rodata_EC;
__declspec(section ".rodata") extern const f32 lbl_15_rodata_C0;
extern s32 fn_8001EEC0(void *);
extern void fn_800EB088(s32, u8, s32, s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_80020FD4(u8 *, s32, void *, void *);
extern void fn_800B44B4(void);
extern void fn_8001D1FC(void);
void fn_15_521C(u8 *self, u8 *a, u8 *b) {
    u8 *p1;
    u8 *p2;
    s32 n;
    u8 *s = self;
    u8 *aa = a;
    u8 *bb = b;
    p1 = *(u8 **) (s + 0x10);
    p2 = *(u8 **) (p1 + 0x10);
    if (lbl_802A2B60[0x142] != 5) { return; }
    if ((lbl_802A2B60[0x177] & 1) != 0) { return; }
    if (*(u8 *) (p2 + 0x12b) != 0) { return; }
    if (*(u8 *) (p2 + 0x12c) == 0) { return; }
    n = fn_8001EEC0(aa);
    fn_800EB088((s32) (bb + 8), *(u8 *) (aa + 0x2a), 5, 0);
    fn_80091E9C(0x36, 0, 0, 0, lbl_15_rodata_EC, lbl_15_rodata_C0);
    *(u16 *) (s + 0xe2) += n;
    *(s16 *) (s + 0xde) -= n;
    *(u32 *) (s + 0x100) += n;
    if (*(s16 *) (s + 0xde) <= 0) {
        *(s16 *) (s + 0xde) = 0;
        fn_80020FD4(s, 6, A, B);
        *(u16 *) (s + 6) &= ~2;
        *(u8 *) (p2 + 0x12b) = 1;
        fn_800B44B4();
        fn_8001D1FC();
    } else {
        *(u8 *) (p1 + 0x16c) = 1;
        if (*(u8 *) (p2 + 0x14e) == 0) { *(u8 *) (p2 + 0x14e) = 1; }
    }
}
