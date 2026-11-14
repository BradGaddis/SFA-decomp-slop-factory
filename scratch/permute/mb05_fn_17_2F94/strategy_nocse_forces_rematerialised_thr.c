#include "types.h"

__declspec(section ".data") extern f32 lbl_80385B08;
__declspec(section ".data") extern const f32 lbl_17_rodata_138;
__declspec(section ".data") extern const f32 lbl_17_rodata_13C;
__declspec(section ".data") extern const f32 lbl_17_rodata_C0;
__declspec(section ".data") extern const f32 lbl_17_rodata_CC;

typedef struct {
    s32 f0;
    f32 f4;
    s8 f8[8];
} JtEntry;

extern JtEntry *lbl_17_bss_264;

void fn_17_2F94(void *arg0) {
    u8 idx;
    u8 n;
    s32 c;

    switch (M2C_FIELD(arg0, u8 *, 0x20E)) {
    case 0:
        M2C_FIELD(arg0, s32 *, 0xC8) = 0;
        M2C_FIELD(arg0, f32 *, 0x210) = (f32) lbl_17_rodata_138;
        M2C_FIELD(arg0, u8 *, 0x20E) = 1;
        return;
    case 1:
        M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x210) <= lbl_17_rodata_13C) {
            M2C_FIELD(arg0, s8 *, 0x1FE) = 3;
            M2C_FIELD(arg0, u8 *, 0x20E) = 2;
        }
        return;
    case 2:
        M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x210) <= lbl_17_rodata_CC) {
            M2C_FIELD(arg0, s8 *, 0x1FF) = 1;
        }
        if (M2C_FIELD(arg0, f32 *, 0x210) <= lbl_17_rodata_C0) {
            M2C_FIELD(arg0, u8 *, 0x20E) = 3;
        }
        return;
    case 3:
        idx = M2C_FIELD(arg0, u8 *, 0x177);
        if (idx >= 6) {
            M2C_FIELD(arg0, s32 *, 0xC8) = 5;
            M2C_FIELD(arg0, u8 *, 0x20E) = 7;
            return;
        }
        if (M2C_FIELD(arg0, s32 *, 0x214) >= lbl_17_bss_264[idx].f0
                && lbl_17_bss_264[idx].f4 > lbl_17_rodata_C0) {
            M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) lbl_17_rodata_C0;
            M2C_FIELD(arg0, s32 *, 0xC8) = 1;
            M2C_FIELD(arg0, u8 *, 0x20E) = 4;
            return;
        }
        if (M2C_FIELD(arg0, u8 *, 0x20F) != 0) {
            return;
        }
        keep the source, add -opt nocse so 6 is reloaded per chain {
            return;
        }
    loop:
        do {
            n = (u8) (M2C_FIELD(arg0, u8 *, 0x20D) + 1);
                c = lbl_17_bss_264[M2C_FIELD(arg0, u8 *, 0x177)].f8[M2C_FIELD(arg0, u8 *, 0x20D)];
            M2C_FIELD(arg0, u8 *, 0x20D) = n;
            if (M2C_FIELD(arg0, u8 *, 0x20D) >= 8) {
                M2C_FIELD(arg0, u8 *, 0x20D) = 0;
            }
        } while (c == 0);

        switch (c) {
        case 1:
            M2C_FIELD(arg0, s32 *, 0xC8) = 2;
            M2C_FIELD(arg0, u8 *, 0x20F) = 1;
            return;
        case 2:
            if (M2C_FIELD(arg0, u8 *, 0x177) != 5) {
                M2C_FIELD(arg0, s32 *, 0xC8) = 3;
                M2C_FIELD(arg0, u8 *, 0x20F) = 1;
                M2C_FIELD(arg0, u8 *, 0x20E) = 5;
                return;
            }
            goto loop;
        case 3:
            M2C_FIELD(arg0, s32 *, 0xC8) = 4;
            M2C_FIELD(arg0, u8 *, 0x20F) = 1;
            M2C_FIELD(arg0, u8 *, 0x20E) = 6;
            break;
        }
        return;
    case 4:
        M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1EC) + lbl_80385B08);
        idx = M2C_FIELD(arg0, u8 *, 0x177);
        if (M2C_FIELD(arg0, f32 *, 0x1EC) > lbl_17_bss_264[idx].f4) {
            if (idx == 5) {
                M2C_FIELD(arg0, s32 *, 0xC8) = 3;
                M2C_FIELD(arg0, u8 *, 0x20F) = 1;
                M2C_FIELD(arg0, u8 *, 0x20E) = 5;
                return;
            }
            M2C_FIELD(arg0, u8 *, 0x20F) = 0;
            M2C_FIELD(arg0, u8 *, 0x20E) = 3;
        }
        return;
    case 5:
        if (M2C_FIELD(arg0, u8 *, 0x20F) == 0) {
            M2C_FIELD(arg0, s32 *, 0xC8) = 2;
            M2C_FIELD(arg0, u8 *, 0x20E) = 3;
        }
        return;
    case 6:
        if (M2C_FIELD(arg0, u8 *, 0x20F) == 0) {
            M2C_FIELD(arg0, s32 *, 0xC8) = 2;
            M2C_FIELD(arg0, u8 *, 0x20E) = 3;
        }
        return;
    case 7:
        if (M2C_FIELD(arg0, u8 *, 0x20C) == 0) {
            return;
        }
        M2C_FIELD(arg0, s32 *, 0xC8) = 6;
        M2C_FIELD(arg0, u8 *, 0x20E) = 8;
        break;
    case 8:
        break;
    }
}
