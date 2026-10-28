#include "types.h"
extern u32 fn_8017C0E0();
extern u32 fn_8017C24C();
extern void fn_8017EFF0();
extern void fn_8017F030();
extern u32 fn_8017ED44();
extern u32 fn_8017EA98();
extern u32 fn_8017C8C4();
extern u32 fn_801777F8();
extern u32 fn_801EF408();
extern void fn_801EF160();
extern void fn_8017F164();
extern void fn_8017F078();
extern void fn_8017C3F0();
extern void fn_8017C2FC();

u32 fn_8017D574(u32 arg0, u32 arg1, u32 arg2) {
    u8 *p;
    u8 *q;
    u32 r;

    p = M2C_FIELD(arg0, u8 **, 8);
    if (fn_8017ED44(p + 0x90, arg2) == 0U) {
        r = 0U;
    } else {
        if (arg2 != 0U) {
            M2C_FIELD(p, u32 *, 0) = fn_801EF408(fn_801777F8((arg2 << 6) + 0x10), (u32) &fn_8017F030, (u32) fn_8017C24C, 0x40U, arg2);
        }
        M2C_FIELD(p, u32 *, 0x84) = arg2;
        fn_8017F164((u32) p);
        r = 1U;
    }
    if (r == 0U) {
        return 0U;
    }
    p = M2C_FIELD(arg0, u8 **, 0xC);
    if (fn_8017EA98(p + 0x70, arg2) == 0U) {
        r = 0U;
    } else {
        if (arg2 != 0U) {
            M2C_FIELD(p, u32 *, 0) = fn_801EF408(fn_801777F8((arg2 * 0x30) + 0x10), (u32) &fn_8017EFF0, (u32) fn_8017C0E0, 0x30U, arg2);
        }
        M2C_FIELD(p, u32 *, 0x64) = arg2;
        fn_8017F078((u32) p);
        r = 1U;
    }
    if (r == 0U) {
        p = M2C_FIELD(arg0, u8 **, 8);
        fn_8017C3F0(p + 0x90);
        if (M2C_FIELD(p, u32 *, 0) != 0U) {
            fn_801EF160(M2C_FIELD(p, u32 *, 0), fn_8017C24C);
        }
        M2C_FIELD(p, u32 *, 0) = 0U;
        M2C_FIELD(p, u32 *, 0x84) = 0U;
        return 0U;
    }
    if (fn_8017C8C4(M2C_FIELD(arg0, u32 *, 4), arg1) == 0U) {
        p = M2C_FIELD(arg0, u8 **, 8);
        fn_8017C3F0(p + 0x90);
        if (M2C_FIELD(p, u32 *, 0) != 0U) {
            fn_801EF160(M2C_FIELD(p, u32 *, 0), fn_8017C24C);
        }
        M2C_FIELD(p, u32 *, 0) = 0U;
        M2C_FIELD(p, u32 *, 0x84) = 0U;
        q = M2C_FIELD(arg0, u8 **, 0xC);
        fn_8017C2FC((s32) (q + 0x70));
        if (M2C_FIELD(q, u32 *, 0) != 0U) {
            fn_801EF160(M2C_FIELD(q, u32 *, 0), fn_8017C0E0);
        }
        M2C_FIELD(q, u32 *, 0) = 0U;
        M2C_FIELD(q, u32 *, 0x64) = 0U;
        return 0U;
    }
    return 1U;
}
