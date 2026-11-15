#include "types.h"

extern u8 lbl_8022BB20[];
extern const f32 lbl_80388320;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802A2E54[];

extern void fn_80032348();
extern void fn_80032404();
extern void fn_8001E2E8(s32, s32);
extern void fn_801048C0(s32);
extern void fn_80091A44(s32, s32, f32, s32, f32, s32, s32);

#define CLAMP(off, toff)                                                      \
    {                                                                         \
        s32 a = M2C_FIELD(a1, s16 *, off);                                     \
        s32 b = M2C_FIELD(lbl_8022BB20, s16 *, toff);                          \
        if (a >= 0) {                                                          \
            s32 v = a + b;                                                     \
            if (v < 0) {                                                       \
                v = 0;                                                         \
            }                                                                  \
            if (v > M2C_FIELD(lbl_8022BB20, s16 *, (toff) + 4)) {              \
                v = M2C_FIELD(lbl_8022BB20, s16 *, (toff) + 4);                \
            }                                                                  \
            M2C_FIELD(a1, s16 *, off) = v;                                     \
        }                                                                      \
    }

#define FIND(k)                                                              \
    for (i = 0; i < 17; i++) {                                               \
        if (M2C_FIELD(a1 + i, s8 *, 0x202) == (k)) {                         \
            break;                                                           \
        }                                                                    \
    }

#define SND(id)                                                              \
    fn_80091A44((s8) M2C_FIELD(a1, u8 *, 0x1FA), (id), lbl_803882D0, 0,      \
                lbl_803882D4, 0, 0)

void fn_80084434(u8 *a1, s32 a2) {
    s32 last;
    s32 i;

    last = -1;
    if (a2 >= 0) {
        if (M2C_FIELD(a1, u8 **, 0x104) != NULL) {
            M2C_FIELD(M2C_FIELD(a1, u8 **, 0x104), u8 *, 0x233) = (u8) a2;
            if (M2C_FIELD(M2C_FIELD(a1, u8 **, 0x104), s16 *, 0x230) < 0x270F) {
                M2C_FIELD(M2C_FIELD(a1, u8 **, 0x104), s16 *, 0x230) =
                    M2C_FIELD(M2C_FIELD(a1, u8 **, 0x104), s16 *, 0x230) + 1;
            }
        }
        switch (a2) {
        case 14:
            fn_80032348(a1, a2);
            SND(0x98);
            break;
        case 15:
            fn_80032348(a1, a2);
            SND(0x93);
            last = a2;
            break;
        case 16:
            fn_80032348(a1, a2);
            SND(0x93);
            last = a2;
            break;
        case 0:
            CLAMP(0x21C, 0x28);
            FIND(1);
            SND(0x92);
            break;
        case 1:
            CLAMP(0x21E, 0x4C);
            FIND(2);
            SND(0x92);
            break;
        case 2:
            CLAMP(0x222, 0x94);
            FIND(4);
            SND(0x92);
            break;
        case 3:
            CLAMP(0x224, 0xB8);
            FIND(5);
            SND(0x92);
            break;
        case 8:
            CLAMP(0x234, 0x1D8);
            FIND(0xD);
            SND(0x92);
            break;
        case 4:
            CLAMP(0x226, 0xDC);
            FIND(6);
            SND(0x92);
            break;
        case 7:
            CLAMP(0x236, 0x1FC);
            FIND(0xE);
            SND(0x92);
            break;
        case 6:
            CLAMP(0x22C, 0x148);
            FIND(9);
            SND(0x92);
            break;
        case 5:
            CLAMP(0x22A, 0x124);
            FIND(8);
            SND(0x92);
            break;
        case 9:
            CLAMP(0x228, 0x100);
            FIND(7);
            SND(0x92);
            break;
        case 13:
            M2C_FIELD(a1, f32 *, 0x268) = lbl_80388320;
            last = a2;
            M2C_FIELD(lbl_802A2B60 + (s8) M2C_FIELD(a1, u8 *, 0x1FA) * 0x48, u8 *,
                      0x16) = 1;
            SND(0x99);
            break;
        case 12:
            M2C_FIELD(a1, u8 *, 0xE9) = M2C_FIELD(a1, u8 *, 0xE9) + 1;
            if (M2C_FIELD(a1, u8 *, 0xE9) > 3) {
                M2C_FIELD(a1, u8 *, 0xE9) = 3;
            }
            SND(0x99);
            break;
        case 18:
            M2C_FIELD(a1, u8 *, 0xE8) = 0;
            M2C_FIELD(a1, u8 *, 0xE7) = M2C_FIELD(a1, u8 *, 0xE7) + 1;
            if (M2C_FIELD(a1, u8 *, 0xE7) >= 9) {
                M2C_FIELD(a1, u8 *, 0xE7) = 9;
            }
            SND(0x91);
            break;
        case 19:
            M2C_FIELD(a1, u8 *, 0xE8) = 1;
            M2C_FIELD(a1, u8 *, 0xE7) = M2C_FIELD(a1, u8 *, 0xE7) + 1;
            if (M2C_FIELD(a1, u8 *, 0xE7) >= 9) {
                M2C_FIELD(a1, u8 *, 0xE7) = 9;
            }
            SND(0x91);
            break;
        case 11:
            M2C_FIELD(a1, u8 *, 0x217) = 1;
            SND(0x99);
            last = a2;
            break;
        case 25:
        case 26:
            fn_80032404(a1);
            SND(0x9A);
            break;
        case 23:
        case 24:
            M2C_FIELD(lbl_802A2D20, s16 *, 0x18) =
                M2C_FIELD(lbl_802A2D20, s16 *, 0x18) + 1;
            SND(0x9B);
            break;
        case 29:
            M2C_FIELD(lbl_802A2E54, u8 *, 8) = M2C_FIELD(a1, u8 *, 0x1FA);
            fn_801048C0((s8) M2C_FIELD(a1, u8 *, 0x1FA));
            SND(0x9C);
            break;
        default:

            SND(0x90);
            break;
        }
    }
    if (last >= 0) {
        fn_8001E2E8(last, (s8) M2C_FIELD(a1, u8 *, 0x1FA));
    }
}
