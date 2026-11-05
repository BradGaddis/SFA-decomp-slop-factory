#include <dolphin/gx.h>
#include <dolphin/os.h>

/* rodata blob this unit addresses through one base register (mbg0 .rodata 0x70) */
typedef struct {
    u8 pad00[0x3C];
    f32 lod;    /* 0x3C */
    u8 pad40[0x24];
    u32 fog;    /* 0x64 */
    GXColor c0; /* 0x68 */
    GXColor c1; /* 0x6C */
    GXColor c2; /* 0x70 */
} Robase;

extern Robase lbl_19_rodata_70;
extern u8 lbl_19_data_B370[];

/* the background object this unit draws */
typedef struct {
    u8 pad00[0x10];
    void *tex;          /* 0x10 */
    u8 pad14[0x4C];
    u8 strip[0x100];    /* 0x60 run list */
    u8 pad160[0x959];
    u8 cell[0x1C80];    /* 0xAB9, 0xE4 rows of 0x20 */
    u8 pad2739[0x267];
    u8 image[0xE400];   /* 0x29A0 */
} Bg;

/* GX entry points, under the names the retail object imports */
extern void fn_80159B4C(GXTexObj *obj, void *img, u16 w, u16 h, u32 fmt,
                        u32 wrapS, u32 wrapT, u8 mipmap);
extern void fn_80159D98(GXTexObj *obj, u32 minFilt, u32 magFilt, f32 minLod,
                        f32 maxLod, f32 lodBias, u32 biasClamp, u32 edgeLod,
                        u32 maxAniso);
extern void fn_8015A098(GXTexObj *obj, u32 id);
extern void fn_801577B0(u32, u32, u32, u32, u32, u32);
extern void fn_8015A288(u32, u32, u32, u32);
extern void fn_8015A304(u32, u32, u32);
extern void fn_8015AC00(u32, u32, u32);
extern void fn_8015AABC(u32, u32, u32);
extern void fn_8015A944(u32, u8 *, u32);
extern void fn_8015A8D8(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_8015B244(u32, u32, u32, u32);
extern void fn_8015B174(u32, u32, u32, u32, u32);
extern void fn_80156D74(u32, u32);
extern void fn_801571F8(u32, u32, u32, u32, u32);
extern void fn_8015ADB0(u32, u32);
extern void fn_801583D8(u32, u32, u16);
extern void fn_8015983C(u32);
extern void fn_80157A30(u32);
extern void fn_8015ACEC(u32);
extern void fn_801571C0(void);
extern void fn_8015AD10(u32);
extern void fn_80159878(u32, u32, u32, u32, u32, u32, u32);
extern void fn_8015B0F4(u32, u32, u32, u32, u32);
extern void fn_8015AE3C(u32, u32, u32, u32, u32);
extern void fn_8015AEC4(u32, u32, u32, u32, u32, u32);
extern void fn_8015AE80(u32, u32, u32, u32, u32);
extern void fn_8015AF2C(u32, u32, u32, u32, u32, u32);
extern void fn_8015AF94(u32, GXColor *);
extern void fn_80158838(u32, u32, u32, u32);
extern void fn_801588E8(u32, u32, u32, u32);
extern void fn_80158D98(GXColor *, u32);
extern void fn_80159194(void *, u32);
extern void fn_80157FC4(void);

void fn_19_51A4(Bg *arg0) {
    GXTexObj obj1;
    GXTexObj obj0;
    GXColor k0;
    GXColor k1;
    GXColor k2;
    GXColor col;
    u32 j;
    s32 k;
    u32 color;

    const Robase *rd = &lbl_19_rodata_70;
    u8 *p = (u8 *)arg0 + 0x100;
    u32 n = 0;
    s32 m = 8;
    s32 prev = 0xFF;
    u32 v;
    u32 t0;
    u32 t1;
    u32 t2;

    for (j = 0; j < 0x4C; j++) {
        t0 = p[0xAB9] & 0xE1;
        if (t0 != prev) {
            prev = t0;
            if (n & 1) {
                arg0->strip[n] = m - 8;
                n++;
            }
            arg0->strip[n] = m - 8;
            n++;
        }
        t1 = p[0xAD9] & 0xE1;
        if (t1 != prev) {
            prev = t1;
            if (n & 1) {
                arg0->strip[n] = m - 7;
                n++;
            }
            arg0->strip[n] = m - 7;
            n++;
        }
        t2 = p[0xAF9] & 0xE1;
        if (t2 != prev) {
            prev = t2;
            if (n & 1) {
                arg0->strip[n] = m - 6;
                n++;
            }
            arg0->strip[n] = m - 6;
            n++;
        }
        p += 0x60;
        m += 3;
    }
    if (n & 1) {
        arg0->strip[n] = m - 8;
        n++;
    }
    arg0->strip[n] = 0xFF;

    fn_80159B4C(&obj0, arg0->tex, 0x100, 0xE4, 1, 0, 0, 0);
    fn_80159D98(&obj0, 0, 0, rd->lod, rd->lod,
                rd->lod, 0, 0, 0);
    fn_8015A098(&obj0, 1);

    fn_80159B4C(&obj1, arg0->image, 0x100, 4, 5, 0, 0, 0);
    fn_80159D98(&obj1, 0, 0, rd->lod, rd->lod,
                rd->lod, 0, 0, 0);
    fn_8015A098(&obj1, 0);

    fn_801577B0(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8015A288(0, 1, 0x100, 0x100);
    fn_8015A304(0, 0, 0);
    fn_8015AC00(0, 0, 1);
    fn_8015AABC(0, 0, 0);
    fn_8015A944(1, lbl_19_data_B370, 1);
    fn_8015A8D8(0, 0, 0, 0, 1, 6, 6, 0, 0, 0);
    fn_8015B244(0, 0, 0, 0xFF);
    fn_8015B174(7, 0, 0, 7, 0);

    n = 0;
    j = n;
    for (; arg0->strip[j] != 0xFF; j += 2) {
        if ((arg0->cell[(arg0->strip[j] << 5)] & 0xE1) == 0) {
            n += 4;
        }
    }
    if (n != 0) {
        fn_8015983C(0);
        fn_80157A30(1);
        GXSetNumTevStages(1);
        fn_8015ACEC(1);
        fn_801571C0();
        fn_80156D74(9, 1);
        fn_80156D74(0xD, 1);
        fn_801571F8(0, 9, 0, 3, 0);
        fn_801571F8(0, 0xD, 1, 2, 8);
        fn_8015ADB0(0, 3);
        fn_801583D8(0x80, 0, n);
        do {
            j -= 2;
            if ((arg0->cell[(arg0->strip[j] & 0xFF) << 5] & 0xE1) == 0) {
                GXPosition2u16(0x180, -0x88 - arg0->strip[j]);
                GXTexCoord2u16(0x100, arg0->strip[j]);
                GXPosition2u16(0x180, -0x88 - arg0->strip[j + 1]);
                GXTexCoord2u16(0x100, arg0->strip[j + 1]);
                GXPosition2u16(0x80, -0x88 - arg0->strip[j + 1]);
                GXTexCoord2u16(0, arg0->strip[j + 1]);
                GXPosition2u16(0x80, -0x88 - arg0->strip[j]);
                GXTexCoord2u16(0, arg0->strip[j]);
            }
        } while (j != 0);
    }

    n = 0;
    j = n;
    for (; arg0->strip[j] != 0xFF; j += 2) {
        if ((arg0->cell[(arg0->strip[j] << 5)] & 0xE1) != 0) {
            n += 4;
        }
    }
    if (n != 0) {
        fn_8015983C(1);
        fn_80157A30(1);
        GXSetNumTevStages(4);
        fn_8015ACEC(1);
        fn_801571C0();
        fn_80156D74(9, 1);
        fn_80156D74(0xB, 1);
        fn_80156D74(0xD, 1);
        fn_801571F8(0, 9, 0, 3, 0);
        fn_801571F8(0, 0xB, 1, 5, 0);
        fn_801571F8(0, 0xD, 1, 2, 8);
        fn_8015A8D8(0, 0, 0, 0, 1, 6, 6, 0, 0, 0);
        fn_8015B244(0, 0, 0, 0xFF);
        fn_8015A8D8(1, 0, 0, 0, 1, 6, 6, 0, 0, 0);
        fn_8015B244(1, 0, 0, 0xFF);
        fn_8015A8D8(2, 0, 0, 0, 1, 6, 6, 0, 0, 0);
        fn_8015B244(2, 0, 0, 0xFF);
        fn_8015AD10(3);
        fn_8015B244(3, 0xFF, 0xFF, 4);
        fn_80159878(4, 0, 1, 1, 0, 0, 2);
        fn_8015B0F4(1, 0, 0, 0, 3);
        fn_8015B0F4(2, 1, 1, 1, 3);
        fn_8015B0F4(3, 2, 2, 2, 3);
        GXSetTevSwapMode(0, 0, 1);
        GXSetTevSwapMode(1, 0, 2);
        GXSetTevSwapMode(2, 0, 3);
        GXSetTevSwapMode(3, 0, 0);
        fn_8015AE3C(0, 0xF, 8, 2, 0xF);
        fn_8015AE3C(1, 0xF, 8, 4, 0);
        fn_8015AE3C(2, 0xF, 8, 6, 0);
        fn_8015AE3C(3, 0xA, 0xF, 0xF, 0);
        fn_8015AEC4(0, 0, 0, 0, 1, 0);
        fn_8015AEC4(1, 0, 0, 0, 1, 0);
        fn_8015AEC4(2, 0, 0, 0, 1, 0);
        fn_8015AEC4(3, 0, 0, 0, 1, 0);
        fn_8015AE80(0, 7, 7, 7, 7);
        fn_8015AE80(1, 7, 7, 7, 7);
        fn_8015AE80(2, 7, 7, 7, 7);
        fn_8015AE80(3, 7, 7, 7, 7);
        fn_8015AF2C(0, 0, 0, 0, 1, 0);
        fn_8015AF2C(1, 0, 0, 0, 1, 0);
        fn_8015AF2C(2, 0, 0, 0, 1, 0);
        fn_8015AF2C(3, 0, 0, 0, 1, 0);
        k0 = rd->c0;
        fn_8015AF94(1, &k0);
        k1 = rd->c1;
        fn_8015AF94(2, &k1);
        k2 = rd->c2;
        fn_8015AF94(3, &k2);
        fn_801583D8(0x80, 0, n);
        do {
            j -= 2;
            if ((arg0->cell[(arg0->strip[j] << 5)] & 0xE1) != 0) {
                color = 0x2F2F2F00;
                if ((arg0->cell[arg0->strip[j] << 5]) & 0x20) {
                    color += 0x10000000;
                }
                if ((arg0->cell[arg0->strip[j] << 5]) & 0x40) {
                    color += 0x00100000;
                }
                if ((arg0->cell[arg0->strip[j] << 5]) & 0x80) {
                    color += 0x00001000;
                }
                GXPosition2u16(0x180, -0x88 - (s32)arg0->strip[j]);
                GXColor1u32(color);
                GXTexCoord2u16(0x100, arg0->strip[j]);
                GXPosition2u16(0x180, -0x88 - arg0->strip[j + 1]);
                GXColor1u32(color);
                GXTexCoord2u16(0x100, arg0->strip[j + 1]);
                GXPosition2u16(0x80, -0x88 - arg0->strip[j + 1]);
                GXColor1u32(color);
                GXTexCoord2u16(0, arg0->strip[j + 1]);
                GXPosition2u16(0x80, -0x88 - arg0->strip[j]);
                GXColor1u32(color);
                GXTexCoord2u16(0, arg0->strip[j]);
            }
        } while (j != 0);
    }

    fn_80158838(0x80, 0x88, 0x100, 0xE4);
    fn_801588E8(0x100, 0xE4, 4, 0);
    col = *(GXColor *)&rd->fog;
    fn_80158D98(&col, 0xFFFFFF);
    fn_80159194(arg0->tex, 0);
    fn_80157FC4();
}
