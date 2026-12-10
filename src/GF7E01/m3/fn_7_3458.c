#include "types.h"

typedef struct {
    f64 v[8];
} Blk64;

typedef struct {
    f32 v[3];
} Vec3;

extern s32 fn_8009F818(s32, s32);
extern void fn_800B0340(s32, s32, s32, s32);
extern void fn_7_82C4(u8 *, s32, s32);
extern void fn_7_8310(u8 *);
extern void fn_801775E4(void);
extern void fn_801800C4(void *, void *, void *);
extern void fn_80180218(s32, f32, f32, f32);
extern s32 fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_8015D8DC(s32, f32, f32, f32);
extern void fn_8015CD34(void);
extern s32 fn_8015D974(void *);
extern void fn_80162108(s32);
extern void fn_8015CD98(void);
extern void fn_8015D840(s32, f32, f32, f32);
extern void fn_8015D484(s32);
extern void fn_8015D25C(void *);
extern void fn_8018A7C0(s32, s32, s16, s32, u8 *, f32);
extern void fn_800AFD24(s32, s32, s32);
extern void fn_8017B510(s32, s32);
extern void fn_801621B0(s32, s32);
extern void fn_80166794(s32);
extern void fn_80162418(s32, s32, f32);
extern void fn_80177604(void);
extern void fn_8015D1C4(void);
extern void fn_8003CB48(s32, s32);
extern void fn_8003CA20(s32);

extern u8 lbl_7_data_0[];
extern f32 lbl_7_rodata_180;
extern f32 lbl_7_rodata_70[];
extern f32 lbl_7_rodata_7C;
extern f32 lbl_7_rodata_84;
extern f32 lbl_7_rodata_94;
extern f32 lbl_7_rodata_98;
extern u8 lbl_8022BE10[];
extern u8 lbl_8022BE28[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];

void fn_7_3458(u8 *self, s32 idx, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    s32 off;
    u8 *s1;
    u8 *s2;
    register u8 *db;
    s32 st;
    s32 t;
    s32 r;
    u8 *src;
    u8 *dst;
    f32 pos[3];

    off = idx * 0x3C;
    db = (u8 *)lbl_7_data_0;
    s1 = self + off + 0x110;
    s2 = (u8 *)((s8 *)self + off + 0x110);
    t = *(s8 *)(s1 + 0x11) * 5;
    st = *(volatile s8 *)(s2 + 0x11);

    r = fn_8009F818(*(s32 *)(self + 0x2FC), t);
    fn_800B0340(r, *(s32 *)(self + 0x208), *(s32 *)(self + 0x204),
                *(s32 *)(self + 0x200));
    r = fn_8009F818(*(s32 *)(self + 0x2FC), *(s8 *)(s2 + 0x12) + t);
    fn_7_82C4(self, r, *(s32 *)(s1 + 0x8));
    fn_7_8310(self);
    fn_801775E4();
    fn_801800C4(db + 0x40, db + 0x50, db + 0x60);
    fn_80180218(0x2000, f3 / f4, lbl_7_rodata_94, lbl_7_rodata_98);
    r = fn_8017703C(f1, f2, f3, f4, lbl_7_rodata_84, lbl_7_rodata_7C);
    fn_8015D8DC(r, f5, f5, f5);

    if ((st == 0 && *(u8 *)(lbl_802A2E54 + idx + 0x10) == 0) ||
        (st == 2 && *(u8 *)(lbl_802A2E54 + idx + 0x10) != 0) ||
        (st == 5 && *(u8 *)(lbl_802A2E54 + idx + 0x10) != 0)) {
        fn_8015CD34();
        switch (st) {
        case 2: {
            u8 *p = self + idx;

            if (*(s8 *)(p + 0x214) != 0) {
                fn_8015D974((u8 *)*(u32 *)(self + 0x204) + 0x600);
            } else {
                fn_8015D974((u8 *)*(u32 *)(self + 0x204) + 0x600);
                if (*(s32 *)(s1 + 0x8) >= 0x62) {
                    dst = (u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x40;
                    src = (u8 *)*(u32 *)(self + 0x204);
                    *(Blk64 *)dst = *(Blk64 *)(src + 0x600);
                    *(u8 *)(p + 0x214) = 1;
                }
            }
            break;
        }
        case 5: {
            u8 *p = self + idx;

            if (*(s8 *)(p + 0x214) != 0) {
                fn_8015D974((u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x140);
            } else {
                fn_8015D974((u8 *)*(u32 *)(self + 0x204) + 0x600);
                if (*(s32 *)(s1 + 0x8) >= 0x4F) {
                    dst = (u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x140;
                    src = (u8 *)*(u32 *)(self + 0x204);
                    *(Blk64 *)dst = *(Blk64 *)(src + 0x600);
                    *(u8 *)(p + 0x214) = 1;
                }
            }
            break;
        }
        default:
            fn_8015D974((u8 *)*(u32 *)(self + 0x204) + 0x600);
            break;
        }
        fn_80162108(0x1FA2);
        fn_8015CD98();
    } else if (st == 5 && *(u8 *)(lbl_802A2E54 + idx + 0x10) == 0) {
        s32 rr;

        *(Vec3 *)pos = *(Vec3 *)lbl_7_rodata_70;
        if (*(u32 *)(self + 0x318) == 0) {
            f32 *fp = (f32 *)(self + idx * 4);
            if (fp[0x21] == lbl_7_rodata_84) {
                s32 bc = *(s32 *)(self + 0xBC);

                switch (*(u8 *)(lbl_802A2B60 + 0x153)) {
                default:
                    rr = 0;
                    break;
                case 2:
                    rr = bc * 0x7E - 0x3F;
                    break;
                case 3:
                    rr = bc * 0x3F - 0x3F;
                    break;
                case 4:
                    rr = bc * 0x2A - 0x3F;
                    break;
                }
                fn_8018A7C0(0xD, 6, (s16)rr, 0, self + 0x324, lbl_7_rodata_7C);
            }
        }
        fn_8015CD34();
        dst = (u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x40;
        src = (u8 *)*(u32 *)(self + 0x204);
        *(Blk64 *)dst = *(Blk64 *)(src + 0x600);
        fn_8015D974((u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x40);
        fn_80162108(0x1FE2);
        fn_8015CD98();
        fn_8015CD34();
        r = fn_8015D974((u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x40);
        fn_8015D840(r, pos[0], pos[1], pos[2]);
        fn_8015D484(0x4000);
        fn_8015D25C((u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x40);
        fn_8015CD98();
        fn_8015CD34();
        dst = (u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x140;
        src = (u8 *)*(u32 *)(self + 0x204);
        *(Blk64 *)dst = *(Blk64 *)(src + 0x3C0);
        fn_8015D974((u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x140);
        fn_80162108(0x1FE2);
        fn_8015CD98();
        fn_8015CD34();
        r = fn_8015D974((u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x140);
        fn_8015D840(r, pos[0], pos[1], pos[2]);
        fn_8015D484(0x4000);
        fn_8015D25C((u8 *)*(u32 *)(self + 0x64) + (idx << 6) + 0x140);
        fn_8015CD98();
    }

    fn_800AFD24((s32)(*(u16 *)(*(u32 *)(self + 0x300) + 2) >> 1),
                *(s32 *)(self + 0x208), *(s32 *)(self + 0x204));
    {
        u8 *h = lbl_8022BE28 + 0x48 + st * 0x10;
        fn_8017B510(*(u16 *)h + 0x10000000,
                    *(u16 *)(h + idx * 2) + 0x10000000);
    }
    fn_8015CD34();
    fn_8015D974((u8 *)*(u32 *)(self + 0x204) + 0x1C0);
    {
        u8 *h18 = lbl_8022BE28 + 0x18;
        fn_801621B0(*(s16 *)(h18 + st * 4), (s32)h18);
    }
    fn_8015CD98();
    fn_80166794(*(s16 *)(lbl_8022BE10 + st * 4));
    fn_80162418(*(s16 *)(lbl_8022BE10 + st * 4), *(s32 *)(self + 0x204),
                lbl_7_rodata_180);
    fn_80177604();
    if (*(s8 *)(self + idx * 0x3C + 0x121) == 5 &&
        *(u8 *)(lbl_802A2E54 + idx + 0x10) == 0) {
        fn_801775E4();
        fn_8015D1C4();
        fn_8003CB48(*(u32 *)(self + 0x54), *(u16 *)(lbl_802A2B60 + 0x148) & 3);
        fn_8003CA20(*(u32 *)(self + 0x54));
        fn_80177604();
    }
}
