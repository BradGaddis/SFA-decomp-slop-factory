#include "types.h"
u32 fn_80184810();
extern f32 lbl_8038ACD8;

void fn_8016A5EC(u8 *arg0)
{
    u8 sp17;
    s8 sp16;
    s8 sp15;
    s8 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    s8 temp_r5;
    s8 temp_r5_2;
    s8 temp_r6;
    s8 temp_r6_2;
    u8 *temp_r31;

    temp_r0 = (*(u32 *)((u8 *)(arg0) + 0x60));
    temp_r31 = (u8 *)(*(u32 *)((u8 *)(arg0) + 0x8C));
    switch (temp_r0) {                              /* irregular */
    case 1:
        sp17 = (*(u8 *)((u8 *)(arg0) + 0x64));
        temp_r6 = (s8) (lbl_8038ACD8 * (*(f32 *)((u8 *)(temp_r31) + 0x40)));
        temp_r5 = (s8) (lbl_8038ACD8 * (*(u32 *)((u8 *)(temp_r31) + 0x44)));
        sp14 = temp_r6;
        sp15 = temp_r5;
        sp16 = (s8) (lbl_8038ACD8 * (*(f32 *)((u8 *)(temp_r31) + 0x48)));
        sp10 = (s32) sp14;
        fn_80184810(5, &sp10, temp_r5, temp_r6, lbl_8038ACD8);
        /* fallthrough */
    case 0:
        sp17 = (*(u8 *)((u8 *)(arg0) + 0x64));
        temp_r6_2 = (s8) (lbl_8038ACD8 * (*(f64 *)((u8 *)(temp_r31) + 0x28)));
        temp_r5_2 = (s8) (lbl_8038ACD8 * (*(u32 *)((u8 *)(temp_r31) + 0x2C)));
        sp14 = temp_r6_2;
        sp15 = temp_r5_2;
        sp16 = (s8) (lbl_8038ACD8 * (*(f32 *)((u8 *)(temp_r31) + 0x30)));
        spC = (s32) sp14;
        fn_80184810(4, &spC, temp_r5_2, temp_r6_2, lbl_8038ACD8);
        return;
    case 2:
        sp14 = 0;
        sp15 = 0;
        sp16 = 0;
        sp17 = (*(u8 *)((u8 *)(arg0) + 0x64));
        sp8 = (s32) sp14;
        fn_80184810(5, &sp8, 0);
        return;
    }
}
