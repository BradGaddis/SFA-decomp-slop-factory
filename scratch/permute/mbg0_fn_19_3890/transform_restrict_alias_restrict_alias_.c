#include <dolphin/gx.h>
#include <dolphin/os.h>

/* rodata this unit addresses by base + displacement */
extern f32 lbl_19_rodata_AC[];   /* .float 0, -480, 640, 2000 */
extern u32 lbl_19_rodata_BC[];   /* packed colours */
extern u8 lbl_19_data_B340[];

/* the model object (arg0) */
typedef struct {
    u8 pad0[0x8];
    u32 width;          /* 0x8 */
    u32 data;           /* 0xC */
    u8 pad10[0xAA9];
    u8 cell[0x1C80];    /* 0xAB9, 0xE4 rows of 0x20 */
    u8 pad2739[0xA67];
    u8 img1[0x2400];    /* 0x31A0 */
    u8 pad55A0[0x2400];
    u8 img0[0x2800];    /* 0x79A0 */
} Model;

/* the per-frame data (arg1) */
typedef struct {
    u8 pad0[0x134C];
    u8 row[8];          /* 0x134C */
    u8 head[8];         /* 0x1354 */
    u8 pad135C[8];
    u8 mode;            /* 0x1364 */
} Frame;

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
extern void fn_801583D8(u32, u32, u16);
extern void fn_8015983C(u32);
extern void fn_80157A30(u32);
extern void fn_8015ACEC(u32);
extern void fn_801571C0(void);
extern void fn_8015AD10(u32);
extern void fn_80159878(u32, u32, u32, u32, u32, u32, u32);
extern void fn_8015AE3C(u32, u32, u32, u32, u32);
extern void fn_8015AEC4(u32, u32, u32, u32, u32, u32);
extern void fn_8015AE80(u32, u32, u32, u32, u32);
extern void fn_8015AF2C(u32, u32, u32, u32, u32, u32);
extern void fn_8015AF94(u32, GXColor *);
extern void fn_8015B8F0(u32, u32, u32, u32);
extern void fn_80158530(u32, u32);

void fn_19_3890(Model * __restrict arg0, Frame * __restrict arg1) {
    Model *self = arg0;
    GXTexObj tex0;
    GXTexObj tex1;
    GXTexObj tex2;
    GXColor col;
    u8 *row;
    u32 i;
    u32 k;
    u32 n;
    u32 v;
    u32 x;
    u32 y;
    u32 cbits;
    u32 dv;

    fn_8015983C(1);
    fn_80157A30(2);
    GXSetNumTevStages(3);
    fn_8015ACEC(1);
    fn_8015B8F0(2, 4, 5, 3);
    fn_801571C0();
    fn_80156D74(9, 1);
    fn_80156D74(0xB, 1);
    fn_80156D74(0xD, 1);
    fn_801571F8(0, 9, 0, 3, 0);
    fn_801571F8(0, 0xB, 1, 5, 0);
    fn_801571F8(0, 0xD, 1, 2, 0xA);
    fn_80159B4C(&tex0, self->img0, 0x28, 0x100, 0, 0, 1, 0);
    fn_80159D98(&tex0, 0, 0, lbl_19_rodata_AC[0], lbl_19_rodata_AC[0],
                lbl_19_rodata_AC[0], 0, 0, 0);
    fn_8015A098(&tex0, 0);
    fn_801577B0(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8015A288(0, 1, 0x80, 0x401);
    fn_8015A304(0, 0, 0);
    fn_8015AD10(0);
    fn_8015B244(0, 0, 0, 0xFF);
    col = *(GXColor *)&lbl_19_rodata_BC[0];
    fn_8015AF94(1, &col);
    fn_8015AE3C(0, 8, 0xF, 2, 8);
    fn_8015AEC4(0, 1, 0, 0, 1, 0);
    fn_80159B4C(&tex1, self->img1, 0x24, 0x100, 3, 0, 0, 0);
    fn_80159D98(&tex1, 0, 0, lbl_19_rodata_AC[0], lbl_19_rodata_AC[0],
                lbl_19_rodata_AC[0], 0, 0, 0);
    fn_8015A098(&tex1, 1);
    fn_801577B0(1, 1, 4, 0x3C, 0, 0x7D);
    fn_8015A288(1, 1, 0x400, 0x401);
    fn_8015A304(1, 0, 0);
    fn_8015AC00(0, 1, 1);
    fn_8015AABC(0, 3, 0);
    fn_8015A944(1, lbl_19_data_B340, 0x24);
    fn_8015A8D8(1, 0, 0, 0, 1, 5, 6, 0, 0, 0);
    fn_8015B244(1, 1, 2, 0xFF);
    fn_8015AE3C(1, 8, 0xF, 0xF, 0);
    fn_8015AEC4(1, 0, 0, 0, 1, 0);
    fn_8015AE80(1, 7, 7, 7, 4);
    fn_8015AF2C(1, 0, 0, 0, 1, 0);
    fn_8015AD10(2);
    fn_8015B244(2, 0xFF, 0xFF, 4);
    fn_80159878(4, 0, 1, 1, 0, 0, 2);
    fn_8015AE3C(2, 0xA, 0xF, 0xF, 0);
    fn_8015AEC4(2, 0, 0, 0, 1, 0);
    fn_8015AE80(2, 7, 7, 7, 0);
    fn_8015AF2C(2, 0, 0, 0, 1, 0);
    fn_8015B174(4, 0, 0, 7, 0);
    fn_80158530(6, 0);

    for (i = 0; i < 8; i++) {
        row = (u8 *)arg1 + i;
        if (row[0x134C] == 0) {
            continue;
        }
        if (arg1->mode == 5) {
            fn_80159B4C(&tex2, (void *)(self->data + (self->width >> 3) * i),
                        0x400, (u16)(self->width >> 13), 1, 2, 0, 0);
            fn_80159D98(&tex2, 0, 0, lbl_19_rodata_AC[0], lbl_19_rodata_AC[0],
                        lbl_19_rodata_AC[0], 0, 0, 0);
            fn_8015A098(&tex2, 2);
        } else if ((i & 1) == 0) {
            if (self->width > 0x100000) {
                fn_80159B4C(&tex2,
                            (void *)(self->data + ((i << 17) & 0xC0000)),
                            0x400, 0x100, 1, 2, 0, 0);
            } else {
                fn_80159B4C(&tex2,
                            (void *)(self->data + (self->width >> 3) * (i & 6)),
                            0x400, (u16)(self->width >> 12), 1, 2, 0, 0);
            }
            fn_80159D98(&tex2, 0, 0, lbl_19_rodata_AC[0], lbl_19_rodata_AC[0],
                        lbl_19_rodata_AC[0], 0, 0, 0);
            fn_8015A098(&tex2, 2);
        }
        k = row[0x1354];
        n = 0;
        v = k;
        do {
            if ((((u8 *)self)[(v << 5) + 0xAB9] & 8) != 0 && v >= 8 && v < 0xEC) {
                n += 2;
            }
            v = ((u8 *)self)[(v << 5) + 0xABA];
        } while (v != 0);
        if (n == 0) {
            continue;
        }
        fn_801583D8(0xA8, 0, (u16)n);
        do {
            u8 *e = (u8 *)self + (k << 5);
            u32 a = e[0xAB9];

            if ((a & 8) != 0 && k >= 8 && k < 0xEC) {
                if ((a & 2) == 0) {
                    y = 0x88;
                    x = (e[0xABB] & 7) + 8;
                } else {
                    x = 0;
                    y = 0x80 - (e[0xABB] & 7);
                }
                cbits = (e[0xAB8] & 0xC0) << 24;
                GXPosition2u16(y, -0x81 - k);
                GXColor1u32(cbits);
                GXTexCoord2u16(x, k);
                GXPosition2u16(y + 0x108, -0x81 - k);
                GXColor1u32(cbits);
                GXTexCoord2u16(x + 0x108, k);
            }
            k = e[0xABA];
        } while (k != 0);
    }

    n = 0;
    {
        u8 *e = (u8 *)self + 0x100;
        for (i = 0; i < 0x26; i++) {
            for (k = 0; k < 6; k++) {
                if ((e[k * 0x20 + 0xAB9] & 8) == 0) n += 2;
            }
            e += 0xC0;
        }
    }
    if (n == 0) {
        return;
    }

    fn_80157A30(0);
    GXSetNumTevStages(1);
    fn_8015ACEC(0);
    fn_801571C0();
    fn_80156D74(9, 1);
    fn_80156D74(0xB, 1);
    fn_801571F8(0, 9, 0, 3, 0);
    fn_801571F8(0, 0xB, 1, 5, 0);
    fn_8015AD10(0);
    fn_8015B244(0, 0xFF, 0xFF, 4);
    fn_8015AE3C(0, 0xA, 0xF, 0xF, 0xF);
    fn_8015AEC4(0, 0, 0, 0, 1, 0);
    fn_8015AE80(0, 7, 7, 7, 7);
    fn_8015AF2C(0, 0, 0, 0, 1, 0);
    fn_8015B174(7, 0, 0, 7, 0);
    fn_801583D8(0xA8, 0, (u16)n);

    i = 8;
    {
        u8 *p = (u8 *)self + (i << 5);
        for (k = 0; k < 0x72; k++) {
            if ((p[0xAB9] & 8) == 0) {
                cbits = (p[0xAB8] & 0xC0) << 24;
                GXPosition2u16(0x80, -0x81 - i);
                GXColor1u32(cbits);
                GXPosition2u16(0x180, -0x81 - i);
                GXColor1u32(cbits);
            }
            i++;
            if ((p[0xAD9] & 8) == 0) {
                cbits = (p[0xAD8] & 0xC0) << 24;
                GXPosition2u16(0x80, -0x81 - i);
                GXColor1u32(cbits);
                GXPosition2u16(0x180, -0x81 - i);
                GXColor1u32(cbits);
            }
            i++;
            p += 0x40;
        }
    }
}
