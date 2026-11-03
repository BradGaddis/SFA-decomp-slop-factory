#include "types.h"
extern u32 fn_8003D1D4();
extern u32 fn_80123034();
extern u32 fn_80123238();
extern u32 fn_801239BC();

extern void fn_12_C5E0();
extern void fn_12_D458();
extern const f32 lbl_12_rodata_664[];
extern const f32 lbl_12_rodata_668[];
extern const f32 lbl_12_rodata_66C[];
extern u8 lbl_802B2900[];

u32 fn_12_C410(u32 arg0, u32 arg1) {
    f32 var_f0;
    s8 temp_r0;
    u32 temp_r3;
    u32 temp_ret;
    u8 temp_r3_2;
    u8 temp_r4;
    u32 temp_u32;

    temp_ret = fn_8003D1D4(lbl_802B2900, arg0, -1U, 0x220U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, 0x67);
        *( u16 * )( temp_r3 + 0xC8 ) = 0x9100;
        *( u32 * )( temp_r3 + 0xC4 ) = (u32) fn_801239BC;
        *( u32 * )( temp_r3 + 0x20 ) = (u32) fn_12_C5E0;
        *( u32 * )( temp_r3 + 0x2C ) = (u32) fn_80123034;
        if (fn_80123238(temp_r3, arg1) != 0) {
            *( s16 * )( temp_r3 + 0x1FA ) = (s16) *( s16 * )( arg1 + 0x2C );
            *( s32 * )( temp_r3 + 0xA8 ) = 0x622;
            fn_8001F4C0((void *) temp_r3, 0x1F40);
            temp_r3_2 = *( u8 * )( arg1 + 0x32 );
            *( u16 * )( temp_r3 + 0xE4 ) = temp_r3_2 ? (u32) temp_r3_2 : 1;
            temp_r4 = *( u8 * )( arg1 + 0x33 );
            if (temp_r4 != 0) {
                var_f0 = lbl_12_rodata_664[0] * (f32) temp_r4;
            } else {
                var_f0 = lbl_12_rodata_668[0];
            }
            *( f32 * )( temp_r3 + 0x1F4 ) = var_f0;
            *( s16 * )( temp_r3 + 0x1C4 ) = 0x2E;
            *( f32 * )( temp_r3 + 0x1CC ) = lbl_12_rodata_66C[0];
            *( f32 * )( temp_r3 + 0x1D0 ) = lbl_12_rodata_664[0];
            *( s8 * )( temp_r3 + 0x1C6 ) = 2;
            *( s8 * )( temp_r3 + 0x1C7 ) = 2;
            *( u32 * )( temp_r3 + 0x1D8 ) = (u32) fn_12_D458;
            temp_r0 = *( u8 * )( arg1 + 0x31 ) & 0xF;
            switch (temp_r0) {                      /* irregular */
            case 15:
                *( s8 * )( temp_r3 + 0x204 ) = temp_r0;
                fn_8001F4C0((void *) temp_r3, 0xFA0);
                /* fallthrough */
            default:
            case 1:
                *( s8 * )( temp_r3 + 0x206 ) = 5;
                break;
            case 2:
                *( s8 * )( temp_r3 + 0x206 ) = 6;
                break;
            case 3:
                *( s8 * )( temp_r3 + 0x206 ) = 7;
                break;
            }
        } else {
            fn_8003CFD0(lbl_802B2900, temp_r3);
        }
    }
    return temp_r3;
}