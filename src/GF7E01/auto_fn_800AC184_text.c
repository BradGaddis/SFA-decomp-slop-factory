#include "types.h"

typedef struct { u32 a; u32 b; } V2i;

extern u8 lbl_802493F0[];
extern u8 lbl_80249420[];
extern s32 lbl_80385B0C;
extern f32 lbl_80385E08;
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern const f32 lbl_80388EA0;
extern const f32 lbl_80388EA4;
extern const f32 lbl_80388EA8;
extern const f32 lbl_80388EAC;
extern const f32 lbl_80388EB0;
extern const f32 lbl_80388EB4;
extern const f32 lbl_80388EC4;
extern const f32 lbl_80388F14;
extern const f32 lbl_80388F1C;
extern const f32 lbl_80388F20;
extern const f32 lbl_80388F24;
extern const f32 lbl_80388F28;
extern const f32 lbl_80388F2C;
extern const f32 lbl_80388F30;
extern const f32 lbl_80388F34;
extern f32 lbl_80388F38;
extern const f32 lbl_80388F3C;
extern const f32 lbl_80388F40;
extern const f32 lbl_80388F44;
extern f32 lbl_80388F48;
__declspec(section ".sdata2") extern u8 lbl_80388F4C[];
__declspec(section ".sdata2") extern u8 lbl_80388F54[];
__declspec(section ".sdata2") extern u8 lbl_80388F5C[];
__declspec(section ".sdata2") extern u8 lbl_80388F64[];

extern void fn_80177C48(u32, u32, u32, f32, f32, f32);
extern void fn_80177DE8(u32, u32);
extern void fn_80177E2C(u32, u32);
extern void fn_80177EC8(u32, f32, f32, f32);
extern void fn_80177EF0(u32, f32, f32, f32);
extern void fn_80177E7C(u32, f32, f32, f32);
extern void fn_80177F18(u32, u32);
extern void fn_80177F38(f32, f32, f32);
extern void fn_8016255C(s16, f32, f32);
extern void fn_801625C0(f32, f32, f32);
extern void fn_80162610(u32);
extern void fn_80176098(f32, f32, f32, f32);
extern void fn_80180218(u32, f32, f32, f32);
extern void fn_80196640(s32, u32, u32, s32, s32);
extern void fn_80015E80(void);
extern void fn_800AC9BC(s32);
extern void fn_800B0E18(u32, u32);
extern void fn_800B0F7C(u32);
extern void fn_800B0F00(u32);
extern void fn_800B0EC4(u32);
extern void fn_800B0EB0(u32);
extern void fn_800B0E9C(u32);
extern void fn_800B0E74(u32);
extern void fn_800B0EEC(u32);
extern u32 fn_80110754(u32);
extern void fn_800AA800(void);
extern void fn_800AA8A4(void);
extern void fn_800AAD1C(void);
extern void fn_800AAEC8(void);

void fn_800AC184(u8 *p) {
    f32 *a;
    f32 *b;
    s32 i;
    u8 id;

    *(f32 *) (p + 0x200) = lbl_80388F1C;
    *(f32 *) (p + 0x204) = lbl_80388E8C;
    *(f32 *) (p + 0x208) = lbl_80388F20;
    *(f32 *) (p + 0x210) = lbl_80388E88;
    *(f32 *) (p + 0x214) = lbl_80388E88;
    *(f32 *) (p + 0x218) = lbl_80388E8C;
    *(f32 *) (p + 0x220) = lbl_80388E88;
    *(f32 *) (p + 0x224) = lbl_80388E8C;
    *(f32 *) (p + 0x228) = lbl_80388E88;
    *(u32 *) (p + 0x230) = 0x71C;
    *(u32 *) (p + 0x234) = 0x31C7;
    *(u32 *) (p + 0x238) = 0;
    a = (f32 *) lbl_802493F0;
    b = (f32 *) lbl_80249420;
    a[0] = lbl_80388E88;
    b[0] = lbl_80388E8C;
    a[1] = lbl_80388E88;
    a[2] = lbl_80388EAC;
    a[3] = lbl_80388E88;
    a[4] = lbl_80388E88;
    a[5] = lbl_80388E8C;
    a[6] = lbl_80388E88;
    a[7] = lbl_80388E88;
    a[8] = lbl_80388E88;
    a[9] = lbl_80388E88;
    a[10] = lbl_80388EAC;
    a[11] = lbl_80388E88;
    b[1] = lbl_80388E8C;
    b[2] = lbl_80388E8C;
    b[3] = lbl_80388E88;
    b[4] = lbl_80388EB4;
    b[5] = lbl_80388EB4;
    b[6] = lbl_80388EB4;
    b[7] = lbl_80388E88;
    b[8] = lbl_80388EB4;
    b[9] = lbl_80388EB4;
    b[10] = lbl_80388EB4;
    b[11] = lbl_80388E88;
    fn_80177C48((u32) lbl_80249420, (u32) lbl_802493F0, 0x31C7,
                lbl_80388EAC, lbl_80388E88, lbl_80388E8C);
    for (i = 0; i < 8; i++) {
        fn_80177DE8(i, 0);
    }
    a = (f32 *) lbl_802493F0;
    b = (f32 *) lbl_80249420;
    for (i = 0; i < 2; i++) {
        fn_80177E2C(i, 1);
        fn_80177EC8(i, b[0], b[1], b[2]);
        fn_80177EF0(i, b[0], b[1], b[2]);
        fn_80177E7C(i, a[0], a[1], a[2]);
        fn_80177F18(i, 0x40);
        fn_80177DE8(i, 1);
        a += 4;
        b += 4;
    }
    fn_80177F38(lbl_80388EB4, lbl_80388EB4, lbl_80388EB4);
    fn_80177E2C(0, 1);
    fn_80177E2C(1, 1);
    fn_8016255C(0, lbl_80388F24, lbl_80388F14);
    fn_801625C0(lbl_80388EB0, lbl_80388EB0, lbl_80388EA4);
    fn_80162610(0);
    if ((*(u32 *) (p + 0x250) & 0x200) != 0) {
        fn_80176098(lbl_80388E8C, lbl_80388E8C, lbl_80388E8C,
                    lbl_80388E88);
        for (i = 0; i < 8; i++) {
            fn_80177DE8(i, i == 0);
            fn_80177EC8(i, lbl_80388E88, lbl_80388E88, lbl_80388E88);
            fn_80177EF0(i, lbl_80388E88, lbl_80388E88, lbl_80388E88);
        }
    } else {
        fn_80176098(lbl_80388E88, lbl_80388E88, lbl_80388E88,
                    lbl_80388E88);
    }
    fn_80180218(0x18E3, lbl_80388EA0, lbl_80388EC4, lbl_80388EA8);
    {
        f32 c88 = lbl_80388E88;
        f32 c8c = lbl_80388E8C;
        f32 c28 = lbl_80388F28;
        f32 c2c = lbl_80388F2C;
    *(f32 *) (p + 0xAC) = c88;
    *(f32 *) (p + 0xA8) = c88;
    *(f32 *) (p + 0xB0) = c88;
    *(u32 *) (p + 0xA0) = 2;
    *(u32 *) (p + 0xD0) = 0;
    *(u32 *) (p + 0xCC) = 0;
    *(u32 *) (p + 0xC4) = 0xFFFFFFFF;
    *(u32 *) (p + 0xC8) = *(u32 *) (p + 0xC4) + 1;
    *(u32 *) (p + 0xE4) = 0;
    *(f32 *) (p + 0x298) = c8c;
    *(f32 *) (p + 0x294) = c8c;
    *(f32 *) (p + 0x290) = c8c;
    *(f32 *) (p + 0x29C) = c8c;
    *(f32 *) (p + 0x280) = c28;
    *(f32 *) (p + 0x284) = c2c;
    *(V2i *) (p + 0x310) = *(V2i *) (p + 0x280);
    *(u32 *) (p + 0x318) = *(u32 *) (p + 0x288);
    *(u32 *) (p + 0x31C) = *(u32 *) (p + 0x28C);
    *(V2i *) (p + 0x320) = *(V2i *) (p + 0x290);
    *(V2i *) (p + 0x328) = *(V2i *) (p + 0x298);
    *(f32 *) (p + 0x330) = *(f32 *) (p + 0x2A0);
    *(f32 *) (p + 0x334) = *(f32 *) (p + 0x2A4);
    *(V2i *) (p + 0x338) = *(V2i *) (p + 0x2A8);
    *(V2i *) (p + 0x2E0) = *(V2i *) (p + 0x310);
    *(u32 *) (p + 0x2E8) = *(u32 *) (p + 0x318);
    *(u32 *) (p + 0x2EC) = *(u32 *) (p + 0x31C);
    *(V2i *) (p + 0x2F0) = *(V2i *) (p + 0x320);
    *(V2i *) (p + 0x2F8) = *(V2i *) (p + 0x328);
    *(f32 *) (p + 0x300) = *(f32 *) (p + 0x330);
    *(f32 *) (p + 0x304) = *(f32 *) (p + 0x334);
    *(V2i *) (p + 0x308) = *(V2i *) (p + 0x338);
    *(V2i *) (p + 0x2B0) = *(V2i *) (p + 0x2E0);
    *(u32 *) (p + 0x2B8) = *(u32 *) (p + 0x2E8);
    *(u32 *) (p + 0x2BC) = *(u32 *) (p + 0x2EC);
    *(V2i *) (p + 0x2C0) = *(V2i *) (p + 0x2F0);
    *(V2i *) (p + 0x2C8) = *(V2i *) (p + 0x2F8);
    *(f32 *) (p + 0x2D0) = *(f32 *) (p + 0x300);
    *(f32 *) (p + 0x2D4) = *(f32 *) (p + 0x304);
    *(V2i *) (p + 0x2D8) = *(V2i *) (p + 0x308);
    {
        f32 c30 = lbl_80388F30;
        f32 c34 = lbl_80388F34;
        f32 c38 = lbl_80388F38;
        f32 c3c = lbl_80388F3C;
        f32 c40 = lbl_80388F40;
        f32 c44 = lbl_80388F44;
        f32 c48 = lbl_80388F48;
    *(f32 *) (p + 0x284) = *(f32 *) (p + 0x284) + c30;
    *(f32 *) (p + 0x2B0) = *(f32 *) (p + 0x2B0) + c34;
    *(f32 *) (p + 0x2D0) = c38;
    *(f32 *) (p + 0x2E4) = *(f32 *) (p + 0x2E4) + c3c;
    *(f32 *) (p + 0x304) = c38;
    *(f32 *) (p + 0x310) = *(f32 *) (p + 0x310) + c34;
    *(f32 *) (p + 0x314) = *(f32 *) (p + 0x314) + c3c;
    *(f32 *) (p + 0x330) = c38;
    *(f32 *) (p + 0x334) = c38;
    *(f32 *) (p + 0x340) = *(f32 *) (p + 0x280) - c40;
    *(f32 *) (p + 0x344) = *(f32 *) (p + 0x284) - c44;
    *(f32 *) (p + 0x364) = c88;
    *(f32 *) (p + 0x360) = c88;
    *(f32 *) (p + 0x358) = c88;
    *(f32 *) (p + 0x354) = c88;
    *(f32 *) (p + 0x350) = c88;
    *(f32 *) (p + 0x35C) = c48;
    *(f32 *) (p + 0x370) = *(f32 *) (p + 0x2B0) - c40;
    *(f32 *) (p + 0x374) = *(f32 *) (p + 0x2B4) - c44;
    *(f32 *) (p + 0x394) = c88;
    *(f32 *) (p + 0x390) = c88;
    *(f32 *) (p + 0x388) = c88;
    *(f32 *) (p + 0x384) = c88;
    *(f32 *) (p + 0x380) = c88;
    *(f32 *) (p + 0x38C) = c48;
    *(f32 *) (p + 0x3A0) = *(f32 *) (p + 0x2E0) - c40;
    *(f32 *) (p + 0x3A4) = *(f32 *) (p + 0x2E4) - c44;
    *(f32 *) (p + 0x3C4) = c88;
    *(f32 *) (p + 0x3C0) = c88;
    *(f32 *) (p + 0x3B8) = c88;
    *(f32 *) (p + 0x3B4) = c88;
    *(f32 *) (p + 0x3B0) = c88;
    *(f32 *) (p + 0x3BC) = c48;
    *(f32 *) (p + 0x3D0) = *(f32 *) (p + 0x310) - c40;
    *(f32 *) (p + 0x3D4) = *(f32 *) (p + 0x314) - c44;
    *(f32 *) (p + 0x3F4) = c88;
    *(f32 *) (p + 0x3F0) = c88;
    *(f32 *) (p + 0x3E8) = c88;
    *(f32 *) (p + 0x3E4) = c88;
    *(f32 *) (p + 0x3E0) = c88;
    *(f32 *) (p + 0x3EC) = c48;
    }
    }
    if ((s8) *(u8 *) (p + 0x76) != 0) {
        fn_80196640(0x10100020, 0x45, 0x41, 3, 0);
    }
    lbl_80385B0C = 0;
    fn_80015E80();
    id = *(u8 *) (p + 0x8B);
    switch ((s8) id) {
    case 5:
        lbl_80385E08 = lbl_80388E88;
        break;
    case 9:
    case 17:
    case 22:
    case 24:
    case 25:
        fn_800AC9BC(1);
        break;
    default:
        fn_800AC9BC(0);
        break;
    }
    switch ((s32) *(u8 *) (p + 0x8B)) {
    case 0xB:
        *(s8 *) (p + 0x7F) = 1;
        break;
    default:
        *(s8 *) (p + 0x7F) = 0;
        break;
    }
    fn_800B0E18(0, 0);
    fn_800B0E18(1, 0);
    id = *(u8 *) (p + 0x8B);
    if ((s8) id != 0x16) {
        if (((s8) id < 0x16) && ((s8) id < 5)) {
            if ((s8) id >= 3) {
                if ((s32) fn_80110754(1) != 0) {
                    fn_800B0E18(0, (u32) lbl_80388F4C);
                }
                if ((s32) fn_80110754(2) != 0) {
                    fn_800B0E18(1, (u32) lbl_80388F54);
                }
            }
        }
    } else {
        if ((s32) fn_80110754(1) != 0) {
            fn_800B0E18(0, (u32) lbl_80388F5C);
        }
        if ((s32) fn_80110754(2) != 0) {
            fn_800B0E18(1, (u32) lbl_80388F64);
        }
    }
    fn_800B0F7C(1);
    fn_800B0F00(1);
    fn_800B0EC4((u32) fn_800AAEC8);
    fn_800B0EB0((u32) fn_800AA8A4);
    fn_800B0E9C((u32) fn_800AAD1C);
    fn_800B0E74((u32) fn_800AA800);
    fn_800B0EEC(1);
}
