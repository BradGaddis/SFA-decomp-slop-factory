typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct {
    u8 pad[0x1C];
    s32 w1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    u32 w30;
    u8 rest[0x40 - 0x34];
} Rec;

extern Rec lbl_802DCA10[];
extern s32 lbl_80385B04;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A098;
extern const f32 lbl_8038A0A4;
extern const f32 lbl_8038A0C8;
extern const f32 lbl_8038A0CC;

extern "C" f32 fn_8015F068(s32);

extern "C" void fn_8010A3E4(s32 idx) {
    Rec *r = &lbl_802DCA10[idx];

    if (idx < 0 || idx >= 4) {
        return;
    }
    if (r->w30 == 0) {
        return;
    }
    switch (r->w30) {
    case 1:
        r->f2C = lbl_8038A098;
        r->f20 = lbl_8038A0A4;
        r->f24 = lbl_8038A098;
        r->f28 = lbl_8038A0A4;
        r->w1C = 0;
        r->w30++;
        /* fall through */
    case 2:
        r->w1C += lbl_80385B04 * 2;
        r->f24 = lbl_8038A0C8 * fn_8015F068(r->w1C);
        if (r->w1C >= 0x4000 && r->f24 <= lbl_8038A0A4) {
            r->f24 = lbl_8038A0A4;
            r->w30++;
        }
        return;
    case 3:
        r->f2C += lbl_80385B08;
        if (r->f2C >= lbl_8038A0A4) {
            r->w1C = 0x8000;
            r->w30++;
        }
        return;
    case 4:
        r->w1C += lbl_80385B04 / 2;
        r->f28 = lbl_8038A0A4 + fn_8015F068(r->w1C);
        r->f20 += lbl_80385B08;
        r->f24 -= lbl_8038A0CC * lbl_80385B08;
        if (r->w1C >= 0xC000) {
            r->w30 = 0;
        }
        return;
    }
}
