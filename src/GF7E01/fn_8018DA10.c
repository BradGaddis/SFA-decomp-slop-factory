#include "types.h"

s32 fn_80135E18(void *, M2C_UNK, void *, M2C_UNK, f32); /* extern */
extern void fn_8018FEC8();
__declspec(section ".data") extern M2C_UNK lbl_80328460;
__declspec(section ".data") extern M2C_UNK lbl_8032A640;
extern s32 lbl_80386B30;
extern const f32 lbl_8038B030;
extern const f32 lbl_8038B034;

u32 fn_8018DA10(u32 arg0, u32 arg1, u32 arg2) {
    u8 *base;
    u8 *q;
    s32 off;
    u8 *p;
    u32 __attribute__((aligned(16))) i;
    u8 *obj;
    u8 *r5;
    u8 *arr;
    u8 *arr7;
    u32 zero;

    base = (u8 *)&lbl_80328460;
    if (((s32)arg0 >= (s32)lbl_80386B30) || ((s32)arg0 < 0)) {
        return 0x8000000AU;
    }
    off = (s32)arg0 * 0x114;
    p = (u8 *)(base + 0) + off;
    if (*(u16 *)(p += 0x10) != 0) {
        fn_8018DB88(arg0);
        i = 0U;
        q = base + off;
        do {
            if (*(void **)(q + 0x4C) != NULL) {
                fn_80192BD4(*(void **)(q + 0x4C));
                fn_801461C4((s32)*(void **)(q + 0x4C));
                *(void **)(q + 0x4C) = NULL;
            }
            i += 1;
            q += 4;
        } while (i < 2U);
    }
    r5 = base + off;
    zero = 0U;
    *(s32 *)(r5 + 0xB8) = zero;
    obj = (base + 0x8A0) + (arg0 * 0x318);
    *(s32 *)(r5 + 0x20) = zero;
    *(s32 *)(r5 + 0xD8) = zero;
    *(f32 *)(r5 + 0xDC) = lbl_8038B030;
    *(s32 *)(r5 + 0x1C) = zero;
    *(s32 *)(r5 + 0x18) = zero;
    *(f32 *)(r5 + 0xD0) = lbl_8038B034;
    *(f32 *)(r5 + 0xD4) = lbl_8038B030;
    *(u16 *)p = 1U;
    *(s32 *)(r5 + 0xE8) = zero;
    if (fn_80135E18(obj, 1, r5, zero, lbl_8038B030) == 0) {
        return 0x80000000U;
    }
    arr = base + 0x2160 + (arg0 << 4);
    *(u32 *)arr = arg0;
    arr7 = base + 0x2160 + (arg0 << 4);
    *(u32 *)(arr7 + 4) = arg2;
    *(s32 *)(arr7 + 8) = 3;
    *(u32 *)(arr7 + 0xC) = arg1;
    fn_801363C4((u32)obj, (u32)&fn_8018FEC8, (u32)arr,
                (u32)((u8 *)&lbl_8032A640 + (arg0 << 0xC) + 0x1000),
                0x1000U, 0x1FU, 1U);
    fn_8013684C((u32)obj);
    return 0U;
}
