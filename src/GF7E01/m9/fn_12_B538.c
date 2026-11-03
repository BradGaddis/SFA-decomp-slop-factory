#include "types.h"
extern u32 fn_8003D1D4();
extern u32 fn_80123034();
extern u32 fn_80123238();
extern u32 fn_801239BC();
extern void fn_12_B6EC();
extern u32 lbl_12_rodata_524[];
extern const f32 lbl_12_rodata_568[];
extern const f32 lbl_12_rodata_588[];
extern const f32 lbl_12_rodata_590[];
extern const f32 lbl_12_rodata_594[];
extern const f32 lbl_12_rodata_5AC[];
extern u8 lbl_802B2900[];

u32 fn_12_B538(u32 arg0, u32 arg1) {
    s32 sp[3];
    f32 var_f0;
    u32 temp_r3;
    u32 temp_ret;
    u8 temp_r3_2;
    u8 temp_r4;
    u32 var_r0;

    temp_ret = fn_8003D1D4(lbl_802B2900, arg0, -1U, 0x200U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, 0x60);
        *( u16 * )( temp_r3 + 0xC8 ) = 0xC100;
        *( u32 * )( temp_r3 + 0xC4 ) = (u32) fn_801239BC;
        *( u32 * )( temp_r3 + 0x20 ) = (u32) fn_12_B6EC;
        *( u32 * )( temp_r3 + 0x2C ) = (u32) fn_80123034;
        if (fn_80123238(temp_r3, arg1) != 0) {
            *( s32 * )( temp_r3 + 0xA8 ) = 0x5F4;
            fn_8001F4C0((void *) temp_r3, 0xFA);
            temp_r3_2 = *( u8 * )( arg1 + 0x32 );
            *( u16 * )( temp_r3 + 0xE4 ) = temp_r3_2 ? (u32) temp_r3_2 : 2;
            temp_r4 = *( u8 * )( arg1 + 0x33 );
            if (temp_r4 != 0) {
                var_f0 = lbl_12_rodata_568[0] * (f32) temp_r4;
            } else {
                var_f0 = lbl_12_rodata_588[0];
            }
            *( f32 * )( temp_r3 + 0x180 ) = var_f0;
            *( s8 * )( temp_r3 + 0x1FD ) = (*( u8 * )( arg1 + 0x31 ) & 0xF) == 0xF;
            *( u16 * )( temp_r3 + 0x1C4 ) = 0x2B;
            *( f32 * )( temp_r3 + 0x1CC ) = lbl_12_rodata_5AC[0];
            *( f32 * )( temp_r3 + 0x1D0 ) = lbl_12_rodata_590[0];
            sp[0] = lbl_12_rodata_524[0];
            sp[1] = lbl_12_rodata_524[1];
            sp[2] = lbl_12_rodata_524[2];
            fn_80123C54(temp_r3, temp_r3 + 0x40, (u32) sp, 0U, 0U, lbl_12_rodata_594[0]);
            fn_80123D10(temp_r3);
        } else {
            fn_8003CFD0(lbl_802B2900, temp_r3);
        }
    }
    return temp_r3;
}
