/* mbg1:fn_20_6B00 */
/*
 * Split unit of an mbg translation unit.  The instructions address one
 * TU-wide .rodata block (`lbl_20_rodata_E8`) at fixed displacements, so the
 * candidate object has to own a byte-identical copy of the block head: this
 * file reproduces it with `seed` (32768.0f, 0.5f, 1000.875f and the int->float
 * bias at +0x10) plus a filler for the slots neighbouring units consume.
 * tools/pool_sym.py then points the pool at lbl_20_rodata_E8 and deletes it,
 * leaving retail's own data in the link.
 */
#include "types.h"

typedef struct {
    u8 unk00;
    u8 pad01[3];
    u32 unk04;
    u32 unk08;
    u16 unk0C;
    u16 pad0E;
    u32 unk10;
    u32 unk14;
    u32 pad18[2];
    u32 unk20;
    u32 unk24;
    u8 unk28;
    u8 pad29;
    u16 unk2A;
    u16 unk2C;
    u16 pad2E;
    u32 unk30;
    u32 unk34;
    u8 unk38;
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
    u8 unk3C;
    u8 pad3D;
    u16 unk3E;
    u16 unk40;
    u16 pad42;
    u8 unk44;
    u8 pad45[7];
} MbgSeq;

extern MbgSeq lbl_20_bss_3C;
extern u32 lbl_20_bss_37C;
extern const f32 lbl_20_data_B748[];

extern s32 fn_20_6060(u32 arg0, u16 arg1);
extern s32 fn_20_62E0(u16 arg);

__declspec(section ".data") static f32 seed(s32 n) {
    return 32768.0f * (0.5f / (f32) (n + 1) / 1000.875f);
}

/* +0x18 of the block: consumed by the neighbouring unit, never by this one. */
static const u32 tail[1] = { 0x3D800000 };

__declspec(section ".data") static f32 use_tail(u32 i) {
    return *(const f32 *) ((const u8 *) tail + i * 4) + 0.125f;
}

s16 fn_20_6B00(void) {
    u16 cur;
    u16 sh;
    u32 d;
    u16 e;
    s16 mode;
    u32 idx;
    f32 f;
    f32 t;
    f32 u;
    f32 v;
    f32 w;

    if (lbl_20_bss_3C.unk3A != 0) {
        if (lbl_20_bss_37C != 0) {
            if (++lbl_20_bss_3C.unk30 % lbl_20_bss_3C.unk34 == 0) {
                lbl_20_bss_3C.unk3B |= 1;
            }
        }
        if (lbl_20_bss_3C.unk3B == 3) {
            lbl_20_bss_3C.unk3B = 0;
            cur = lbl_20_bss_3C.unk0C;
            sh = lbl_20_bss_3C.unk38;
            d = (cur >> sh) & 0xFFFF;
            if (sh == 0) {
                d = 0;
            }
            switch (lbl_20_bss_3C.unk39) {
            case 0:
                lbl_20_bss_3C.unk0C = cur + d;
                break;
            case 1:
                if (lbl_20_bss_3C.unk38 == 0) {
                    d = 0;
                }
                lbl_20_bss_3C.unk0C = cur - d;
                if ((u16) (cur - d) == 0) {
                    break;
                }
                if (lbl_20_bss_3C.unk38 == 0) {
                    break;
                }
                lbl_20_bss_3C.unk0C = (u16) (cur - d) - 1;
                break;
            }
            if (lbl_20_bss_3C.unk0C >= 0x800) {
                lbl_20_bss_3C.unk0C = 0x800;
            } else {
                lbl_20_bss_3C.unk08 = fn_20_62E0(lbl_20_bss_3C.unk0C);
            }
        }
    }
    if (lbl_20_bss_3C.unk00 == 0 && lbl_20_bss_3C.unk3E == 0) {
        return 0;
    }
    if (lbl_20_bss_3C.unk28 != 0 && lbl_20_bss_37C != 0) {
        if (++lbl_20_bss_3C.unk20 % lbl_20_bss_3C.unk24 == 0) {
            switch (lbl_20_bss_3C.unk14) {
            case 0:
                if (lbl_20_bss_3C.unk2C != 0) {
                    lbl_20_bss_3C.unk2C -= 0x100;
                } else {
                    lbl_20_bss_3C.unk00 = 0;
                }
                break;
            case 1:
                if (lbl_20_bss_3C.unk2C != 0) {
                    lbl_20_bss_3C.unk2C -= 0x100;
                } else {
                    lbl_20_bss_3C.unk2C = 0xF00;
                }
                break;
            }
        }
    }
    if (lbl_20_bss_3C.unk14 == 0) {
        if (lbl_20_bss_37C != 0 && lbl_20_bss_3C.unk10 != 0) {
            lbl_20_bss_3C.unk10 -= 1;
        }
        if (lbl_20_bss_3C.unk10 == 0) {
            lbl_20_bss_3C.unk00 = 0;
        }
    }
    if (lbl_20_bss_3C.unk0C <= 7) {
        lbl_20_bss_3C.unk44 = 1;
    } else if (lbl_20_bss_3C.unk0C >= 0x800) {
        lbl_20_bss_3C.unk44 = 1;
    } else {
        lbl_20_bss_3C.unk44 = 0;
    }
    mode = (s8) fn_20_6060(lbl_20_bss_3C.unk3C, *(u16 *) &lbl_20_bss_3C.unk04);
    if (lbl_20_bss_3C.unk44 != 0) {
        lbl_20_bss_3C.unk04 += lbl_20_bss_3C.unk40;
    } else {
        lbl_20_bss_3C.unk04 += lbl_20_bss_3C.unk08;
        lbl_20_bss_3C.unk40 = lbl_20_bss_3C.unk08;
    }
    if (lbl_20_bss_3C.unk04 & 0xFFE00000) {
        lbl_20_bss_3C.unk3B |= 2;
    }
    lbl_20_bss_3C.unk04 = lbl_20_bss_3C.unk04 & 0x1FFFFF;
    if (lbl_20_bss_3C.unk44 == 1 || lbl_20_bss_3C.unk00 == 0) {
        if (lbl_20_bss_3C.unk3E != 0) {
            lbl_20_bss_3C.unk3E -= 1;
        }
    } else {
        if (lbl_20_bss_3C.unk3E < 0x20) {
            lbl_20_bss_3C.unk3E += 1;
        }
        if (lbl_20_bss_3C.unk3E < 0x20) {
            lbl_20_bss_3C.unk3E += 1;
        }
    }
    cur = lbl_20_bss_3C.unk2A;
    sh = lbl_20_bss_3C.unk2C;
    idx = cur >> 8;
    t = (f32) (cur & 0xFF);
    u = t / 256.0f;
    t = u;
    u = t;
    w = lbl_20_data_B748[idx + 1];
    v = lbl_20_data_B748[idx];
    f = v * (1.0f - u) + w * u;
    if (cur != sh) {
        if (cur > sh) {
            d = (u16) ((cur - sh) >> 4);
            if ((u16) d == 0) {
                lbl_20_bss_3C.unk2A = sh;
            } else {
                lbl_20_bss_3C.unk2A = cur - d;
            }
        } else if (cur < sh) {
            e = (sh - cur) >> 4;
            if (e == 0) {
                lbl_20_bss_3C.unk2A = sh;
            } else {
                lbl_20_bss_3C.unk2A = cur + e;
            }
        }
    }
    switch (mode) {
    case 0:
        f = -0.064103f;
        break;
    case 1:
        f = (f32) (f + -0.064103);
        break;
    }
    mode = (s16) (s32) (4096.0f * f);
    mode = (s16) (s32) (4096.0f * f);
    mode = (s16) (mode * lbl_20_bss_3C.unk3E >> 5);
    return mode;
}
