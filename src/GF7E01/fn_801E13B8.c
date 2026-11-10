#include "types.h"

typedef struct {
    u8 pad[0x28];
    u32 f28;
    u32 f2C;
    u32 f30;
} Vtbl;

extern u8 lbl_8021B150[];

extern s32 fn_801E11B8(s32, s32);
extern void fn_801E0538(void *, ...);
extern Vtbl *fn_801E420C(void);
extern s32 fn_801E0DD0(void *);

s32 fn_801E13B8(u8 *arg0) {
    u8 *base = lbl_8021B150;
    u8 *sub = arg0 + 0xC;
    s32 n;
    u32 r;
    s32 i;
    s32 off;
    u32 item;
    Vtbl *o;

    n = fn_801E11B8(M2C_FIELD(arg0, s32 *, 0x14), M2C_FIELD(arg0, s32 *, 0x18));

    if (M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
        fn_801E0538(base + 0x6C);
        r = 0;
    } else if (n < 0) {
        r = 0;
    } else {
        if (M2C_FIELD(arg0, u32 *, 0x200) != 0) {
            if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + n) > M2C_FIELD(arg0, u32 *, 0x204)) {
                r = 0;
            } else {
                r = M2C_FIELD(arg0, u32 *, 0x208);
                M2C_FIELD(arg0, u32 *, 0x208) = r + n;
                M2C_FIELD(arg0, s32 *, 0x20C) = M2C_FIELD(arg0, s32 *, 0x20C) + n;
            }
        } else {
            o = fn_801E420C();
            r = ((u32 (*)(u32, s32)) o->f28)(o->f30, n);
        }
        if (r != 0) {
            M2C_FIELD(arg0, u32 *, 0x214 + M2C_FIELD(arg0, s32 *, 0x210) * 4) = r;
            M2C_FIELD(arg0, s32 *, 0x210) = M2C_FIELD(arg0, s32 *, 0x210) + 1;
        }
    }
    if (r == 0) {
        fn_801E0538(base + 0x11C);
        for (i = 0; i < 0x20; i++) {
            off = (0x1F - i) * 4 + 0x214;
            item = M2C_FIELD(arg0, u32 *, off);
            if (item != 0) {
                if (M2C_FIELD(arg0, u32 *, 0x200) == 0) {
                    o = fn_801E420C();
                    ((void (*)(u32, u32)) o->f2C)(o->f30, item);
                }
                M2C_FIELD(arg0, s32 *, 0x210) = M2C_FIELD(arg0, s32 *, 0x210) - 1;
                M2C_FIELD(arg0, u32 *, off) = 0;
            }
        }
        return -1;
    }
    M2C_FIELD(arg0, u32 *, 0xB0) = r;
    M2C_FIELD(arg0, s32 *, 0xB4) = n;
    if (fn_801E0DD0(sub) == 1) {
        if (M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
            fn_801E0538(base + 0x6C);
            r = 0;
        } else {
            if (M2C_FIELD(arg0, u32 *, 0x200) != 0) {
                if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x20000) > M2C_FIELD(arg0, u32 *, 0x204)) {
                    r = 0;
                } else {
                    r = M2C_FIELD(arg0, u32 *, 0x208);
                    M2C_FIELD(arg0, u32 *, 0x208) = r + 0x20000;
                    M2C_FIELD(arg0, s32 *, 0x20C) = M2C_FIELD(arg0, s32 *, 0x20C) + 0x20000;
                }
            } else {
                o = fn_801E420C();
                r = ((u32 (*)(u32, s32)) o->f28)(o->f30, 0x20000);
            }
            if (r != 0) {
                M2C_FIELD(arg0, u32 *, 0x214 + M2C_FIELD(arg0, s32 *, 0x210) * 4) = r;
                M2C_FIELD(arg0, s32 *, 0x210) = M2C_FIELD(arg0, s32 *, 0x210) + 1;
            }
        }
        if (r == 0) {
            fn_801E0538(base + 0x140);
            for (i = 0; i < 0x20; i++) {
                off = (0x1F - i) * 4 + 0x214;
                item = M2C_FIELD(arg0, u32 *, off);
                if (item != 0) {
                    if (M2C_FIELD(arg0, u32 *, 0x200) == 0) {
                        o = fn_801E420C();
                        ((void (*)(u32, u32)) o->f2C)(o->f30, item);
                    }
                    M2C_FIELD(arg0, s32 *, 0x210) = M2C_FIELD(arg0, s32 *, 0x210) - 1;
                    M2C_FIELD(arg0, u32 *, off) = 0;
                }
            }
            return -1;
        }
        M2C_FIELD(arg0, u32 *, 0x194) = r;
        M2C_FIELD(arg0, s32 *, 0x198) = 0x20000;
    } else {
        M2C_FIELD(arg0, u32 *, 0x194) = 0;
        M2C_FIELD(arg0, s32 *, 0x198) = 0;
    }
    return 0;
}
