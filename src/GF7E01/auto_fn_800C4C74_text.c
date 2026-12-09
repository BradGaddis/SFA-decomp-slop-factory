#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef void (*Blk_cb)(u32, void *);
typedef s32 (*Poll_cb)(u32, void *);

M2C_UNK OSEnableInterrupts();
M2C_UNK OSDisableInterrupts();
void fn_8012FE48(void *, u32, ...);
u32 fn_8015FFD4(M2C_UNK);
void fn_80160030(M2C_UNK);
M2C_UNK fn_801776B8();
void fn_80194930(M2C_UNK);
void fn_80194EF4(M2C_UNK, M2C_UNK, M2C_UNK, Blk_cb, void *);
void fn_80195170(M2C_UNK, M2C_UNK, M2C_UNK, Blk_cb, void *);

typedef struct {
    u8 pad_00[0x14];
    s32 f14;
    u8 pad_18[0x4];
    s32 f1c;
    u8 pad_20[0x4];
    s32 f24;
    u8 pad_28[0x10];
    s16 f38;
    u8 pad_3a[0x6];
    s32 f40;
} Chan;

__declspec(section ".data") extern M2C_UNK lbl_802119F8;
__declspec(section ".data") extern M2C_UNK lbl_80211A04;
__declspec(section ".data") extern Chan lbl_8029C640[];
__declspec(section ".data") extern u32 lbl_802D26E0;
extern f32 lbl_80385B00;
extern void *lbl_8038614C;
extern const f32 lbl_803891B4;

void fn_800C50DC(u32, void *);

void fn_800C4C74(u32 arg0) {
    f32 var_f1;
    s32 var_r5;
    u32 var_r3;
    u32 idx;
    u32 *cp;
    u8 *pc;

    fn_801776B8();
    switch (M2C_FIELD(arg0, s32 *, 0x34)) {
    case 0:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x40) != 0) {
            M2C_FIELD(lbl_8038614C, s32 *, 0x34) = 6;
        }
        return;
    case 1:
        var_f1 = M2C_FIELD(arg0, f32 *, 0x70) - lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x70) = var_f1;
        if (!(var_f1 <= lbl_803891B4)) {
            return;
        }
        M2C_FIELD(arg0, u32 *, 0x34) = 2U;
    case 2:
        M2C_FIELD(arg0, u8 *, 0x74) = 0U;
        M2C_FIELD(arg0, u32 *, 0x34) = 3U;
        fn_80194EF4(M2C_FIELD(arg0, u32 *, 0x38), (u32) &lbl_802D26E0, 0x20U, fn_800C50DC, (void *) arg0);
    case 3:
        if ((s8) M2C_FIELD(arg0, u8 *, 0x74) == 0) {
            return;
        }
        idx = lbl_802D26E0;
        M2C_FIELD(arg0, u32 *, 0x3C) = idx;
        if (idx != 0U) {
            M2C_FIELD(arg0, s32 *, 0x54) = (s32) ((((M2C_FIELD(arg0, u32 *, 0x3C) + 2) * 4) + 0x1F) & 0xFFFFFFE0);
            var_r3 = fn_8015FFD4(M2C_FIELD(arg0, u32 *, 0x54));
            M2C_FIELD(arg0, u32 *, 0x64) = var_r3;
            if (var_r3 == 0) {
                fn_8012FE48(&lbl_802119F8, 0xD7U, &lbl_80211A04);
                return;
            }
            M2C_FIELD(arg0, u8 *, 0x74) = 0U;
            M2C_FIELD(arg0, u32 *, 0x34) = 4U;
            fn_80195170(M2C_FIELD(arg0, u32 *, 0x38), 0U, 0U, fn_800C50DC, (void *) arg0);
        } else {
            fn_80194930(M2C_FIELD(arg0, u32 *, 0x38));
            M2C_FIELD(arg0, u32 *, 0x38) = -1U;
            fn_80160030(M2C_FIELD(arg0, s32 *, 0x78));
            M2C_FIELD(arg0, s32 *, 0x78) = 0;
            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
            return;
        }
    case 4:
        if ((s8) M2C_FIELD(arg0, u8 *, 0x74) == 0) {
            return;
        }
        M2C_FIELD(arg0, u8 *, 0x74) = 0U;
        M2C_FIELD(arg0, u32 *, 0x34) = 5U;
        fn_80194EF4(M2C_FIELD(arg0, u32 *, 0x38), M2C_FIELD(arg0, u32 *, 0x64), M2C_FIELD(arg0, u32 *, 0x54), fn_800C50DC, (void *) arg0);
    case 5:
        if ((s8) M2C_FIELD(arg0, u8 *, 0x74) == 0) {
            return;
        }
        M2C_FIELD(arg0, s8 *, 0x75) = 1;
        M2C_FIELD(arg0, u32 *, 0x34) = 0U;
        return;
    case 6:
        M2C_FIELD(arg0, s32 *, 0x60) = 0;
        M2C_FIELD(arg0, s32 *, 0x5C) = 0;
        M2C_FIELD(arg0, s32 *, 0x58) = 0;
        M2C_FIELD(arg0, u32 *, 0x34) = 7U;
        fn_80194EF4(M2C_FIELD(arg0, u32 *, 0x38), (u32) (arg0 + 0x2C0), 0x20U, fn_800C50DC, (void *) arg0);
        return;
    case 8:
        M2C_FIELD(arg0, u32 *, 0x34) = 9U;
        var_r5 = 0x19000;
        if ((s32) M2C_FIELD(arg0, s32 *, 0x50) <= var_r5) {
            var_r5 = M2C_FIELD(arg0, s32 *, 0x50);
        }
        fn_80194EF4(M2C_FIELD(arg0, u32 *, 0x38), M2C_FIELD(arg0, u32 *, 0x78), (u32) var_r5, fn_800C50DC, (void *) arg0);
    case 9:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x58) != 0) {
            idx = M2C_FIELD(arg0, u32 *, 0x44);
            cp = (u32 *) ((u8 *) arg0 + (idx << 2));
            if (cp[0xB8] != 0U) {
            OSDisableInterrupts();
            lbl_8029C640[M2C_FIELD(arg0, u32 *, 0x44)].f1c = M2C_FIELD(arg0, s32 *, 0x60) * 0x19000;
            M2C_FIELD(arg0, s32 *, 0x60) = M2C_FIELD(arg0, s32 *, 0x5C);
            lbl_8029C640[M2C_FIELD(arg0, u32 *, 0x44)].f24 = M2C_FIELD(arg0, s32 *, 0x58);
            M2C_FIELD(arg0, s32 *, 0x58) = 0;
            OSEnableInterrupts();
            idx = M2C_FIELD(arg0, u32 *, 0x44);
            cp = (u32 *) (arg0 + (idx * 4));
            M2C_FIELD(cp, Blk_cb *, 0x2E0)(idx, (void *) cp);
            }
        }
        return;
    case 10:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x58) != 0) {
            idx = M2C_FIELD(arg0, u32 *, 0x44);
            cp = (u32 *) ((u8 *) arg0 + (idx << 2));
            if (cp[0xB8] != 0U) {
            OSDisableInterrupts();
            lbl_8029C640[M2C_FIELD(arg0, u32 *, 0x44)].f1c = M2C_FIELD(arg0, s32 *, 0x60) * 0x19000;
            M2C_FIELD(arg0, s32 *, 0x60) = M2C_FIELD(arg0, s32 *, 0x5C);
            lbl_8029C640[M2C_FIELD(arg0, u32 *, 0x44)].f24 = M2C_FIELD(arg0, s32 *, 0x58);
            M2C_FIELD(arg0, s32 *, 0x58) = 0;
            OSEnableInterrupts();
            idx = M2C_FIELD(arg0, u32 *, 0x44);
            cp = (u32 *) (arg0 + (idx * 4));
            M2C_FIELD(cp, Blk_cb *, 0x2E0)(idx, (void *) cp);
            }
        }
        lbl_8029C640[M2C_FIELD(arg0, u32 *, 0x44)].f38 = 3;
        lbl_8029C640[M2C_FIELD(arg0, u32 *, 0x44)].f40 = 0;
        lbl_8029C640[M2C_FIELD(arg0, u32 *, 0x44)].f14 = (s32) M2C_FIELD(arg0, s32 *, 0x54);
        idx = M2C_FIELD(arg0, u32 *, 0x44);
        pc = (u8 *) (arg0 + idx);
        if ((s8) pc[0x80] == 0) {
            Poll_cb poll = M2C_FIELD((u32 *) (arg0 + (idx * 4)), Poll_cb *, 0x2E0);
            if (poll != NULL) {
                if (poll(idx, (void *) (arg0 + (idx * 4))) > 0) {
                    return;
                }
            }
        }
        M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) - 1);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x44) >= (u32) (M2C_FIELD(arg0, u32 *, 0x3C) - 1)) {
            fn_80194930(M2C_FIELD(arg0, u32 *, 0x38));
            M2C_FIELD(arg0, u32 *, 0x38) = -1U;
            fn_80160030(M2C_FIELD(arg0, u32 *, 0x64));
            fn_80160030(M2C_FIELD(arg0, s32 *, 0x78));
            M2C_FIELD(arg0, s8 *, 0x75) = 0;
            M2C_FIELD(arg0, u32 *, 0x64) = 0U;
            M2C_FIELD(arg0, s32 *, 0x78) = 0;
            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
            return;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x40) != 0) {
            M2C_FIELD(arg0, u32 *, 0x34) = 6U;
            return;
        }
        M2C_FIELD(arg0, u32 *, 0x34) = 0U;
        break;
    }
}
