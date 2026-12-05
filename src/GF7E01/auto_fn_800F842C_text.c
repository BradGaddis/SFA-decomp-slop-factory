#include "types.h"

void fn_80016560(s32, s32, s32);
void fn_8015D1C4(void);
void fn_800F8A7C(void *);
void fn_800F8840(void *);
void fn_800F8C48(void *);
void fn_800FA9E0(void *, void *, void *, void *, void *, f32);
void fn_800FA77C(void *, void *, void *, void *, void *, f32);
s16 fn_800FE83C(s32, s32, f32, f32, f32);
void fn_800FACA8(void *, void *, void *, void *);
void fn_8015D840(f32, f32, f32);
void fn_800FB8C0(void *);
void fn_8015D25C(void *);
void fn_800159AC(void *, void *);
void fn_8008C92C(void *, void *, void *, void *, s32, s32, s32);
void fn_80016388(u32, u32);

extern f32 lbl_80389BA8;

void fn_800F842C(void *arg0v) {
    u8 *arg0 = arg0v;
    f32 vec[3] __attribute__((aligned(16)));
    s32 tri[3];

    fn_80016560(6, 1, -1);
    fn_8015D1C4();
    switch (*(s8 *)(arg0 + 0x1A0)) {
    case 1:
    default:
        fn_800F8A7C(arg0);
        break;
    case 2:
        fn_800F8840(arg0);
        break;
    case 0:
        fn_800F8C48(arg0);
        break;
    }
    switch (*(s8 *)(arg0 + 0x1A1)) {
    case 0:
    default:
        if (*(s32 *)(arg0 + 0x1EC) == 0) {
            *(s32 *)(arg0 + 0x98) = *(s32 *)(arg0 + 0x98) + *(s32 *)(arg0 + 0x178) / *(s32 *)(arg0 + 0x210);
            *(s32 *)(arg0 + 0x90) = *(s32 *)(arg0 + 0x90) + *(s32 *)(arg0 + 0x170) / *(s32 *)(arg0 + 0x210);
            *(s32 *)(arg0 + 0x94) = *(s32 *)(arg0 + 0x94) + *(s32 *)(arg0 + 0x174) / *(s32 *)(arg0 + 0x210);
        } else if (*(s32 *)(arg0 + 0x1EC) == 1) {
            *(s32 *)(arg0 + 0x98) = *(s32 *)(arg0 + 0x98) - *(s32 *)(arg0 + 0x178) / *(s32 *)(arg0 + 0x210);
            *(s32 *)(arg0 + 0x90) = *(s32 *)(arg0 + 0x90) - *(s32 *)(arg0 + 0x170) / *(s32 *)(arg0 + 0x210);
            *(s32 *)(arg0 + 0x94) = *(s32 *)(arg0 + 0x94) - *(s32 *)(arg0 + 0x174) / *(s32 *)(arg0 + 0x210);
        }
        break;
    case 2:
        fn_800FA9E0(arg0 + 0x90, arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, *(f32 *)(arg0 + 0x234));
        *(s32 *)(arg0 + 0x90) = 0;
        *(s32 *)(arg0 + 0x98) = 0;
        break;
    case 3:
        fn_800FA77C(arg0 + 0x90, arg0 + 0x180, arg0 + 0x180, arg0 + 0x190, arg0 + 0x190, *(f32 *)(arg0 + 0x234));
        break;
    case 1:
        break;
    }
    fn_800FE83C(*(s32 *)(arg0 + 0x94), 0x1E, *(f32 *)(arg0 + 0x80), lbl_80389BA8, *(f32 *)(arg0 + 0x88));
    vec[0] = *(f32 *)(arg0 + 0x80);
    vec[1] = *(f32 *)(arg0 + 0x84);
    vec[2] = *(f32 *)(arg0 + 0x88);
    fn_800FACA8(vec, arg0 + 0x1A4, arg0 + 0x1B0, arg0 + 0x1C0);
    fn_8015D840(vec[0], vec[1], vec[2]);
    fn_8015D840(lbl_80389BA8, *(f32 *)(arg0 + 0x19C), lbl_80389BA8);
    tri[0] = *(s32 *)(arg0 + 0x90);
    tri[1] = *(s32 *)(arg0 + 0x94);
    tri[2] = *(s32 *)(arg0 + 0x98);
    fn_800FB8C0(tri);
    fn_8015D25C(arg0 + 0x40);
    if (*(s32 *)(arg0 + 0x254) != 0) {
        fn_800159AC(arg0 + 0xE0, arg0 + 0x40);
    }
    fn_8008C92C(arg0 + 0x80, arg0 + 0x270, arg0 + 0x288, arg0 + 0x260, 0, 6, 0);
    fn_80016388(6, 1);
}
