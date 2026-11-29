#include "types.h"
#include "libc/stdarg.h"

 void fn_801F7400(void *, u32, va_list);
void fn_800A6738(const char *, ...);
void *memcpy(void *, const void *, u32);
extern char *fn_80132BA8(const char *, void **, s32 *, s32 *, s32 *);
extern u8 lbl_802D1660[608];
extern const char lbl_80388E38[];
extern const f64 lbl_80388E30;

void fn_800A6CF4(u32 arg0, u32 arg1, ...) {
    u8 *base;
    u8 *r29;
    u8 *r28;
    s32 var_r27;
    s8 *var_r3;
    s8 temp_r4;
    va_list ap;
    s8 sp84[0x400];
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;

    base = lbl_802D1660;
    va_start(ap, arg1);
    fn_801F7400(sp84, arg1, ap);
    r29 = base + 0x2C0;
    r28 = base + 0x260;
    var_r27 = 0;
    goto loop_7;
block_3:
    if (temp_r4 == 0xD) {
        goto loop_7;
    }
    if (temp_r4 >= 0xD) {
        goto block_6;
    }
    if (temp_r4 == 0xA) {
        goto block_8;
    }
block_6:
    *(f32 *)(r28 + 0x20) = *(f32 *)(r29 + 0x18);
    *(f32 *)(r28 + 0x24) = *(f32 *)(r29 + 0x1C);
    var_r3 = (s8 *) fn_80132BA8((const char *) var_r3, (void **) &sp74, &sp70, &sp6C, &sp68);
    var_r27 = (s32) ((f32) var_r27 + (((f32) sp68 * *(f32 *)(r28 + 0x20)) + (f32) (s8) *(u8 *)(r29 + 0x26)));
loop_7:
    temp_r4 = *var_r3;
    if (temp_r4) {
        goto block_3;
    }
block_8:
    if (var_r27 == 0) {
        goto block_14;
    }
    {
        s32 delta = arg0 - var_r27;
        s32 old4 = *(s32 *)(r29 + 4);
        s32 old8 = *(s32 *)(r29 + 8);
        s32 adjusted = old4 + (((s32)(((u32) delta >> 0x1F) + delta)) >> 1);
        if (adjusted >= 0) {
            *(s32 *)(r29 + 4) = adjusted;
        }
        if (old8 >= 0) {
            *(s32 *)(r29 + 8) = old8;
        }
        *(s32 *)(r29 + 0xC) = *(s32 *)(r29 + 4);
        memcpy(r29 + 0x2C, base + 0x340, 0x30);
        fn_800A6738(lbl_80388E38, sp84);
    }
block_14:
    ;
}
