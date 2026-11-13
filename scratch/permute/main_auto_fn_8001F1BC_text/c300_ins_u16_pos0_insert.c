#include "types.h"
extern u32 fn_8001F344();
extern u32 fn_8001F394();

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80209F98;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern u32 lbl_80385CA0;
extern u32 lbl_80385CA4;
extern s8 lbl_80385CA8;
extern s8 lbl_80385CA9;
extern u8 lbl_80386148;

u32 fn_8001F1BC(u32 arg0, u32 arg1) {
    u16 s0;
    M2C_UNK *var_r29;
    s32 temp_r28;
    s32 var_r0;
    s32 var_r3;
    u32 temp_r3;
    u32 temp_r3_2;

    lbl_80385CA8 = (s8) arg0;
    lbl_80385CA9 = (s8) arg1;
    memset(&lbl_802A3050, 0, 0x1A68);
    if ((u8) arg0 == 1) {
        var_r29 = &lbl_80209F98;
        var_r0 = 0;
        var_r3 = 0x27;
    } else if ((u8) arg1 != 1) {
        var_r29 = (int *)((u8 *)&lbl_80209F98 + 0x14);
        var_r0 = 0;
        var_r3 = 0x27;
    } else {
        var_r29 = (int *)((u8 *)&lbl_80209F98 + 0x28);
        var_r0 = 0x10;
        var_r3 = 0x22;
    }
    temp_r28 = ((var_r3 - var_r0) * 0x28) + 0x20;
    if ((u32) lbl_80385CA0 != 0) {
        fn_80160030((s32) lbl_80385CA0);
        lbl_80385CA0 = 0;
    }
    temp_r3 = fn_8015FFD4(temp_r28);
    lbl_80385CA0 = temp_r3;
    lbl_80385CA0 = temp_r3;
    if (temp_r3 != 0) {
        if ((s8) lbl_80386148 != 0) {
            fn_800C53EC((s32) temp_r3, (s32) fn_8001F394);
        } else {
            fn_8001A884((s32) temp_r3, (s32) var_r29, temp_r28, (s32) fn_8001F394);
        }
    }
    if ((u8) arg0 != 1) {
        if ((u32) lbl_80385CA4 != 0) {
            fn_80160030((s32) lbl_80385CA4);
            lbl_80385CA4 = 0;
        }
        temp_r3_2 = fn_8015FFD4(0x1448);
        lbl_80385CA4 = temp_r3_2;
        lbl_80385CA4 = temp_r3_2;
        if (temp_r3_2 != 0) {
            if ((s8) lbl_80386148 != 0) {
                fn_800C53EC((s32) temp_r3_2, (s32) fn_8001F344);
            } else {
                fn_8001A884((s32) temp_r3_2, (s32) ((u8 *)&lbl_80209F98 + 0x3C), 0x1448, (s32) fn_8001F344);
            }
        }
    }
    return 0U;
}
