/* mbg0:fn_19_4148 */
#include "types.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

extern f32 lbl_19_data_B358[6];

__declspec(section ".data") static f32 poolfill(f32 n) {
    f32 v = n;
    v = v * 1.85114329734237e-40f;
    v = v * 1.000669068290613e-34f;
    v = v * 1.5518369315425492e-36f;
    v = v * 2.0f;
    v = v * 3.0f;
    v = v * 4.0f;
    v = v * 5.0f;
    v = v * 6.0f;
    v = v * 7.0f;
    v = v * 8.0f;
    v = v * 9.0f;
    v = v * 10.0f;
    v = v * 11.0f;
    v = v * 12.0f;
    v = v * 13.0f;
    if (v < 0.0f) {
        v = -v;
    }
    v = v * 14.0f;
    v = v * 15.0f;
    v = v * 16.0f;
    v = v * 17.0f;
    return v;
}


extern void memset(void *, int, u32);
extern void fn_8015983C(u32);
extern void fn_80157A30(u32);
extern void GXSetNumTevStages(u32);
extern void fn_8015ACEC(u32);
extern void fn_8015B8F0(u32, u32, u32, u32);
extern void fn_801571C0(void);
extern void fn_80156D74(u32, u32);
extern void fn_801571F8(u32, u32, u32, u32, u32);
extern void fn_80159B4C(void *, void *, u32, u32, u32, u32, u32, u32);
extern void fn_80159D98(void *, u32, u32, f32, f32, f32, u32, u32, u32);
extern void fn_8015A098(void *, u32);
extern void fn_801577B0(u32, u32, u32, u32, u32, u32);
extern void fn_8015A288(u32, u32, u32, u32);
extern void fn_8015A304(u32, u32, u32);
extern void fn_8015AC00(u32, u32, u32);
extern void fn_8015AABC(u32, u32, u32);
extern void fn_8015A8D8(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_8015A944(u32, f32 *, s32);
extern void fn_8015B244(u32, u32, u32, u32);
extern void fn_8015AE3C(u32, u32, u32, u32, u32);
extern void fn_8015AEC4(u32, u32, u32, u32, u32, u32);
extern void fn_8015AE80(u32, u32, u32, u32, u32);
extern void fn_8015AF2C(u32, u32, u32, u32, u32, u32);
extern void fn_8015AD10(u32);
extern void fn_8015AF94(u32, void *);
extern void fn_80159878(u32, u32, u32, u32, u32, u32, u32);
extern void fn_8015ADB0(u32, u32);
extern void fn_8015B174(u32, u32, u32, u32, u32);
extern void fn_801583D8(u32, u32, u16);

void fn_19_4148(u8 *arg0, u8 *arg1, u32 mode) {
    u32 tex0[8];
    u32 tex1[8];
    u32 tex2[8];
    u32 size;
    u32 total;
    u32 off;
    u32 j;
    u32 i;
    u32 m;
    u32 q;
    u32 cur;
    u32 n;
    u32 k;
    u32 io;
    u32 vo;
    u32 idx;
    s32 t;
    s32 v1;
    s32 v2;
    u8 *p;
    u8 *pl;
    u8 *lst;
    u8 *rec;
    u8 *e;
    u32 v;
    u8 b0;
    u8 b1;
    u8 *buf;
    u32 cnt;
    s32 acc;
    s32 step;
    u32 w0;
    u32 w1;
    u32 wm;
    u32 r23;
    u32 r24;
    u32 r25;
    u32 r26;
    u32 r27;
    u32 r31;
    u8 *fp;

    size = *(u32 *) (arg0 + 8);
    size = (size <= 0x100000) ? size : 0x100000;
    if (mode == 0) {
        n = 0;
        for (j = 0; j < 0x88; j++) {
            rec = arg0 + j * 0x40;
            for (k = 0; k < 2; k++) {
                if (n < 0xF0) {
                    v = 8;
                    if (*(u32 *) (arg1 + 0x13F8) & 0x2000) {
                        v = 0xFF;
                    }
                } else {
                    v = 0;
                }
                arg0[0x60 + n] = v;
                if (!(rec[0xAB9 + k * 0x20] & 0x10)) {
                    arg0[0x60 + n] = 0;
                }
                n += 1;
            }
        }
        memset(arg0 + 0x2A0, 0, 0x800);
        n = 0;
        buf = arg0 + 0x2A0;
        for (off = 0; off < 0x100; off += 4) {
            u32 nn = 8;

            rec = arg0 + off;
            if (arg0[0xAB8 + rec[0x28A0] * 0x20] & 0x20) {
                nn = 0x10;
            }
            cnt = 0;
            if (rec[0x28A2] & 0x80) {
                acc = nn * 4;
                step = -4;
            } else {
                acc = 0;
                step = 4;
            }
            for (i = 0; i < nn; i++) {
                u32 p2 = rec[0x28A0] + i;

                v = arg0[0x60 + p2];
                if (v != 0) {
                    arg0[0x60 + p2] = v - 1;
                    if (!(cnt & 2)) {
                        buf[cnt] = rec[0x28A0] + i;
                        buf[cnt + 1] = acc;
                        cnt += 2;
                    }
                } else if (cnt & 2) {
                    buf[cnt] = p2;
                    buf[cnt + 1] = acc;
                    cnt += 2;
                }
                acc += step;
            }
            if (cnt & 2) {
                buf[cnt] = rec[0x28A0] + i;
                buf[cnt + 1] = acc;
                cnt += 2;
            }
            arg0[0x260 + n] = cnt;
            buf += 0x20;
            n += 1;
        }
    }
    fn_8015983C(1);
    fn_80157A30(2);
    GXSetNumTevStages(3);
    fn_8015ACEC(2);
    fn_8015B8F0(2, 4, 5, 3);
    fn_801571C0();
    fn_80156D74(9, 1);
    fn_80156D74(0xB, 1);
    fn_80156D74(0xD, 1);
    fn_80156D74(0xE, 1);
    fn_801571F8(0, 9, 0, 3, 0);
    fn_801571F8(0, 0xB, 1, 5, 0);
    fn_801571F8(0, 0xD, 1, 2, 0xA);
    fn_801571F8(0, 0xE, 1, 2, 0xA);
    fn_80159B4C(tex0, *(void **) (arg0 + 0xC), 0x400, (u16) (size >> 10), 1, 2, 0, 0);
    fn_80159D98(tex0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_8015A098(tex0, 0);
    fn_80159B4C(tex1, arg0 + 0x8E20, 8, 4, 3, 0, 0, 0);
    fn_80159D98(tex1, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_8015A098(tex1, 1);
    fn_801577B0(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8015A288(0, 1, 0x100, 0x101);
    fn_8015A304(0, 0, 0);
    fn_8015AC00(0, 0, 1);
    fn_8015AABC(0, 3, 0);
    fn_8015A8D8(0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    fn_8015B244(0, 0, 0x100, 4);
    fn_80159878(4, 0, 1, 1, 0, 0, 2);
    fn_8015AE3C(0, 0xA, 0xF, 0xF, 0xF);
    fn_8015AEC4(0, 0, 0, 0, 1, 3);
    fn_80159B4C(tex2, arg0 + 0x8DA0, 4, 0x10, 3, 0, 0, 0);
    fn_80159D98(tex2, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_8015A098(tex2, 2);
    fn_801577B0(1, 1, 5, 0x3C, 0, 0x7D);
    fn_8015A288(1, 1, 0x100, 0x101);
    fn_8015A304(1, 0, 0);
    fn_8015AC00(1, 1, 2);
    fn_8015AABC(1, 3, 0);
    for (j = 0; size > (0x8000u << j); j++) {
    }
    v1 = (j >= 4) ? (1 << (j - 3)) : 1;
    lbl_19_data_B358[0] = 0.5f / (f32) v1;
    v2 = (j > 2) ? 1 : (1 << (3 - j));
    lbl_19_data_B358[4] = 0.5f / (f32) v2;
    t = (j > 4) ? 0 : (s32) (j - 3);
    fn_8015A944(1, lbl_19_data_B358, (s8) (t + 0x24));
    fn_8015A8D8(1, 1, 0, 0, 1, 0, 6, 1, 0, 0);
    fn_8015B244(1, 1, 0, 0xFF);
    fn_8015AE3C(1, 6, 0xF, 0xF, 8);
    fn_8015AEC4(1, 0, 0, 0, 1, 0);
    fn_8015AE80(1, 7, 7, 7, 4);
    fn_8015AF2C(1, 0, 0, 0, 1, 0);
    fn_8015AD10(2);
    fn_8015B244(2, 0xFF, 0xFF, 0xFF);
    {
        GXColor col = {0xFF, 1, 0, 0};
        fn_8015AF94(1, &col);
    }
    fn_8015AE3C(2, 2, 6, 0, 0xF);
    fn_8015AEC4(2, 0xA, 0, 0, 1, 0);
    fn_8015AE80(2, 0, 7, 7, 7);
    fn_8015AF2C(2, 0, 0, 0, 1, 0);
    fn_8015B174(4, 0, 0, 7, 0);
    total = io = vo = 0;
    for (i = 0; i < 0x10; i++) {
        if ((mode == 0) || (arg0[io + 0x28A2] & 0x20)) {
            total += arg0[vo + 0x260];
        }
        if ((mode == 0) || (arg0[io + 0x28A6] & 0x20)) {
            total += arg0[vo + 0x261];
        }
        if ((mode == 0) || (arg0[io + 0x28AA] & 0x20)) {
            total += arg0[vo + 0x262];
        }
        if ((mode == 0) || (arg0[io + 0x28AE] & 0x20)) {
            total += arg0[vo + 0x263];
        }
        io += 0x10;
        vo += 4;
    }
    fn_801583D8(0x80, 0, (u16) total);
    q = 0x3F;
    off = 0xFC;
    pl = arg0 + 0x7E0;
    for (;;) {
        p = arg0 + off;
        lst = pl + 0x2A0;
        w0 = arg0[0xAB8 + p[0x28A0] * 0x20];
        w1 = p[0x28A1];
        if (w0 & 0x20) {
            u32 ix = (w1 >> 6) | ((w1 & 1) << 2);
            u32 o;
            o = p[0x28A0] * 0x20;
            o = o + ix;
            o = o + 0xAA8;
            q = arg0[o];
            wm = w1 & 0xFE;
        } else {
            u32 ix = (w1 >> 6) | ((arg0[0xAB8 + p[0x28A0] * 0x20] >> 1) & 4);
            u32 o;
            o = p[0x28A0] * 0x20 + ix;
            o += 0xAA8;
            q = arg0[o];
        }
        b0 = p[0x28A2];
        b1 = p[0x28A3];
        r26 = b1 + 0x80;
        r25 = b1 + 0x88;
        r27 = (((b0 & 3) << 4) + 4) << 24;
        if (mode != 0) {
            if (!(b0 & 0x20)) {
                goto next;
            }
        } else if (b0 & 0x20) {
            r27 |= 0xFF010000;
        }
        w0 = ((wm & 0x3F) << 5) | ((q & 1) << 11);
        r31 = (q * 2) & 0x1FC;
        if (b0 & 0x40) {
            r23 = w0;
            r24 = w0 + 0x20;
        } else {
            r24 = w0;
            r23 = w0 + 0x20;
        }
        i = 0;
        for (; i < arg0[0x260 + off / 4]; i += 4) {
            u8 v0 = lst[0];
            u8 v1b = lst[1];
            u8 v2b = lst[2];
            u8 v3b = lst[3];

            lst += 4;
            *(volatile s16 *) 0xCC008000 = r26;
            *(volatile s16 *) 0xCC008000 = -0x81 - v0;
            *(volatile u32 *) 0xCC008000 = r27;
            *(volatile s16 *) 0xCC008000 = 0;
            *(volatile s16 *) 0xCC008000 = r31;
            *(volatile s16 *) 0xCC008000 = r24;
            *(volatile s16 *) 0xCC008000 = v1b;
            *(volatile s16 *) 0xCC008000 = r25;
            *(volatile s16 *) 0xCC008000 = -0x81 - v0;
            *(volatile u32 *) 0xCC008000 = r27;
            *(volatile s16 *) 0xCC008000 = 0;
            *(volatile s16 *) 0xCC008000 = r31;
            *(volatile s16 *) 0xCC008000 = r23;
            *(volatile s16 *) 0xCC008000 = v1b;
            *(volatile s16 *) 0xCC008000 = r25;
            *(volatile s16 *) 0xCC008000 = -0x81 - v2b;
            *(volatile u32 *) 0xCC008000 = r27;
            *(volatile s16 *) 0xCC008000 = 0;
            *(volatile s16 *) 0xCC008000 = r31;
            *(volatile s16 *) 0xCC008000 = r23;
            *(volatile s16 *) 0xCC008000 = v3b;
            *(volatile s16 *) 0xCC008000 = r26;
            *(volatile s16 *) 0xCC008000 = -0x81 - v2b;
            *(volatile u32 *) 0xCC008000 = r27;
            *(volatile s16 *) 0xCC008000 = 0;
            *(volatile s16 *) 0xCC008000 = r31;
            *(volatile s16 *) 0xCC008000 = r24;
            *(volatile s16 *) 0xCC008000 = v3b;
        }
    next:
        if (off == 0) {
            break;
        }
        pl -= 0x20;
        q -= 1;
        off -= 4;
    }
    if (mode != 0) {
        n = 0;
        cur = 0x14;
        idx = 8;
        p = arg0 + 0x100;
        for (m = 0; m < 0x74; m++) {
            s32 x;

            x = p[0xAB9] & 0x14;
            if ((x != cur) && !((x == 0) && (cur == 4)) && !((x == 4) && (cur == 0))) {
                if (n & 1) {
                    e = arg0 + n++;
                    e[0x60] = idx - e[0x5F];
                }
                if ((cur == 0x14) || !(p[0xAB9] & 0x10)) {
                    arg0[0x60 + n] = idx;
                    n += 1;
                }
                cur = p[0xAB9] & 0x14;
            }
            x = p[0xAD9] & 0x14;
            idx += 1;
            if ((x != cur) && !((x == 0) && (cur == 4)) && !((x == 4) && (cur == 0))) {
                if (n & 1) {
                    e = arg0 + n++;
                    e[0x60] = idx - e[0x5F];
                }
                if ((cur == 0x14) || !(p[0xAD9] & 0x10)) {
                    arg0[0x60 + n] = idx;
                    n += 1;
                }
                cur = p[0xAD9] & 0x14;
            }
            p += 0x40;
            idx += 1;
        }
        if (n & 1) {
            e = arg0 + n++;
            e[0x60] = idx - e[0x5F];
        }
        if (n != 0) {
            fn_8015983C(1);
            fn_80157A30(0);
            GXSetNumTevStages(1);
            fn_8015ACEC(0);
            fn_8015B8F0(2, 4, 5, 3);
            fn_801571C0();
            fn_80156D74(9, 1);
            fn_80156D74(0xB, 1);
            fn_801571F8(0, 9, 0, 3, 0);
            fn_801571F8(0, 0xB, 1, 5, 0);
            fn_8015AD10(0);
            fn_8015B244(0, 0xFF, 0xFF, 4);
            fn_80159878(4, 0, 1, 1, 0, 0, 2);
            fn_8015ADB0(0, 4);
            fn_8015B174(7, 0, 0, 7, 0);
            fn_801583D8(0x80, 0, (u16) (n << 1));
            i = 0;
            for (m = 0; m < ((n + 1) >> 1); m++) {
                fp = arg0 + i;
                r31 = 0x180;
                w0 = fp[0x60];
                if ((arg0[0xAB9 + ((w0 & 0xFF) << 5)] & 0x14) == 0x10) {
                    r31 = 0x88;
                }
                *(volatile s16 *) 0xCC008000 = 0x80;
                *(volatile s16 *) 0xCC008000 = -0x80 - w0;
                *(volatile u32 *) 0xCC008000 = 0;
                *(volatile s16 *) 0xCC008000 = r31;
                *(volatile s16 *) 0xCC008000 = -0x80 - fp[0x60];
                *(volatile u32 *) 0xCC008000 = 0;
                *(volatile s16 *) 0xCC008000 = r31;
                *(volatile s16 *) 0xCC008000 = -0x80 - fp[0x60] - fp[0x61];
                *(volatile u32 *) 0xCC008000 = 0;
                *(volatile s16 *) 0xCC008000 = 0x80;
                *(volatile s16 *) 0xCC008000 = -0x80 - fp[0x60] - fp[0x61];
                *(volatile u32 *) 0xCC008000 = 0;
                i += 2;
            }
        }
    }
}
