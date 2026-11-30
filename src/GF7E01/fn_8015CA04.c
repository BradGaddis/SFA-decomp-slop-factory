#include "types.h"
u32 fn_80157F44();
u32 fn_8015810C();
s32 fn_8015CB84();
s32 fn_8015FFD4();
u32 fn_80160030();
u8 fn_80174E1C();
s32 fn_80194654();
u32 fn_80194930();
u32 fn_80194B40();
u32 fn_801F75F0();
extern volatile u32 lbl_80215C08;

s32 fn_8015CA04(u32 arg0)
{
    u32 sp8;
    s32 temp_r25;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r26;
    u16 var_r25;
    u32 temp_r27;
    u32 temp_r29;
    u32 temp_r3_4;
    u8 *temp_r3;
    u8 *var_r24;

    temp_r3 = (u8 *)fn_80174E1C(&lbl_80215C08);
    temp_r29 = (*(u32 *)((u8 *)(temp_r3) + 0x0));
    temp_r25 = (*(u32 *)((u8 *)(temp_r3) + 0x4));
    temp_r3_2 = fn_80194654(arg0, 2, 1, 3, 0);
    if (0 > temp_r3_2) {
        fn_801F75F0(&lbl_80215C08, arg0);
        return 0;
    }
    temp_r27 = (temp_r29 * temp_r25 * 4) + 0x12;
    temp_r3_3 = fn_8015FFD4(temp_r27);
    if (!temp_r3_3) {
        fn_801F75F0(&lbl_80215C08 + 0x1C, temp_r27);
        return 0;
    }
    fn_80157F44();
    var_r24 = (u8 *)temp_r3_3 + fn_8015CB84(temp_r3_3, temp_r29, temp_r25);
    for (var_r26 = temp_r25 - 1; var_r26 >= 0; var_r26--) {
        for (var_r25 = 0; var_r25 < temp_r29; var_r25++) {
            fn_8015810C(var_r25, (u16) var_r26, &sp8);
            (*(u32 *)((u8 *)(var_r24) + 0x0)) = (s8) sp8;
            (*(u8 *)((u8 *)(var_r24) + 0x1)) = (u8) (sp8 >> 8U);
            (*(u8 *)((u8 *)(var_r24) + 0x2)) = (u8) (sp8 >> 0x10U);
            (*(u8 *)((u8 *)(var_r24) + 0x3)) = (s8) (sp8 >> 0x18U);
            var_r24 += 4;
        }
    }
    temp_r3_4 = fn_80194B40(temp_r3_2, temp_r3_3, temp_r27);
    if (temp_r3_4 < temp_r27) {
        fn_801F75F0(&lbl_80215C08 + 0x5C, temp_r3_4);
        fn_80194930(temp_r3_2);
        fn_80160030(temp_r3_3);
        return 0;
    }
    fn_80194930(temp_r3_2);
    fn_80160030(temp_r3_3);
    return 1;
}
