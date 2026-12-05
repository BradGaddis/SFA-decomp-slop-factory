typedef unsigned int u32;
typedef unsigned char u8;
typedef signed int s32;
typedef signed short s16;
typedef signed char s8;
typedef float f32;

typedef struct { f32 x, y, z; } Vec3;

extern void fn_80089FA4(void *arg);
extern void fn_80089D18(Vec3 *out, Vec3 *in);
extern f32 fn_8015F068(s16 arg);
extern f32 lbl_80385B00;
extern const f32 lbl_80388408;
extern const f32 lbl_80388414;
extern const f32 lbl_80388430;
extern u8 lbl_8022C7B0[];
extern u8 lbl_8029B2F0[];

void fn_80089388(u8 *arg0) {
    Vec3 sp20;
    Vec3 sp14;
    Vec3 sp8;
    u8 *p;
    u8 *tbl;
    f32 *g;
    f32 f31, f30, f29, f1, f2, f3, f4;
    s32 i;
    s32 t;

    f30 = lbl_80385B00 * lbl_80385B00;
    p = arg0 + 0x3C;
    tbl = lbl_8022C7B0 + *(s16 *)(arg0 + 0x38) * 0x50;
    fn_80089FA4(&sp14);
    f31 = lbl_80388430;
    f29 = lbl_80388408;
    g = (f32 *)lbl_8029B2F0;
    i = 0;
    while (i < *(s16 *)(tbl + 0x2C)) {
        sp8.x = *(f32 *)(p + 0x00) + g[0];
        sp8.y = *(f32 *)(p + 0x04) + g[1];
        sp8.z = *(f32 *)(p + 0x08) + g[2];
        fn_80089D18(&sp20, &sp8);
        *(f32 *)(p + 0x10) = f31 * *(f32 *)(tbl + 0x10) * f30 + *(f32 *)(p + 0x10);
        *(f32 *)(p + 0x0C) = f30 * (sp20.x * *(f32 *)(tbl + 0x14)) + *(f32 *)(p + 0x0C);
        *(f32 *)(p + 0x10) = f30 * (sp20.y * *(f32 *)(tbl + 0x14)) + *(f32 *)(p + 0x10);
        *(f32 *)(p + 0x14) = f30 * (sp20.z * *(f32 *)(tbl + 0x14)) + *(f32 *)(p + 0x14);
        f1 = *(f32 *)(p + 0x0C);
        *(f32 *)(p + 0x0C) = f1 - f30 * (f1 * *(f32 *)(tbl + 0x18));
        f1 = *(f32 *)(p + 0x10);
        *(f32 *)(p + 0x10) = f1 - f30 * (f1 * *(f32 *)(tbl + 0x18));
        f1 = *(f32 *)(p + 0x14);
        *(f32 *)(p + 0x14) = f1 - f30 * (f1 * *(f32 *)(tbl + 0x18));
        f1 = fn_8015F068(*(s16 *)(p + 0x24));
        *(f32 *)(p + 0x00) = *(f32 *)(p + 0x00) + (*(f32 *)(p + 0x18) * f1 + *(f32 *)(p + 0x0C));
        *(f32 *)(p + 0x04) = *(f32 *)(p + 0x04) + (*(f32 *)(p + 0x1C) * f1 + *(f32 *)(p + 0x10));
        *(f32 *)(p + 0x08) = *(f32 *)(p + 0x08) + (*(f32 *)(p + 0x20) * f1 + *(f32 *)(p + 0x14));
        if (*(s8 *)(tbl + 0x25) != 0) {
            *(f32 *)(p + 0x00) = *(f32 *)(p + 0x00) + sp14.x;
            *(f32 *)(p + 0x04) = *(f32 *)(p + 0x04) + sp14.y;
            *(f32 *)(p + 0x08) = *(f32 *)(p + 0x08) + sp14.z;
        }
        f1 = *(f32 *)(tbl + 0x00);
        f2 = *(f32 *)(p + 0x00);
        if (f2 < f29 * -f1) {
            *(f32 *)(p + 0x00) = f2 + f1;
        } else if (f2 >= f29 * f1) {
            *(f32 *)(p + 0x00) = f2 - f1;
        }
        f1 = *(f32 *)(tbl + 0x04);
        f2 = *(f32 *)(p + 0x04);
        if (f2 < f29 * -f1) {
            *(f32 *)(p + 0x04) = f2 + f1;
        } else if (f2 >= f29 * f1) {
            *(f32 *)(p + 0x04) = f2 - f1;
        }
        f1 = *(f32 *)(tbl + 0x08);
        f2 = *(f32 *)(p + 0x08);
        if (f2 < f29 * -f1) {
            *(f32 *)(p + 0x08) = f2 + f1;
        } else if (f2 >= f29 * f1) {
            *(f32 *)(p + 0x08) = f2 - f1;
        }
        t = *(s16 *)(p + 0x24);
        i += 1;
        *(s16 *)(p + 0x24) = t + *(s16 *)(p + 0x26);
        p += 0x2C;
    }
    {
        f32 a, one, b, c, d;
        a = *(f32 *)(arg0 + 0x3DC);
        one = lbl_80388414;
        b = *(f32 *)(arg0 + 0x3D8);
        c = *(f32 *)(arg0 + 0x3E0);
        d = a - b;
        if (one != c) {
            if (one != d) {
                *(f32 *)(arg0 + 0x3D8) = c * lbl_80385B00 + b;
                b = *(f32 *)(arg0 + 0x3DC);
                if (d * (b - *(f32 *)(arg0 + 0x3D8)) <= one) {
                    *(f32 *)(arg0 + 0x3D8) = b;
                    *(f32 *)(arg0 + 0x3E0) = one;
                }
                return;
            }
        }
        *(f32 *)(arg0 + 0x3D8) = a;
        *(f32 *)(arg0 + 0x3E0) = lbl_80388414;
    }
}
