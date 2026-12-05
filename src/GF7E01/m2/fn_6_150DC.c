#include "types.h"

void fn_6_C1B8(s32, s32, s32, void *);
void fn_800A7134(f32, f32, f32, f32);
void fn_800A719C(s32, s32);
s32 fn_8001CC7C(void);
s32 fn_8001C924(s32);
void fn_801FA8E4(void *, s32);
void fn_800A6CF4(s32, void *, void *, ...);
void fn_800A1160(u32, s32, s32, f32);
void fn_800A03A4(u32, s32, void *, s32, f32);

extern f32 lbl_6_rodata_A00;
extern char lbl_6_rodata_A18[];
extern f32 lbl_6_rodata_BAC;
extern f32 lbl_6_rodata_BB8;
extern f32 lbl_6_rodata_CBC;
extern char lbl_6_rodata_CE4[];
extern f32 lbl_6_rodata_CEC;
extern f32 lbl_6_rodata_CF0;
extern f32 lbl_6_rodata_CF4;
extern f32 lbl_6_rodata_CF8;
extern char lbl_6_rodata_CFC[];

void fn_6_150DC(u8 *arg0) {
    f32 sp8[4];
    f32 t25;
    f32 t26;
    f32 t27;
    f32 t29;
    f32 t30;
    f32 t31;
    s32 n;
    s32 i;
    s32 pos;
    s32 k26;
    s32 sc;

    fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00, *(f32 *)(arg0 + 0xB8));
    fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_A18);
    fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00);
    fn_6_C1B8(0x17, 0x42, 0xDA, lbl_6_rodata_CE4);
    sc = *(u8 *)(arg0 + 0x50);
    switch (sc) {
        case 0x66:
        case 0x67:
            n = fn_8001CC7C() + 1;
            t26 = lbl_6_rodata_CEC;
            k26 = (s32)t26;
            t27 = lbl_6_rodata_CF4;
            t29 = lbl_6_rodata_CF0;
            t30 = lbl_6_rodata_CF8;
            t31 = lbl_6_rodata_BB8;
            i = 0;
            while (i < n) {
                s32 q = i / 7;
                s32 r = i % 7;
                f32 cq = (f32)q;
                f32 cr = (f32)r;
                t25 = t27 * cr + t29;
                pos = (s32)(t26 * cq + t30);
                fn_800A719C(pos, (s32)(t31 + t25));
                if (i == n - 1) {
                    fn_801FA8E4(sp8, fn_8001C924(-1));
                } else {
                    fn_801FA8E4(sp8, fn_8001C924(i));
                }
                fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                            (i == 0x14) ? lbl_6_rodata_CBC : lbl_6_rodata_A00);
                fn_800A6CF4(k26, &lbl_6_rodata_BAC, sp8);
                if (i == (s32)(s8) * (u8 *)(arg0 + 0x14D)) {
                    fn_800A1160(0x1002008F, pos, (s32)t25, *(f32 *)(arg0 + 0xB4));
                }
                i += 1;
            }
    }
    switch (*(u8 *)(arg0 + 0x50)) {
    case 0x67:
        fn_800A03A4(*(u32 *)(arg0 + 0x4C), fn_8001C924((s32)(s8) * (u8 *)(arg0 + 0x14D)),
                    lbl_6_rodata_CFC, (s32)(s8) * (u8 *)(arg0 + 0x15B) + 1, *(f32 *)(arg0 + 0xB4));
        break;
    }
}
