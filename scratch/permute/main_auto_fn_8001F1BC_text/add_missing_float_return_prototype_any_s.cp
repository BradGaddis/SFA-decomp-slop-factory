#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001A884(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800C53EC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);
extern "C" M2C_UNK fn_80160030(M2C_UNK);

extern "C" u32 fn_8001F344();
extern "C" u32 fn_8001F394();

extern "C" void *memset(void *, int, u32);
__declspec(section ".data") extern M2C_UNK lbl_80209F98;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern "C" u32 lbl_80385CA0;
extern "C" u32 lbl_80385CA4;
extern "C" s8 lbl_80385CA8;
extern "C" s8 lbl_80385CA9;
extern "C" u8 lbl_80386148;

extern "C" u32 fn_8001F1BC(u32 arg0, u32 arg1) {
    u32 temp_r3;
    s32 temp_r28;
    s32 var_r0;
    s32 var_r3;
    M2C_UNK *var_r29;
    M2C_UNK *base;
    u32 temp_r3_2;

    lbl_80385CA8 = (s8) arg0;
    lbl_80385CA9 = (s8) arg1;
    base = &lbl_80209F98;
    var_r29 = base;
    memset(&lbl_802A3050, 0, 0x1A68);
    if ((u8) arg0 == 1) {
        var_r0 = 0;
        var_r3 = 0x27;
    } else if ((u8) arg1 != 1) {
        var_r29 = (M2C_UNK *)((u8 *)base + 0x14);
        var_r0 = 0;
        var_r3 = 0x27;
    } else {
        var_r29 = (M2C_UNK *)((u8 *)base + 0x28);
        var_r0 = 0x10;
        var_r3 = 0x22;
    }
    temp_r28 = ((var_r3 - var_r0) * 0x28) + 0x20;
    if ((u32) lbl_80385CA0 != 0) {
        fn_80160030((s32) lbl_80385CA0);
        lbl_80385CA0 = 0;
    }
    temp_r3 = fn_8015FFD4(temp_r28);
    *((s32 *) &lbl_80385CA0) = temp_r3;
    *((s32 *) &lbl_80385CA0) = temp_r3;
    if (temp_r3 != 0) {
        if ((s8) lbl_80386148 != 0) {
            fn_800C53EC((s32) temp_r3, (s32) fn_8001F394);
        } else {
            fn_8001A884((s32) temp_r3, (M2C_UNK)((void *)(M2C_UNK)((s32) var_r29)) , temp_r28, (s32) fn_8001F394);
        }
    }
    if ((u8) arg0 != 1) {
        if ((u32) lbl_80385CA4 != 0) {
            fn_80160030((s32) lbl_80385CA4);
            lbl_80385CA4 = 0;
        }
        /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_8015FFD4(0x1448);
        *((s32 *) &lbl_80385CA4) = temp_r3_2;
        *((s32 *) &lbl_80385CA4) = temp_r3_2;
        if (temp_r3_2 != 0) {
            if ((s8) lbl_80386148 != 0) {
                fn_800C53EC((s32) temp_r3_2, (s32) fn_8001F344);
            } else {
                fn_8001A884((s32) temp_r3_2, (M2C_UNK)((s32) ((u8 *)base + 0x3C)) , 0x1448, (s32) fn_8001F344);
            }
        }
    }
    return 0U;
}
