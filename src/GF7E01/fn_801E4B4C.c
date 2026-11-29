#pragma ppc_unroll_factor_limit 1
#include "types.h"
u32 fn_801A834C();
s32 fn_801D6684();
s32 fn_801D6858();
s32 fn_801D7034();
s32 fn_801D947C();
u32 fn_801DFB98();
u32 fn_801E0538(u8 *, ...);
u32 fn_801E07D8();
u32 fn_801E0938();
u32 fn_801E093C();
u32 fn_801E0C4C();
u32 fn_801E0C84();
s32 fn_801E0CA0();
s32 fn_801E26F4();
u32 fn_801E3E14();
s32 fn_801E3ED8();
u32 fn_801E420C();
s32 fn_801E5250();
u32 fn_801E5338();
u32 fn_801E5D98();
u32 fn_801E5FEC();
u32 fn_801E6118();
u32 fn_801E61A4();
u32 fn_801FA8A0();
u32 fn_801FA8E4();
s32 strlen();
extern u8 lbl_8021B998;

void fn_801E4B4C(u8 * __restrict arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *self = arg0;
    u8 *base = &lbl_8021B998;
    s32 sp8;
    s8 __attribute__((aligned(16))) temp_r25;
    u32 temp_r26_2;
    u32 temp_r26;
    u8 *var_r4;

    (*(u32 *)((u8 *)(self) + 0x1D0)) = (s32) (*(u32 *)((u8 *)(self) + 0x1D4));
    temp_r26 = (*(u32 *)((u8 *)(self) + 0x40));
    if (temp_r26 != 0U) {
        fn_801E5338();
        (*(u32 *)((u8 *)(self) + 0x8)) = 0;
        if (fn_801D7034(temp_r26) != 0) {
            fn_801E3E14(-0x134);
            fn_801E0538(base + 0x170);
        }
        fn_801E6118(self + 0x294);
        (*(u32 *)((u8 *)(self) + 0x2B4)) = 0;
        if ((u32) (*(u32 *)((u8 *)(self) + 0x44)) != 0U) {
            fn_801E07D8();
        }
        fn_801A834C((*(u32 *)((u8 *)(self) + 0x4C)));
    }
    fn_801E420C();
    if ((u32) (*(u32 *)((u8 *)(self) + 0x40)) != 0U) {
        if (fn_801E26F4(self) != 0) {
            fn_801E0538(base + 0x1BC);
        } else {
            fn_801E5D98(self);
            fn_801E0C4C(self);
            if (fn_801E0CA0(self) != 0) {
                fn_801E0538(base + 0x1E8);
            } else {
                fn_801E0C84(self);
                fn_801DFB98(self);
                goto block_12;
            }
        }
    } else {
block_12:
        (*(u32 *)((u8 *)(self) + 0x80)) = 0;
        (*(u32 *)((u8 *)(self) + 0x84)) = 0;
        if (fn_801D6684((*(u32 *)((u8 *)(self) + 0x40))) != 0) {
            fn_801E3E14(-0x137);
            fn_801E0538(base + 0x214);
        }
        temp_r25 = (s8) (*(u8 *)((u8 *)(self) + 0x76));
        if (fn_801E5250(self) == 0) {
            fn_801E0538(base + 0xF4);
        } else {
            temp_r26_2 = (*(u32 *)((u8 *)(self) + 0x40));
            if (((s8) (*(u8 *)((u8 *)(self) + 0x76)) != 0) || (temp_r25 != 0)) {
                if ((fn_801E3ED8() == 1) && ((s32) (*(u32 *)((u8 *)(self) + 0xC)) == 1)) {
                    if (fn_801D947C(temp_r26_2, 6, &sp8) == 0) {
                        if (sp8 == 1) {
                            fn_801E5338(self);
                        }
                    } else {
                        fn_801E5338(self);
                    }
                }
                if (fn_801D6858(temp_r26_2, temp_r25) != 0) {
                    fn_801E3E14(-0x136);
                    var_r4 = (u8 *)base + 0x144;
                    if (temp_r25 == 1) {
                        var_r4 = (u8 *)base + 0x140;
                    }
                    fn_801E0538(base + 0x11C, var_r4);
                }
                fn_801E5FEC(self + 0x294, temp_r25);
                (*(u8 *)((u8 *)(self) + 0x76)) = (temp_r25 & ~0xFFFFFF00);
            }
        }
        fn_801E5FEC(self + 0x294, 1);
        fn_801E61A4(self + 0x294);
        (*(u32 *)((u8 *)(self) + 0x88)) = 0;
        (*(u8 *)((u8 *)(self) + 0x75)) = 0;
        (*(u32 *)((u8 *)(self) + 0x8)) = 1;
    }
    if (strlen(arg1) > (s32) (*(u32 *)((u8 *)(self) + 0x1BC))) {
        fn_801E0538(base + 0x64);
        fn_801FA8A0((*(u32 *)((u8 *)(self) + 0x1B8)), arg1, (*(u32 *)((u8 *)(self) + 0x1BC)));
    } else {
        fn_801FA8E4((*(u32 *)((u8 *)(self) + 0x1B8)), arg1);
    }
    (*(u32 *)((u8 *)(self) + 0x1C4)) = 0;
    (*(u32 *)((u8 *)(self) + 0x1C8)) = 0;
    (*(u32 *)((u8 *)(self) + 0x1CC)) = 0xFFFFF;
    (*(u32 *)((u8 *)(self) + 0x1C0)) = 1;
    fn_801E093C(self, arg2, arg3, 0xFFFFF);
    fn_801E0938(self, arg2, arg3);
}
