#include "types.h"
s32 fn_801A825C();
s32 fn_801CDF60();
s32 fn_801D6BC0();
s32 fn_801D979C();
s32 fn_801E04E8();
u32 fn_801E0538(char *, ...);
s32 fn_801E07B8();
s32 fn_801E080C();
u32 fn_801E082C();
s32 fn_801E08F8();
u32 fn_801E0934();
u32 fn_801E0940();
u32 fn_801E3908();
u32 fn_801E3E14();
u32 fn_801E4218();
u32 fn_801E4398();
u32 fn_801E4E98();
u32 fn_801E5FEC();
s32 fn_801E6078();
extern u8 lbl_8021BE28[];

s32 fn_801E5904(u8 *arg0)
{
    s32 temp_r0;
    s32 var_r3;
    s32 temp_r28;
    s32 temp_r30;
    u8 *temp_r27;
    u8 *temp_r31;
    u8 *temp_r3;
    u32 temp_vptr;

    temp_r0 = (*(s32 *)((u8 *)(arg0) + 0x8));
    switch (temp_r0) {
    case 0:
        break;
    case 1:
        temp_r0 = (*(s32 *)((u8 *)(arg0) + 0x1C0));
        temp_r30 = (*(s32 *)((u8 *)(arg0) + 0x40));
        if (temp_r0 == 1) {
            if (fn_801E07B8((*(u32 *)((u8 *)(arg0) + 0x44))) == 2) {
                var_r3 = -1;
            } else {
                temp_r3 = (u8 *)(*(u32 *)((u8 *)(arg0) + 0x1D0));
                if (temp_r3 != NULL) {
                    temp_vptr = (*(u32 *)((u8 *)(temp_r3) + 0x0));
                    ((void (*)(void))(*(u32 *)((u8 *)(temp_vptr) + 0x14)))();
                }
                temp_r31 = lbl_8021BE28;
                fn_801E082C((*(u32 *)((u8 *)(arg0) + 0x44)), (*(u32 *)((u8 *)(arg0) + 0x1B8)), (*(u32 *)((u8 *)(arg0) + 0x1C4)), (*(u32 *)((u8 *)(arg0) + 0x1C8)), (*(u32 *)((u8 *)(arg0) + 0x1CC)));
                if (fn_801E080C((*(u32 *)((u8 *)(arg0) + 0x44))) == -1) {
                    (*(u32 *)((u8 *)(arg0) + 0x8)) = 4;
                    fn_801E3E14(-0x66);
                    fn_801E0538((char *)(temp_r31 + 0x5C), (*(u32 *)((u8 *)(arg0) + 0x1B8)));
                    var_r3 = -1;
                    (*(u32 *)((u8 *)(arg0) + 0x1C0)) = 0;
                } else {
                    fn_801E3908(arg0);
                    var_r3 = 1;
                }
            }
            if (var_r3 == 1) {
                (*(u32 *)((u8 *)(arg0) + 0x1C0)) = 0;
            }
        }
        if ((*(s32 *)((u8 *)(arg0) + 0x294)) == 1) {
            temp_r27 = (u8 *)arg0 + 0x294;
            temp_r28 = fn_801D979C((*(u32 *)((u8 *)(arg0) + 0x40)));
            var_r3 = fn_801E6078(temp_r27);
            if (temp_r28 == 3) {
                if ((var_r3 != 2) && (((s32 (*)(u8 *, s32))(*(u32 *)((u8 *)(*(u32 *)((u8 *)(temp_r27) + 0xC)) + 0x24)))((*(u8 **)((u8 *)(temp_r27) + 0xC)), 1) != 0)) {
                    goto skip_5b0c;
                }
                fn_801E4E98(arg0);
                if ((s8) (*(u8 *)((u8 *)(arg0) + 0x76)) == 0) {
                    fn_801E4398(arg0, 0);
                }
                if (((s32) (*(u8 *)((u8 *)(arg0) + 0x74)) == 1) && (fn_801CDF60((*(u32 *)((u8 *)(arg0) + 0x40))) != 0)) {
                    fn_801E0538((char *)(temp_r31 + 0x88));
                }
                if ((s8) (*(u8 *)((u8 *)(arg0) + 0x76)) == 0) {
                    fn_801E5FEC(temp_r27, 0);
                }
            }
        } else if (fn_801D979C((*(u32 *)((u8 *)(arg0) + 0x40))) == 3) {
            fn_801E4E98(arg0);
            if ((s8) (*(u8 *)((u8 *)(arg0) + 0x76)) == 0) {
                fn_801E4398(arg0, 0);
            }
            if (((s32) (*(u8 *)((u8 *)(arg0) + 0x74)) == 1) && (fn_801CDF60((*(u32 *)((u8 *)(arg0) + 0x40))) != 0)) {
                fn_801E0538((char *)(temp_r31 + 0x88));
            }
        }
skip_5b0c:
        var_r3 = fn_801D979C((s32) temp_r30);
        if ((var_r3 == 4) || (var_r3 == 6)) {
            (*(u32 *)((u8 *)(arg0) + 0x8)) = 2;
            fn_801E0940(arg0);
        }
        break;
    case 3:
        break;
    case 2:
        temp_r0 = (*(u8 *)((u8 *)(arg0) + 0x75));
        temp_r28 = (*(s32 *)((u8 *)(arg0) + 0x40));
        if (temp_r0 == 1) {
            if (fn_801A825C((*(u32 *)((u8 *)(arg0) + 0x4C))) == 0) {
                if (fn_801D6BC0(temp_r28) != 0) {
                    fn_801E0538((char *)(temp_r31 + 0xB4));
                }
                (*(u8 *)((u8 *)(arg0) + 0x75)) = 0U;
            }
        } else {
            fn_801E4218();
        }
        if (fn_801D979C(temp_r28) == 6) {
            (*(u32 *)((u8 *)(arg0) + 0x8)) = 3;
        }
        break;
    }
    if (((u32) (*(u32 *)((u8 *)(arg0) + 0x44)) != 0U) && (fn_801E08F8() != 0)) {
        (*(u32 *)((u8 *)(arg0) + 0x8)) = 4;
    }
    if (((u32) (*(u32 *)((u8 *)(arg0) + 0x4C)) != 0U) && (fn_801E04E8() == 1)) {
        (*(u32 *)((u8 *)(arg0) + 0x8)) = 4;
    }
    fn_801E0934(arg0);
    return 0;
}
