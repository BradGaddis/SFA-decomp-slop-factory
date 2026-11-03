typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct {
    /*0x00*/ u32 unk00;
    /*0x04*/ f32 unk04;
    /*0x08*/ f32 unk08;
    /*0x0C*/ f32 unk0C;
    /*0x10*/ f32 unk10;
    /*0x14*/ u32 unk14;
} Node;

typedef struct UnkUnk UnkUnk;

typedef struct {
    /*0x00*/ u32 unk00;
    /*0x04*/ u8 pad04[0x0C];
    /*0x10*/ u32 unk10;
    /*0x14*/ u8* unk14;
    /*0x18*/ u8 unk18;
    /*0x19*/ u8 unk19;
    /*0x1A*/ u8 unk1A;
    /*0x1B*/ u8 unk1B;
    /*0x1C*/ u8 unk1C;
    /*0x1D*/ u8 unk1D;
    /*0x1E*/ u8 unk1E;
} Sub;

typedef struct {
    /*0x000*/ s32 unk000;
    /*0x004*/ s32 unk004;
    /*0x008*/ s32 unk008;
    /*0x00C*/ u32 unk00C;
    /*0x010*/ u8 pad010[0x10];
    /*0x020*/ s32 unk020;
    /*0x024*/ s32 unk024;
    /*0x028*/ s32 unk028;
    /*0x02C*/ u8 unk02C[0x34];
    /*0x060*/ s32 unk060;
    /*0x064*/ u8 pad064[0x08];
    /*0x06C*/ s32 unk06C;
    /*0x070*/ u32 unk070;
    /*0x074*/ u8 pad074[0x08];
    /*0x07C*/ u32 unk07C;
    /*0x080*/ s32* unk080;
    /*0x084*/ void** unk084;
    /*0x088*/ Sub* unk088;
    /*0x08C*/ u8* unk08C;
    /*0x090*/ u8* unk090;
    /*0x094*/ s32 unk094[8];
    /*0x0B4*/ s32 unk0B4[20];
    /*0x104*/ s32 unk104[20];
    /*0x154*/ s32 unk154[16];
    /*0x194*/ s32 unk194[16];
} Unk;

extern u32 lbl_80386A7C;
extern u32 lbl_8038593C;
extern u32 lbl_80386974;
extern f32 lbl_802FA330[];
extern f32 lbl_802FA358[];
extern const f32 lbl_8038ACC8;
extern const f32 lbl_8038ACCC;
extern const f64 lbl_8038ACD0;
extern void fn_80182218(s32, s32, s32, s32, u32);
extern void fn_80187990(u8*, u32, u32);
extern void fn_8013ADD0(u8*, f32, f32, f32);
extern u32 fn_801EFB1C(f64);

static inline u8* findRec(Sub* s, u32 bit, u32 type) {
    u8* n;

    if ((s->unk10 & bit) == 0) {
        n = 0;
    } else {
        n = s->unk14;
        while (*(u32*) n != type) {
            switch (*(u32*) n) {
            case 0:
                n += 0x18;
                break;
            case 1:
                n += 0x18;
                break;
            case 2:
                n += 8;
                break;
            case 3:
                n += 8;
                break;
            }
        }
    }
    return n;
}

void fn_8016AE58(Unk* p) {
    u8* q;
    u8* r;
    f32 f;
    u32 ok;

    p->unk094[p->unk000] = 0x3C;
    if (p->unk088->unk14 == 0) {
        ok = 0;
        goto done;
    }
    q = findRec(p->unk088, 1, 0);
    if (q != 0) {
        ((Node*) q)->unk0C = ((Node*) q)->unk04 * lbl_802FA330[((Node*) q)->unk14];
        ((Node*) q)->unk10 = ((Node*) q)->unk08 * lbl_802FA358[((Node*) q)->unk14];
        fn_8013ADD0(p->unk02C, ((Node*) q)->unk0C, ((Node*) q)->unk10, lbl_8038ACC8);
        goto found;
    }
    r = findRec(p->unk088, 2, 1);
    if (r == 0) {
        goto fail;
    }
    if (lbl_8038593C != 0 && ((Node*) r)->unk14 != lbl_80386974) {
        ((Node*) r)->unk14 = lbl_80386974;
        f = ((Node*) r)->unk04;
        ((Node*) r)->unk0C = (f32) (lbl_80386974 % fn_801EFB1C(f)) / f;
        if (((Node*) r)->unk04 < lbl_8038ACC8) {
            ((Node*) r)->unk0C = lbl_8038ACCC + ((Node*) r)->unk0C;
        }
        ((Node*) r)->unk10 = (f32) (lbl_80386974 % fn_801EFB1C(__fabs(((Node*) r)->unk08))) / ((Node*) r)->unk08;
        if (((Node*) r)->unk08 < lbl_8038ACC8) {
            ((Node*) r)->unk10 = lbl_8038ACCC + ((Node*) r)->unk10;
        }
    }
    fn_8013ADD0(p->unk02C, ((Node*) r)->unk0C, ((Node*) r)->unk10, lbl_8038ACC8);
    goto found;
fail:
    ok = 0;
    goto done;
found:
    ok = 1;
done:
    if (ok) {
        fn_80187990(p->unk02C, p->unk024 + 0x40, 0);
        fn_80182218(p->unk000, 1, p->unk088->unk19 + 4, 0, p->unk024 + 0x40);
        p->unk024 = p->unk024 + 3;
    } else {
        fn_80182218(p->unk000, 1, p->unk088->unk19 + 4, 0, 0x7D);
    }
}
