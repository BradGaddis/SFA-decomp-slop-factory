#include "types.h"

extern u8 lbl_802D1C40[];
extern u8 lbl_802D1CA0[];
__declspec(section ".sdata2") extern const f32 lbl_80388E6C;
__declspec(section ".sdata2") extern const f32 lbl_80388E70;
__declspec(section ".sdata2") extern const char lbl_80388E68[];

extern s32 fn_8017528C(void);
extern void fn_801818A4(void);
extern void fn_80176734(void *, s32, s32);
extern void fn_80176990(void *, s32, s32);
extern void fn_800A7708(s32, u8 *);
extern void fn_800A7478(s32, s32, s32, s32, s32, s32);
extern s32 fn_800A7084(s16 *);
extern void fn_800A719C(s32, s32);
extern void fn_800A70F4(f32, f32);
extern void fn_800A6738(const char *, ...);

typedef struct {
    s32 unk00;
    s32 unk04;
} DlStamp;

void fn_800A8774(s32 *arg0, s32 arg1) {
    DlStamp stamp;
    s16 half;
    s16 buf[2];
    s32 old8;
    s32 prev;
    s32 x;
    s32 y;
    s32 i;
    s32 n;
    s32 first;
    s32 started;
    u32 prevcls;
    s32 cmd;
    s32 cls;
    s32 n2;
    s32 t0;
    s32 dx;
    s32 dy;
    s32 *p;
    u8 *st;
    u8 *cfg;
    f32 unk1C;
    f32 unk18;

    st = lbl_802D1CA0;
    if (arg0 == NULL) {
        return;
    }
    cfg = lbl_802D1C40;
    unk18 = *(f32 *) (st + 0x18);
    unk1C = *(f32 *) (st + 0x1C);
    *(f32 *) (cfg + 0x20) = unk18;
    prev = *(s32 *) (st + 4);
    *(f32 *) (cfg + 0x24) = unk1C;
    old8 = *(s32 *) (st + 8);
    t0 = fn_8017528C();
    started = 0;
    for (i = 0; i < 5; i++) {
        if (i >= 4) {
            fn_801818A4();
            cmd = fn_8017528C();
            if (started) {
                stamp.unk00 = t0;
                stamp.unk04 = cmd - t0;
                if (*(u32 *) lbl_802D1CA0 != 0) {
                    fn_80176734(&stamp, 1, 1);
                } else {
                    fn_80176990(&stamp, 1, 1);
                }
            }
        }
        y = old8;
        x = prev;
        p = arg0;
        first = 1;
        prevcls = -1;
        n = 0;
        while ((cmd = *p) != 0U && n < arg1) {
            switch (cmd) {
            case -1:
                x = prev;
                n++;
                y += *(u8 *) (st + 0x24);
                break;
            default:
                half = (s16) cmd;
                cls = cmd & 0xE0000000;
                n2 = (*p >> 0x10) & 0x1FFF;
                switch (cls) {
                case 0:
                case 0x20000000:
                    if (i == 0) {
                        if (first) {
                            fn_800A7708(cls, st + 0x27);
                            first = 0;
                            started = 1;
                        }
                        fn_800A7478((s16) x, (s16) y,
                                    (s16) (((half - 1) % 42) * 0x18),
                                    (s16) (((half - 1) / 42) * 0x18),
                                    (s16) n2, 0x18);
                    }
                    x = (s32) ((f32) x + ((f32) n2 * *(f32 *) (cfg + 0x20) +
                                          (f32) * (s8 *) (st + 0x26)));
                    break;
                case 0xC0000000:
                    fn_800A70F4(*(f32 *) (cfg + 0x20), *(f32 *) (cfg + 0x24));
                    if (i == 4) {
                        buf[1] = 0;
                        buf[0] = half;
                        fn_800A719C(x, y);
                        fn_800A6738(lbl_80388E68, buf);
                    }
                    x = fn_800A7084(&half) + x + *(s8 *) (st + 0x26);
                    break;
                case 0x40000000:
                    if (i == 1) {
                        if (first) {
                            fn_800A7708(cls, st + 0x27);
                            first = 0;
                            started = 1;
                        }
                        if (cls != prevcls) {
                            dx = x;
                            dy = (s32) ((f32) y - lbl_80388E6C +
                                        (f32) * (u8 *) (st + 0x25));
                        }
                        *(f32 *) (cfg + 0x20) = unk18;
                        *(f32 *) (cfg + 0x24) = unk1C;
                        dx = (s32) ((f32) ((*(u32 *) p >> 0x18) & 0x1F) *
                                        *(f32 *) (cfg + 0x20) +
                                    (f32) dx);
                        fn_800A7478((s16) dx, (s16) dy,
                                    (s16) ((half % 15) * 0xC),
                                    (s16) ((half / 15) * 0xC), 0xC, 0xC);
                        dx = (s32) (lbl_80388E6C * *(volatile f32 *) (cfg + 0x20) +
                                    (f32) dx);
                        *(f32 *) (cfg + 0x20) = unk18;
                        *(f32 *) (cfg + 0x24) = unk1C;
                    }
                    break;
                case 0x60000000:
                    if (i == 2) {
                        *(f32 *) (cfg + 0x20) = lbl_80388E70;
                        *(f32 *) (cfg + 0x24) = lbl_80388E70;
                        if (first) {
                            fn_800A7708(cls, st + 0x27);
                            first = 0;
                            started = 1;
                        }
                        fn_800A7478((s16) x, (s16) y,
                                    (s16) ((half % 42) * 0x18),
                                    (s16) ((half / 42) * 0x18), (s16) n2,
                                    0x18);
                        *(f32 *) (cfg + 0x20) = unk18;
                        *(f32 *) (cfg + 0x24) = unk1C;
                    }
                    x = x + *(s8 *) (st + 0x26) + n2;
                    break;
                case 0x80000000:
                    if (i == 3) {
                        if (first) {
                            fn_800A7708(cls, st + 0x27);
                            first = 0;
                            started = 1;
                        }
                        fn_800A7478((s16) x, (s16) y,
                                    (s16) ((half % 13) * 0x10),
                                    (s16) ((half / 13) * 0x18), 0x10, 0x18);
                    }
                    x = (s32) ((f32) x + ((f32) n2 * *(f32 *) (cfg + 0x20) +
                                          (f32) * (s8 *) (st + 0x26)));
                    break;
                }
                prevcls = cls;
                break;
            }
            p++;
        }
    }
}
