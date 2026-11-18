#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802493F0;
__declspec(section ".data") extern M2C_UNK lbl_80249420;
extern s32 lbl_80385B0C;
extern f32 lbl_80385E08;
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern const f32 lbl_80388EA0;
extern const f32 lbl_80388EA8;
extern const f32 lbl_80388EAC;
extern const f32 lbl_80388EB4;
extern const f32 lbl_80388EC4;
extern const f32 lbl_80388F1C;
extern const f32 lbl_80388F20;
extern const f32 lbl_80388F28;
extern f32 lbl_80388F2C;
extern const f32 lbl_80388F30;
extern const f32 lbl_80388F34;
extern f32 lbl_80388F38;
extern const f32 lbl_80388F3C;
extern const f32 lbl_80388F40;
extern const f32 lbl_80388F44;
extern f32 lbl_80388F48;
extern M2C_UNK lbl_80388F4C;
extern M2C_UNK lbl_80388F54;
extern M2C_UNK lbl_80388F5C;
extern M2C_UNK lbl_80388F64;

    extern M2C_UNK fn_800AA800;
    extern M2C_UNK fn_800AAD1C;
    extern M2C_UNK fn_800AA8A4;
    extern M2C_UNK fn_800AAEC8;
void fn_800AC184(u32 arg0) {
    s32 var_r28_2;
    s32 var_r28;
    u8 temp_r0;
    s32 var_r29;
    u8 temp_r0_2;

    M2C_FIELD(arg0, f32 *, 0x200) = (f32) lbl_80388F1C;
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) lbl_80388E8C;
    if (M2C_FIELD(arg0, f32 *, 0x204)) M2C_FIELD(arg0, f32 *, 0x208) = (f32) lbl_80388F20;
    M2C_FIELD(arg0, f32 *, 0x210) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x214) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) lbl_80388E8C;
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x224) = (f32) lbl_80388E8C;
    M2C_FIELD(arg0, f32 *, 0x228) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, s32 *, 0x230) = 0x71C;
    M2C_FIELD(arg0, s32 *, 0x234) = 0x31C7;
    M2C_FIELD(arg0, s32 *, 0x238) = 0;
    M2C_FIELD(&lbl_802493F0, f32 *, 0) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_80249420, f32 *, 0) = (f32) lbl_80388E8C;
    M2C_FIELD(&lbl_802493F0, f32 *, 4) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_802493F0, f32 *, 8) = (f32) lbl_80388EAC;
    M2C_FIELD(&lbl_802493F0, f32 *, 0xC) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_802493F0, f32 *, 0x10) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_802493F0, f32 *, 0x14) = (f32) lbl_80388E8C;
    M2C_FIELD(&lbl_802493F0, f32 *, 0x18) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_802493F0, f32 *, 0x1C) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_802493F0, f32 *, 0x20) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_802493F0, f32 *, 0x24) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_802493F0, f32 *, 0x28) = (f32) lbl_80388EAC;
    M2C_FIELD(&lbl_802493F0, f32 *, 0x2C) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_80249420, f32 *, 4) = (f32) lbl_80388E8C;
    M2C_FIELD(&lbl_80249420, f32 *, 8) = (f32) lbl_80388E8C;
    M2C_FIELD(&lbl_80249420, f32 *, 0xC) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_80249420, f32 *, 0x10) = (f32) lbl_80388EB4;
    M2C_FIELD(&lbl_80249420, f32 *, 0x14) = (f32) lbl_80388EB4;
    M2C_FIELD(&lbl_80249420, f32 *, 0x18) = (f32) lbl_80388EB4;
    M2C_FIELD(&lbl_80249420, f32 *, 0x1C) = (f32) lbl_80388E88;
    M2C_FIELD(&lbl_80249420, f32 *, 0x20) = (f32) lbl_80388EB4;
    M2C_FIELD(&lbl_80249420, f32 *, 0x24) = (f32) lbl_80388EB4;
    M2C_FIELD(&lbl_80249420, f32 *, 0x28) = (f32) lbl_80388EB4;
    M2C_FIELD(&lbl_80249420, f32 *, 0x2C) = (f32) lbl_80388E88;
    fn_80177C48((u32) &lbl_80249420, (u32) &lbl_802493F0, 0x31C7U, lbl_80388EAC, lbl_80388E88, lbl_80388E8C);
    var_r28 = 0;
    do {
        fn_80177DE8(var_r28, 0);
        var_r28 += 1;
    } while (var_r28 < 8);
    var_r28_2 = 0;
    do {
        fn_80177E7C(var_r28_2, (s32) (u32) (u64) fn_80177EF0(var_r28_2, (s32) (u32) (u64) fn_80177EC8(var_r28_2, (s32) (u32) (u64) fn_80177E2C(var_r28_2, 1), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
        fn_80177F18(var_r28_2, 0x40);
        fn_80177DE8(var_r28_2, 1);
        var_r28_2 += 1;
    } while (var_r28_2 < 2);
    fn_80177F38(((s32)0), ((s32)0), ((s32)0));
    fn_80177E2C(0, 1);
    fn_8016255C(0, (s32) (u32) (u64) fn_80177E2C(1, 1), ((s32)0));
    fn_801625C0(((s32)0), ((s32)0), ((s32)0));
    fn_80162610(0);
    if (M2C_FIELD(arg0, s32 *, 0x250) & 0x200) {
        fn_80176098(lbl_80388E8C, lbl_80388E8C, lbl_80388E8C, lbl_80388E88);
        var_r29 = 0;
        do {
            fn_80177DE8(var_r29, var_r29 == 0);
            fn_80177EF0(var_r29, (s32) (u32) (u64) fn_80177EC8(var_r29, ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0), ((s32)0));
            var_r29 += 1;
        } while (var_r29 < 8);
    } else {
        fn_80176098(lbl_80388E88, lbl_80388E88, lbl_80388E88, lbl_80388E88);
    }
    fn_80180218(0x18E3U, lbl_80388EA0, lbl_80388EC4, lbl_80388EA8, ((s32)0), ((s32)0));
    M2C_FIELD(arg0, f32 *, 0xAC) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0xA8) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, s32 *, 0xA0) = 2;
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    M2C_FIELD(arg0, s32 *, 0xC4) = -1;
    M2C_FIELD(arg0, s32 *, 0xC8) = (s32) (M2C_FIELD(arg0, s32 *, 0xC4) + 1);
    M2C_FIELD(arg0, s32 *, 0xE4) = 0;
    M2C_FIELD(arg0, f32 *, 0x298) = (f32) lbl_80388E8C;
    M2C_FIELD(arg0, f32 *, 0x294) = (f32) lbl_80388E8C;
    M2C_FIELD(arg0, f32 *, 0x290) = (f32) lbl_80388E8C;
    M2C_FIELD(arg0, f32 *, 0x29C) = (f32) lbl_80388E8C;
    M2C_FIELD(arg0, f32 *, 0x280) = (f32) lbl_80388F28;
    M2C_FIELD(arg0, f32 *, 0x284) = (f32) lbl_80388F2C;
    M2C_FIELD(arg0, f32 *, 0x310) = (f32) M2C_FIELD(arg0, f32 *, 0x280);
    M2C_FIELD(arg0, f32 *, 0x314) = (f32) M2C_FIELD(arg0, f32 *, 0x284);
    M2C_FIELD(arg0, s32 *, 0x318) = (s32) M2C_FIELD(arg0, s32 *, 0x288);
    M2C_FIELD(arg0, s32 *, 0x31C) = (s32) M2C_FIELD(arg0, s32 *, 0x28C);
    M2C_FIELD(arg0, f32 *, 0x320) = (f32) M2C_FIELD(arg0, f32 *, 0x290);
    M2C_FIELD(arg0, f32 *, 0x324) = (f32) M2C_FIELD(arg0, f32 *, 0x294);
    M2C_FIELD(arg0, f32 *, 0x328) = (f32) M2C_FIELD(arg0, f32 *, 0x298);
    M2C_FIELD(arg0, f32 *, 0x32C) = (f32) M2C_FIELD(arg0, f32 *, 0x29C);
    M2C_FIELD(arg0, f32 *, 0x330) = (f32) M2C_FIELD(arg0, f32 *, 0x2A0);
    M2C_FIELD(arg0, f32 *, 0x334) = (f32) M2C_FIELD(arg0, f32 *, 0x2A4);
    M2C_FIELD(arg0, s32 *, 0x338) = (s32) M2C_FIELD(arg0, s32 *, 0x2A8);
    M2C_FIELD(arg0, s32 *, 0x33C) = (s32) M2C_FIELD(arg0, s32 *, 0x2AC);
    M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) M2C_FIELD(arg0, f32 *, 0x310);
    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) M2C_FIELD(arg0, f32 *, 0x314);
    M2C_FIELD(arg0, s32 *, 0x2E8) = (s32) M2C_FIELD(arg0, s32 *, 0x318);
    M2C_FIELD(arg0, s32 *, 0x2EC) = (s32) M2C_FIELD(arg0, s32 *, 0x31C);
    M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) M2C_FIELD(arg0, f32 *, 0x320);
    M2C_FIELD(arg0, f32 *, 0x2F4) = (f32) M2C_FIELD(arg0, f32 *, 0x324);
    M2C_FIELD(arg0, f32 *, 0x2F8) = (f32) M2C_FIELD(arg0, f32 *, 0x328);
    M2C_FIELD(arg0, f32 *, 0x2FC) = (f32) M2C_FIELD(arg0, f32 *, 0x32C);
    M2C_FIELD(arg0, f32 *, 0x300) = (f32) M2C_FIELD(arg0, f32 *, 0x330);
    M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(arg0, f32 *, 0x334);
    M2C_FIELD(arg0, s32 *, 0x308) = (s32) M2C_FIELD(arg0, s32 *, 0x338);
    M2C_FIELD(arg0, s32 *, 0x30C) = (s32) M2C_FIELD(arg0, s32 *, 0x33C);
    M2C_FIELD(arg0, f32 *, 0x2B0) = (f32) M2C_FIELD(arg0, f32 *, 0x2E0);
    M2C_FIELD(arg0, f32 *, 0x2B4) = (f32) M2C_FIELD(arg0, f32 *, 0x2E4);
    M2C_FIELD(arg0, s32 *, 0x2B8) = (s32) M2C_FIELD(arg0, s32 *, 0x2E8);
    M2C_FIELD(arg0, s32 *, 0x2BC) = (s32) M2C_FIELD(arg0, s32 *, 0x2EC);
    M2C_FIELD(arg0, f32 *, 0x2C0) = (f32) M2C_FIELD(arg0, f32 *, 0x2F0);
    M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) M2C_FIELD(arg0, f32 *, 0x2F4);
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) M2C_FIELD(arg0, f32 *, 0x2F8);
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) M2C_FIELD(arg0, f32 *, 0x2FC);
    M2C_FIELD(arg0, f32 *, 0x2D0) = (f32) M2C_FIELD(arg0, f32 *, 0x300);
    M2C_FIELD(arg0, f32 *, 0x2D4) = (f32) M2C_FIELD(arg0, f32 *, 0x304);
    M2C_FIELD(arg0, s32 *, 0x2D8) = (s32) M2C_FIELD(arg0, s32 *, 0x308);
    M2C_FIELD(arg0, s32 *, 0x2DC) = (s32) M2C_FIELD(arg0, s32 *, 0x30C);
    M2C_FIELD(arg0, f32 *, 0x284) = (f32) (M2C_FIELD(arg0, f32 *, 0x284) + lbl_80388F30);
    M2C_FIELD(arg0, f32 *, 0x2B0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2B0) + lbl_80388F34);
    M2C_FIELD(arg0, f32 *, 0x2D0) = (f32) lbl_80388F38;
    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E4) + lbl_80388F3C);
    M2C_FIELD(arg0, f32 *, 0x304) = (f32) lbl_80388F38;
    M2C_FIELD(arg0, f32 *, 0x310) = (f32) (M2C_FIELD(arg0, f32 *, 0x310) + lbl_80388F34);
    M2C_FIELD(arg0, f32 *, 0x314) = (f32) (M2C_FIELD(arg0, f32 *, 0x314) + lbl_80388F3C);
    M2C_FIELD(arg0, f32 *, 0x330) = (f32) lbl_80388F38;
    M2C_FIELD(arg0, f32 *, 0x334) = (f32) lbl_80388F38;
    M2C_FIELD(arg0, f32 *, 0x340) = (f32) (M2C_FIELD(arg0, f32 *, 0x280) - lbl_80388F40);
    M2C_FIELD(arg0, f32 *, 0x344) = (f32) (M2C_FIELD(arg0, f32 *, 0x284) - lbl_80388F44);
    M2C_FIELD(arg0, f32 *, 0x364) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x360) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x358) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x354) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x350) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x35C) = (f32) lbl_80388F48;
    M2C_FIELD(arg0, f32 *, 0x370) = (f32) (M2C_FIELD(arg0, f32 *, 0x2B0) - lbl_80388F40);
    M2C_FIELD(arg0, f32 *, 0x374) = (f32) (M2C_FIELD(arg0, f32 *, 0x2B4) - lbl_80388F44);
    M2C_FIELD(arg0, f32 *, 0x394) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x390) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x388) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x384) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x380) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x38C) = (f32) lbl_80388F48;
    M2C_FIELD(arg0, f32 *, 0x3A0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E0) - lbl_80388F40);
    M2C_FIELD(arg0, f32 *, 0x3A4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E4) - lbl_80388F44);
    M2C_FIELD(arg0, f32 *, 0x3C4) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3C0) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3B8) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3B4) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3B0) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3BC) = (f32) lbl_80388F48;
    M2C_FIELD(arg0, f32 *, 0x3D0) = (f32) (M2C_FIELD(arg0, f32 *, 0x310) - lbl_80388F40);
    M2C_FIELD(arg0, f32 *, 0x3D4) = (f32) (M2C_FIELD(arg0, f32 *, 0x314) - lbl_80388F44);
    M2C_FIELD(arg0, f32 *, 0x3F4) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3F0) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3E8) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3E4) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3E0) = (f32) lbl_80388E88;
    M2C_FIELD(arg0, f32 *, 0x3EC) = (f32) lbl_80388F48;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x76) != 0) {
        fn_80196640(0x10100020, 0x45, 0x41, 3);
    }
    lbl_80385B0C = 0;
    fn_80015E80();
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x8B);
    switch ((s8) temp_r0) {
    case 5:
        *((s32 *) &lbl_80385E08) = lbl_80388E88;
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
    if ((s32) M2C_FIELD(arg0, u8 *, 0x8B) != 0xB) {
        M2C_FIELD(arg0, s8 *, 0x7F) = 0;
    } else {
        M2C_FIELD(arg0, s8 *, 0x7F) = 1;
    }
    fn_800B0E18(0, 0);
    fn_800B0E18(1, 0);
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x8B);
    if ((s8) temp_r0_2 != 0x16) {
        if (((s8) temp_r0_2 < 0x16) && ((s8) temp_r0_2 < 5)) {
            if ((s8) temp_r0_2 < 3) {

            } else {
                if (fn_80110754(1) != 0) {
                    fn_800B0E18(0, (s32) &lbl_80388F4C);
                }
                if (fn_80110754(2) != 0) {
                    fn_800B0E18(1, (s32) &lbl_80388F54);
                }
            }
        }
    } else {
        if (fn_80110754(1) != 0) {
            fn_800B0E18(0, (s32) &lbl_80388F5C);
        }
        if (fn_80110754(2) != 0) {
            fn_800B0E18(1, (s32) &lbl_80388F64);
        }
    }
    fn_800B0F7C(1);
    fn_800B0F00(1);
    fn_800B0EC4((s32) fn_800AAEC8);
    fn_800B0EB0((s32) fn_800AA8A4);
    fn_800B0E9C((s32) fn_800AAD1C);
    fn_800B0E74((s32) fn_800AA800);
    fn_800B0EEC(1);
}
