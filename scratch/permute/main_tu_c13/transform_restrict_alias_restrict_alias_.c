/*
 * main:tu_c13 - fn_8002D590 (0x8002D590..0x8002FADC, 0x254C bytes of retail text)
 *
 * Reconstruction state: complete structural C transliteration of all 2387
 * instructions, compiling to 0x2538 bytes (retail 0x254C) with GC/1.3 -O4,p.
 * It is NOT byte-exact yet.  Measured agreement: 3.64% of words.
 *
 * Recovered facts that a continuation needs:
 *
 * 1. Retail frame is 0x3b0 and is entered with the aligned-stack idiom
 *      clrlwi r11,r1,28 / mr r12,r1 / subfic r11,r11,-0x3b0 / stwux r1,r1,r11
 *    i.e. the original had a 16-byte aligned local.  This build gets 0x2f0 and
 *    a plain `stwu`, so every r1-relative offset differs.
 *
 * 2. Registers the original pinned across the whole body: r31 = this,
 *    r28 = &lbl_802A2B60, r30 = &lbl_8020A150, r29 = dirty flag (init 0),
 *    r25 = loop index (init 0), r26.  f30/f31 are live temporaries.
 *
 * 3. Retail local frame map (offset, size) as materialised in r1-relative
 *    accesses: 0x010 4, 0x014 4, 0x030 0x10, 0x048 0x10, 0x080 8, 0x088 8,
 *    0x090 8, 0x098 8, 0x0a0 8, 0x0a8 12, 0x0b4 12, 0x0c0 12, 0x0cc 12,
 *    0x0d8 12, 0x0f0 12, 0x100 12, 0x110 12, 0x120 12, 0x130 12, 0x13c 12,
 *    0x150 12, 0x160 12, 0x170 12, 0x180 12, 0x190 12, 0x1a0 12,
 *    0x1b0 12, 0x1c0 12, 0x1d0 12, 0x1e0 12, 0x248 0x34, 0x27c 12,
 *    0x2b0 0x24, 0x2d4 0x2c, 0x300 0x50.  Matching these offsets is the single
 *    largest remaining lever: they drive most of the 2300 differing words.
 *
 * 4. The 0x8002F230 switch reads jumptable_802258E0 (15 entries, values 13..27).
 *    Resolved from build/GF7E01/main.elf .data:
 *      13 -> join (no action)          17, 27 -> 0x8002F248
 *      18, 19 -> 0x8002F304            20 -> 0x8002F274
 *      21 -> 0x8002F2A4                22 -> 0x8002F2D4
 *      14, 15, 16, 23, 24, 25, 26 -> 0x8002F314 (default)
 *    Cases 21 and 22 carry identical bodies in retail.
 *
 * 5. Candidate currently emits two sections retail does not own (.data for the
 *    switch table, .sdata2 for a stray literal); the unit's post chain is
 *    link_alias.py + reloc_offset_alias.py + autopost.py, which do not retarget
 *    them, so jt_lane-style retargeting is still needed here.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

/* local stack layouts used by the original body */
typedef struct Id8 {
    u32 w[2];
} Id8;

typedef struct Mat34 {
    f32 m[12];
} Mat34;

/* Recovered layout of the actor this method belongs to.  Every member name
 * carries its offset in hex; padding only covers gaps the body never reads. */
typedef struct Unk8002D590 {
    u8   pad000[0x006];
    u16  h006;              /* 0x006 */
    u8   pad008[0x020 - 0x008];
    u32  u020;              /* 0x020 */
    u8   pad024[0x034 - 0x024];
    s32  i034;              /* 0x034 */
    u8   pad038[0x040 - 0x038];
    f32  mtx[16];           /* 0x040 */
    Vec3 v80;               /* 0x080 */
    u8   pad08c[0x090 - 0x08c];
    u32  u090;              /* 0x090 */
    u32  u094;              /* 0x094 */
    u8   pad098[0x0d0 - 0x098];
    f32  f0d0;              /* 0x0d0 */
    f32  f0d4;              /* 0x0d4 */
    f32  f0d8;              /* 0x0d8 */
    u8   pad0dc[0x0e2 - 0x0dc];
    u16  h0e2;              /* 0x0e2 */
    u8   pad0e4[0x0e6 - 0x0e4];
    u8   b0e6;              /* 0x0e6 */
    u8   pad0e7[0x0ea - 0x0e7];
    u16  h0ea;              /* 0x0ea */
    u8   pad0ec[0x0ee - 0x0ec];
    s16  w0ee;              /* 0x0ee */
    u8   pad0f0[0x0f8 - 0x0f0];
    u8   b0f8;              /* 0x0f8 */
    u8   b0f9;              /* 0x0f9 */
    u8   pad0fa[0x100 - 0x0fa];
    u32  u100;              /* 0x100 */
    Vec3 v104;              /* 0x104 */
    u8   pad110[0x170 - 0x110];
    Vec3 v170;              /* 0x170 */
    u8   pad17c[0x1b0 - 0x17c];
    f32  f1b0;              /* 0x1b0 */
    f32  f1b4;              /* 0x1b4 */
    f32  f1b8;              /* 0x1b8 */
    f32  f1bc;              /* 0x1bc */
    f32  f1c0;              /* 0x1c0 */
    f32  f1c4;              /* 0x1c4 */
    u32  u1c8;              /* 0x1c8 */
    u8   pad1cc[0x1d0 - 0x1cc];
    f32  f1d0;              /* 0x1d0 */
    f32  f1d4;              /* 0x1d4 */
    f32  f1d8;              /* 0x1d8 */
    Vec3 v1dc;              /* 0x1dc */
    Vec3 v1e8;              /* 0x1e8 */
    Vec3 v1f4;              /* 0x1f4 */
    Vec3 v200;              /* 0x200 */
    Vec3 v20c;              /* 0x20c */
    Vec3 v218;              /* 0x218 */
    Vec3 v224;              /* 0x224 */
    Vec3 v230;              /* 0x230 */
    u8   pad23c[0x29c - 0x23c];
    f32  f29c[5];           /* 0x29c */
    f32  f2b0;              /* 0x2b0 */
    f32  f2b4;              /* 0x2b4 */
    f32  f2b8;              /* 0x2b8 */
    f32  f2bc;              /* 0x2bc */
    f32  f2c0;              /* 0x2c0 */
    f32  f2c4;              /* 0x2c4 */
    f32  f2c8;              /* 0x2c8 */
    f32  f2cc;              /* 0x2cc */
    f32  f2d0;              /* 0x2d0 */
    f32  f2d4;              /* 0x2d4 */
    f32  f2d8;              /* 0x2d8 */
    f32  f2dc;              /* 0x2dc */
    u32  u2e0;              /* 0x2e0 */
    u32  u2e4;              /* 0x2e4 */
    u32  u2e8;              /* 0x2e8 */
    u32  u2ec;              /* 0x2ec */
    u32  u2f0;              /* 0x2f0 */
    s32  i2f4;              /* 0x2f4 */
    s32  i2f8;              /* 0x2f8 */
    s32  i2fc;              /* 0x2fc */
    u32  u300;              /* 0x300 */
    u8   pad304[0x305 - 0x304];
    u8   b305;              /* 0x305 */
    s8   c306;              /* 0x306 */
    s8   c307;              /* 0x307 */
    u8   pad308[0x309 - 0x308];
    s8   c309;              /* 0x309 */
    u8   b30a;              /* 0x30a */
    u8   b30b;              /* 0x30b */
    s8   c30c;              /* 0x30c */
    u8   pad30d[0x30f - 0x30d];
    u8   b30f;              /* 0x30f */
    s8   b310;              /* 0x310 */
    u8   b311;              /* 0x311 */
    u8   b312;              /* 0x312 */
    u8   b313;              /* 0x313 */
    s8   c314;              /* 0x314 */
    u8   pad315[0x318 - 0x315];
    s32  i318;              /* 0x318 */
    s32  i31c;              /* 0x31c */
    s32  i320;              /* 0x320 */
    u8   pad324[0x330 - 0x324];
    f32  f330;              /* 0x330 */
    f32  f334;              /* 0x334 */
    f32  f338;              /* 0x338 */
    f32  f33c;              /* 0x33c */
    f32  f340;              /* 0x340 */
    f32  f344;              /* 0x344 */
    f32  f348;              /* 0x348 */
    u8   pad34c[0x358 - 0x34c];
    Vec3 v358;              /* 0x358 */
    u8   pad364[0x370 - 0x364];
    u32  u370;              /* 0x370 */
    u32  u374;              /* 0x374 */
    u8   pad378[0x380 - 0x378];
    Vec3 v380;              /* 0x380 */
    s32  i38c;              /* 0x38c */
    u8   pad390[0x3b0 - 0x390];
    f32  f3b0;              /* 0x3b0 */
    s16  w3b4;              /* 0x3b4 */
    u8   pad3b6[0x400 - 0x3b6];
} Unk8002D590;

extern u8 lbl_802A2B60[];
extern u8 lbl_8020A150[];
extern u8 lbl_80223470[];
extern u8 lbl_80223480[];
extern u8 lbl_80225880[];
extern u8 lbl_8029A8B0[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802A65CC[];
extern u8 lbl_802A65F8[];
extern u8 lbl_802B2900[];

extern f32 lbl_80385AF8;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;
extern f64 lbl_803871D8;
extern s32 lbl_803871E0;
extern u16 lbl_803871E4;
extern f32 lbl_803871EC;
extern const f32 lbl_803871F0;
extern f32 lbl_803871F4;
extern f32 lbl_803871F8;
extern const f32 lbl_80387200;
extern f32 lbl_80387210;
extern f32 lbl_80387218;
extern f32 lbl_8038721C;
extern const f32 lbl_80387220;
extern f32 lbl_80387224;
extern const f32 lbl_80387228;
extern f32 lbl_8038722C;
extern f64 lbl_80387238;
extern f32 lbl_80387240;
extern f32 lbl_80387244;
extern f32 lbl_80387248;
extern f32 lbl_80387254;
extern f32 lbl_80387260;
extern f32 lbl_80387274;
extern f32 lbl_80387278;
extern f32 lbl_8038727C;
extern f32 lbl_80387280;
extern f32 lbl_80387284;
extern f32 lbl_80387288;
extern f32 lbl_8038728C;
extern f32 lbl_80387290;
extern f32 lbl_80387294;
extern f32 lbl_80387298;
extern f32 lbl_8038729C;
extern f32 lbl_803872A0;
extern f32 lbl_803872A4;
extern f32 lbl_803872A8;
extern f32 lbl_803872AC;
extern f32 lbl_803872B0;
extern f32 lbl_803872B4;
extern f32 lbl_803872B8;
extern f32 lbl_803872BC;
extern f32 lbl_803872C0;
extern f32 lbl_803872C4;
extern f32 lbl_803872C8;
extern f32 lbl_803872CC;
extern f32 lbl_803872D0;
extern f32 lbl_803872D4;
extern f32 lbl_803872D8;
extern f32 lbl_803872DC;
extern f32 lbl_803872E0;


void  fn_8002FBB8();
void  fn_8001E2E8(s32, u8);
s32   fn_800203E4(s32);
void  fn_80020DB4(void*, void*, f32);
s32   fn_80022BF0(Vec3*, void*, f32);
void  fn_80024194(Vec3*, void*, void*);
s32   fn_80024C8C(Vec3*, void*, void*, s32);
f32   fn_80026E48(void*, void*, void*, s32, s32);
f32   fn_80028574(void*, void*, void*, s32);
s32   fn_8002AAE8(void*, Vec3*, void*, f32);
void  fn_8002C19C(void*, void*, void*, s32);
void  fn_8002C52C(void*, void*);
s32   fn_8002C5DC(void*, void*, void*, void*);
s32   fn_8002C8E4(void*, void*, void*, void*);
s32   fn_8002CC40(void*, void*);
s32   fn_8002CF00(void*, void*);
void  fn_8002D2D0(void*, void*);
f32   fn_8002FADC(f32);
void  fn_8002FDD0(void*, void*, void*);
void  fn_80030144(void*, void*, void*);
void  fn_800304AC(void*, void*, void*);
f32   fn_800317AC(s32, f32, f32, f32);
u32   fn_80031848(u32, u32, u32, u32);
u32   fn_80031934(u32, s32, s32, s32);
void  fn_800319F0(void*, void*, void*);
void  fn_80031CC0(void*, void*, void*, void*);
s32   fn_80031F94(f32, f32);
void  fn_80032044(void*, void*, void*);
void  fn_80032148(void*, Vec3*, Vec3*);
void  fn_80032188(void*, s32);
void  fn_80032210(void*, s32);
void  fn_800324F8(void*, s32);
void  fn_800328A8(void*, s32, void*);
void  fn_800355EC(void*);
f32   fn_8003C180(s32, f32, f32, f32);
f32   fn_8003C7E8(f32);
void  fn_8003CE84(void*, void*);
void  fn_8003CFD0(void*, void*);
u8*   fn_8005751C();
f32   fn_80065284(Vec3*, void*, void*, s32, f32);
f32   fn_80066520(Vec3*, void*, void*, s32, f32);
void  fn_80067728();
void  fn_80067828(f32, f32, f32);
void  fn_80067984(s32, s32);
s32   fn_8006F280(Vec3*, void*);
void  fn_8008C92C(Vec3*, void*, void*, void*, s32, s32, s32);
void  fn_80090EBC(f32);
void  fn_80091020(s32, f32);
void  fn_8009145C(s32, Vec3*, s32, s32, f32, f32);
s32   fn_80091A44(s32, s32, s32, s32, f32, f32);
void  fn_800D1D54(Id8, s32);
void  fn_800D20C8(Id8, s32);
void  fn_800D2D78(Id8, void*);
void  fn_800D2DF8(Id8, void*);
void  fn_800D2EF8(Id8, void*);
void  fn_800D32DC(Id8, s32, f32, f32);
void  fn_800D335C(void*, Id8*, void*, void*, void*, void*, void*, void*, f32);
void  fn_800FE83C(u32, f32, f32, f32, s32);
void  fn_8012632C(s32, s32);
void  fn_8015D1C4();
void  fn_8015D214(void*);
void  fn_8015D25C(void*);
void  fn_8015D2A4(s32);
void  fn_8015D484(s32);
void  fn_8015D660(s32);
void  fn_8015D840(f32, f32, f32);
void  fn_8015DE64();
void fn_8015E8A8(void*, void*, void*);
void fn_8015E8DC(void*, void*, f32);
void fn_8015E904(void*, void*);
void fn_8015EA1C(void*, void*);
void fn_8015EAE8(void*, void*);
f32  fn_8015ECBC(void*, void*);
f32  fn_8015ECE4(void*);
s32   fn_8015F068(s32);
void* memset(void*, int, u32);

void fn_8002D590(Unk8002D590* __restrict p) {
    Unk8002D590 *self = p;
    u8   sp300[0x50] __attribute__((aligned(16)));
    u8   spA[0x2c] __attribute__((aligned(16)));
    u8   spB[0x24] __attribute__((aligned(16)));
    f32  v27c[13];
    u8   v248[0x34];
    f32  v21c[11];
    Vec3 v214;
    Vec3 v1e8;
    Vec3 v1e0;
    Vec3 v1d0 __attribute__((aligned(16)));
    Vec3 v1c0 __attribute__((aligned(16)));
    Vec3 vec __attribute__((aligned(16)));
    Vec3 v1a0 __attribute__((aligned(16)));
    Vec3 v190 __attribute__((aligned(16)));
    Vec3 v180 __attribute__((aligned(16)));
    Vec3 v170 __attribute__((aligned(16)));
    Vec3 v160 __attribute__((aligned(16)));
    Vec3 v150 __attribute__((aligned(16)));
    Vec3 v13c;
    f32  rnd[3];
    Vec3 v120;
    Vec3 v110;
    Vec3 v100;
    Vec3 vf0;
    Vec3 vd8;
    Vec3 vcc;
    u8   extraC[0x0c];
    Vec3 vb4;
    Vec3 va8;
    u32  extra[2];
    Id8  id2;
    Id8  hitid;
    Vec3 v88;
    Vec3 v80;
    Vec3 v58;
    Vec3 v30 __attribute__((aligned(16)));
    u32  t14;
    u32  t10;
    void* obj;
    u32   flag;
    u32   dirty;
    s32   off;
    s32   r26;
    u8*   gA;
    u8*   gB;
    s32   idx4;
    s32   r25i;
    s32   r27i;
    s32   r29i;
    f32   f31v;
    f32   f30v;
    gA = lbl_802A2B60;
    gB = lbl_8020A150;
    dirty = 0;
    idx4 = 0;
    id2.w[0] = 0;
    id2.w[1] = -1;

    if (*(u16*)(gA + 0x14a) & 4) {
        return;
    }

    self->f2d8 -= lbl_80385B08;
    if (self->f2d8 < lbl_803871EC) {
        self->f2d8 = lbl_803871EC;
    }
    if (self->f2dc > lbl_803871EC) {
        self->f2dc -= lbl_80385B08;
    }

    self->v218.x = self->v80.x;
    self->v218.y = self->v80.y;
    self->v218.z = self->v80.z;
    vec.x = self->v80.x;
    vec.y = self->v80.y;
    vec.z = self->v80.z;

    obj = (void*)self->u370;
    if (obj != 0 && *(u32*)obj == self->u374) {
        obj = (void*)self->u370;
    } else {
        obj = 0;
    }

    if (obj != 0) {
        fn_8015D214((u8*)obj + 0x40);
        fn_8015EA1C(&vec, &self->v380);
        fn_8015EAE8(extraC, lbl_80223480);
        fn_800319F0(&t10, &t14, extraC);
        off = t14 - self->i38c;
        flag = 1;
    } else {
        self->u370 = 0;
        self->u374 = 0;
        off = 0;
        flag = 0;
    }
    if (flag) {
        self->f2dc = lbl_80387248;
    }
    self->v80.x = vec.x;
    self->v80.z = vec.z;

    if (self->b310 == 0x1f) {
        self->f2d8 = lbl_803871EC;
        memset(spA, 0, 0x2c);
        *(u16*)(spA + 0x28) = 0x22;
        memset(spB, 0, 0x24);
        *(u8*)(spA + 0x2a) = self->b0e6;
        *(u32*)spB = (u32)self;
        *(f32*)(spB + 4) = lbl_80387200;
        *(f32*)(spB + 0x18) = lbl_80387200;
        *(u8*)(spB + 0x20) = 0x1f;
        fn_8002C19C(self, spA, spB, 1);
    }

    if (self->h0ea == 0) {
        fn_8012632C(self->b0e6, 2);
        fn_800328A8(self, 0, lbl_80225880);
        if (self->i318 != -1) {
            fn_80091020(self->i318, lbl_803871EC);
            self->i318 = -1;
        }
        fn_800D335C(&v88, 0, 0, (void*)0x12c, &self->v80, 0, 0, (void*)1, lbl_80387200);
        fn_8009145C(0xd, &self->v80, 0, 0, lbl_80387200, lbl_803871EC);
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }

    if (self->b0f9 != 0) {
        fn_800328A8(self, 0, lbl_80225880);
        self->u020 = (u32)fn_8002FBB8;
        self->b0f8 = 1;
        self->f330 = lbl_80387200;
        self->f334 = lbl_80387200;
        self->f338 = lbl_80387200;
        self->f33c = lbl_80387200;
        self->f340 = lbl_803871EC;
        self->f344 = lbl_803871EC;
        self->f348 = lbl_803871EC;
        self->h006 = self->h006 & ~1;
        self->f3b0 += lbl_80385B08;
        if (self->f3b0 >= lbl_803871F0) {
            fn_800328A8(self, 0, lbl_80225880);
            fn_8003CE84(lbl_802B2900, self);
            fn_8003CFD0(lbl_802B2900, self);
        }
        return;
    }

    {
        s32 d = 0x1e0 / lbl_80385AF4;
        self->w0ee = self->w0ee + d;
    }
    if (self->w0ee > 0x3e9) {
        self->w0ee = 0x3e9;
    }

    if (self->b0e6 >= 4 || (*(u16*)(gA + 0x14a) & 0x20)) {
        self->c309 = 0;
        memset(&self->f1b0, 0, 0x20);
        fn_800FE83C(self->u094, self->v80.x, self->v80.y, self->v80.z, 6);
    } else {
        s32 idx = self->b0e6;
        switch (self->c307) {
        case 0:
            fn_80030144(self, &self->f1b0, (u8*)(lbl_8029A8B0 + idx * 0x98));
            break;
        case 1:
            fn_800304AC(self, &self->f1b0, (u8*)(lbl_8029A8B0 + idx * 0x98));
            break;
        default:
            fn_8002FDD0(self, &self->f1b0, (u8*)(lbl_8029A8B0 + idx * 0x98));
            break;
        }
    }

    self->f2b4 = lbl_803871EC;
    self->f2b4 = -self->f1b4;
    if (self->f2b4 > lbl_80387220) {
        self->f2b4 = lbl_803871EC;
    } else if (self->f2b4 < lbl_80387260) {
        self->f2b4 = lbl_803871EC;
    }
    self->f2b4 *= lbl_80387280;

    if (self->u1c8 & 0x400) {
        if (self->c309 == 0 && self->w0ee > 0xc8) {
            self->c30c = 2;
            self->c309 = 1;
            if (self->v20c.y > lbl_803871EC) {
                self->v20c.y = lbl_803871EC;
            } else {
                self->v20c.y *= lbl_80387284;
            }
        } else {
            self->c309 = 0;
        }
    }
    if (self->c309 != 0) {
        self->w0ee -= 0x2d0 / lbl_80385AF4;
        if (self->w0ee < 0) {
            self->w0ee = 0;
            self->c309 = 0;
        }
    }

    if (self->f2c0 > lbl_803871EC) {
        self->f2c0 -= lbl_80385B08;
    }

    if ((self->u1c8 & 8) && self->f2c0 <= lbl_803871EC) {
        self->f2c0 = lbl_80387288;
        self->f1b8 = lbl_80387200;
        v1a0 = *(Vec3*)(gB + 0x88);
        extra[0] = lbl_803871E0;
        *(u16*)&extra[1] = lbl_803871E4;
        fn_800D335C(&v80, &id2, self, (void*)0x125, &v1a0, extra, (void*)0, (void*)1, lbl_8038728C);
        fn_800D2EF8(id2, &self->mtx);
        fn_800D32DC(id2, 0, lbl_80387290, lbl_8038721C);
        fn_800D20C8(id2, 1);
        fn_800D1D54(id2, 4);
        v1a0.x *= lbl_80387228;
        fn_800D335C(&v58, &id2, self, (void*)0x125, &v1a0, extra, (void*)0, (void*)1, lbl_8038728C);
        fn_800D2EF8(id2, &self->mtx);
        fn_800D32DC(id2, 0, lbl_80387290, lbl_8038721C);
        fn_800D20C8(id2, 1);
        fn_800D1D54(id2, 4);
        if (self->c30c < 1) {
            self->c30c = 1;
        }
    }

    f31v = lbl_80387278 * self->f1b8;
    if (!(self->u1c8 & 0x2000)) {
        if (self->u1c8 & 0x4000) {
            self->u2e4 = (s32)(lbl_80387294 * self->f1c0 + (f32)self->u2e4);
        } else {
            self->u2e4 = (s32)(lbl_80387280 * (lbl_80387274 * self->f1c0));
        }
        if (self->u2e4 > 0x2000) {
            self->u2e4 = 0x2000;
        } else if (self->u2e4 < -0xaaa) {
            self->u2e4 = -0xaaa;
        }
        self->u2ec = fn_80031934(self->u2ec, self->u2e4, 0x258, 0);
        if ((self->u2ec & 0xffff) >= 0x18000) {
            self->u2ec -= 0x10000;
        }
    }
    if (!(self->u1c8 & 0x4000)) {
        if (self->u1c8 & 0x8000) {
            self->u2e8 = (s32)(lbl_80387294 * self->f1bc + (f32)self->u2e8);
        } else {
            self->u2e8 = (s32)(lbl_80387280 * (lbl_80387274 * self->f1bc));
        }
        if (self->u2e8 > 0x1555) {
            self->u2e8 = 0x1555;
        } else if (self->u2e8 < -0x1555) {
            self->u2e8 = -0x1555;
        }
        self->u2f0 = fn_80031934(self->u2f0, self->u2e8, 0x258, 0);
        if ((self->u2f0 & 0xffff) >= 0x18000) {
            self->u2f0 -= 0x10000;
        }
    }
    if (!(self->u1c8 & 0x10000)) {
        r27i = (s32)(lbl_80387280 * (lbl_80387274 * self->f1b0));
    } else if (self->u2f0 > 0x1555) {
        r27i = self->u2f0 - 0x1555;
    } else if (self->u2f0 < -0x1555) {
        r27i = self->u2f0 + 0x1555;
    } else {
        r27i = 0;
    }

    if (self->i034 == 2) {
        self->b30f = 0;
    } else if (!(self->u1c8 & 0x60)) {
        self->b30f = 2;
    } else {
        if (self->u1c8 & 0x20) {
            self->i2fc = 0xffff0000;
            self->f1d0 = lbl_80387228;
        } else {
            self->i2fc = 0x10000;
            self->f1d0 = lbl_80387200;
        }
        self->c309 = 0;
        self->f2c0 = lbl_80387200;
        self->f1d8 = lbl_803871EC;
        self->f1d4 = lbl_803871EC;
        fn_8015D214(&self->mtx);
        fn_8015EAE8(&self->f1d0, &self->f1d0);
        self->i034 = 2;
        if (self->c30c < 1) {
            self->c30c = 1;
        }
        self->u2e8 = 0;
        self->u2e4 = 0;
        self->f2c8 = lbl_80387200;
        self->b30f = 1;
        fn_80091A44(self->b0e6, 9, 0, 0, lbl_80387200, lbl_803871EC);
        fn_80020DB4(&self->v170, self, lbl_80387288);
    }

    if (f31v > lbl_80387298) {
        f31v = lbl_80387298;
    }
    if (f31v < lbl_8038729C) {
        f31v = lbl_8038729C;
    }
    self->f2b0 = fn_800317AC(0x2f8, self->f2b0, f31v, lbl_80387248);
    r27i += self->u300;
    self->u300 = fn_80031848(self->u300, 0, 0x44c, 1);
    self->u2e0 = fn_80031848(self->u2e0, r27i, 0, 0x2900);
    fn_8015D214(&self->mtx);
    fn_8015D484(r26 + (s32)(lbl_803872A0 * (f32)self->u2e0 * lbl_80385B08));
    fn_8015EAE8(&self->v1f4, lbl_80223470);
    fn_8015EAE8(&self->v200, lbl_80223480);
    self->v20c.y -= lbl_803872A4 * lbl_80385B08;
    fn_8015E8DC(&v1d0, &self->v20c, lbl_80385B08);
    self->v80.x += v1d0.x;
    self->v80.y += v1d0.y;
    self->v80.z += v1d0.z;
    fn_8015D214(&self->mtx);
    fn_8015DE64();
    fn_8015EAE8(&v1c0, &self->v20c);
    if (self->i034 != 1) {
        if (dirty) {
            fn_8015E8DC(&v1d0, &self->v200, lbl_803872A8 * lbl_80385B08);
            self->v20c.x += v1d0.x;
            self->v20c.y += v1d0.y;
            self->v20c.z += v1d0.z;
        }
        fn_8002D2D0(self, &v1c0);
    } else {
        fn_8015E8DC(&v190, &self->v200, lbl_80387224 * (self->f2b0 * lbl_80385B08));
        self->v20c.x += v190.x;
        self->v20c.y += v190.y;
        self->v20c.z += v190.z;
        {
            f32 len = fn_8015ECE4(&self->v20c);
            if (len > lbl_803871EC) {
                f32 k = len - lbl_80387248 * (lbl_80385B08 * (len * len));
                self->v20c.x = self->v20c.x * k / len;
                self->v20c.z = self->v20c.z * k / len;
            }
            len = fn_8015ECE4(&self->v20c);
            if (len >= lbl_803872AC) {
                f32 s = lbl_803872AC / len;
                self->v20c.x *= s;
                self->v20c.y *= s;
                self->v20c.z *= s;
            }
        }
    }

    if (self->c309 != 0) {
        f32 t = lbl_80385B08;
        f32 ax = lbl_803871EC * t;
        f32 ay = lbl_803872B0 * t;
        f32 az = lbl_803871EC * t;
        self->v20c.x += ax;
        self->v20c.y += ay;
        self->v20c.z += az;
        if (self->i320 == -1) {
            self->i320 = fn_80091A44(self->b0e6, 0xb, 0, 0, lbl_80387200, lbl_803871EC);
        }
    } else if (self->i320 != -1) {
        fn_80091020(self->i320, lbl_803871EC);
        self->i320 = -1;
    }

    {
        f32 len = fn_8015ECE4(&self->v20c);
        if (len > lbl_803871EC) {
            f32 k = len - lbl_8038727C * (lbl_80385B08 * (len * len));
            k = k / len;
            self->v20c.x *= k;
            self->v20c.y *= k;
            self->v20c.z *= k;
        }
    }
    fn_80032044(&self->mtx, &self->v1f4, &self->v200);
    self->mtx[3] = lbl_803871EC;
    self->mtx[7] = lbl_803871EC;
    self->mtx[11] = lbl_803871EC;
    self->mtx[15] = lbl_80387200;
    self->mtx[12] = self->v80.x;
    self->mtx[13] = self->v80.y;
    self->mtx[14] = self->v80.z;
    memset(sp300, 0, 0x50);
    fn_80067828(self->v80.x, self->v80.z, lbl_80387218);

    if (self->i034 == 2) {
        goto block_2;
    }

    fn_8015E8DC(&v1d0, &self->f1d0, lbl_803872B4 * lbl_80385B08);
    self->v80.x += v1d0.x;
    self->v80.y += v1d0.y;
    self->v80.z += v1d0.z;
    {
        s32 n = fn_8002CF00(self, &v1d0);
        f32 t = lbl_80387200;
        f31v = (f32)n;
        f30v = lbl_803871F4 + lbl_80387224;
        t = t + lbl_80387224;
        vb4.x = lbl_803871EC;
        vb4.y = t;
        vb4.z = lbl_803871EC;
        fn_8015D214(&self->mtx);
        fn_8015EA1C(&vb4, &vb4);
        {
            f32 hit = fn_80065284(&vb4, &v214, self, 0x40c, f30v);
            if (hit > lbl_803871EC) {
                fn_8015E8DC(&vb4, &v21c, lbl_80385B08);
                self->v80.x += vb4.x;
                self->v80.y += vb4.y;
                self->v80.z += vb4.z;
            }
        }
        self->c306 = fn_8002C8E4(self, &v1c0, &v1d0, sp300);
        if (self->c306 >= 1) {
            self->i034 = 0;
        } else {
            self->i034 = 1;
        }
    }
    fn_8015D214(&self->mtx);
    fn_8015EAE8(&v1d0, &v1d0);
    if (self->v1f4.y > lbl_80387288) {
        v1d0.x *= lbl_80387220;
        v1d0.z *= lbl_80387220;
    }
    self->v20c.x += v1d0.x;
    self->v20c.y += v1d0.y;
    self->v20c.z += v1d0.z;
    v1d0.x *= lbl_80385B08;
    v1d0.y *= lbl_80385B08;
    v1d0.z *= lbl_80385B08;
    self->v80.x += v1d0.x;
    self->v80.y += v1d0.y;
    self->v80.z += v1d0.z;

    if (self->i034 != 1) {
        v180 = *(Vec3*)lbl_802A2B50;
        r25i = 0;
        do {
            Vec3 a, b;
            const s8* tbl = (const s8*)&lbl_803871D8;
            s32 i0 = tbl[r25i * 2];
            s32 i1 = tbl[r25i * 2 + 1];
            fn_8015E8A8(&v160, (Vec3*)((u8*)self + i0 * 0xc + 0x23c), &self->v80);
            fn_8015E8A8(&v150, (Vec3*)((u8*)self + i1 * 0xc + 0x23c), &self->v80);
            fn_80032148(&v170, &v150, &v160);
            v180.x += v170.x;
            v180.y += v170.y;
            v180.z += v170.z;
            r25i++;
        } while (r25i < 4);
        fn_8015E904(&self->v1f4, &v180);
        if (self->f2c8 > lbl_80387220 && self->c30c < 1) {
            self->c30c = 1;
        }
        self->f2c8 = lbl_803871EC;
    } else {
        self->v1f4.y += lbl_80387254 * lbl_80385B08;
        self->f2c8 += lbl_80385B08;
    }
    fn_80032044(&self->mtx, &self->v1f4, &self->v200);
    self->mtx[3] = lbl_803871EC;
    self->mtx[7] = lbl_803871EC;
    self->mtx[11] = lbl_803871EC;
    self->mtx[15] = lbl_80387200;
    self->mtx[12] = self->v80.x;
    self->mtx[13] = self->v80.y;
    self->mtx[14] = self->v80.z;
    goto after_state;

block_2:
    fn_8015E8DC(&v1d0, &self->f1d0, lbl_803872B4 * lbl_80385B08);
    self->v80.x += v1d0.x;
    self->v80.y += v1d0.y;
    self->v80.z += v1d0.z;
    f31v = (f32)fn_8002CC40(self, &v1d0);
    if (f31v > lbl_803871EC) {
        self->f1d0 = fn_800317AC(0x2f8, self->f1d0, lbl_803871EC, lbl_803871EC);
        self->f1d8 = fn_800317AC(0x2f8, self->f1d8, lbl_803871EC, lbl_803871EC);
    }
    f30v = lbl_803871F4 + lbl_80387224;
    va8.x = lbl_803871EC;
    va8.y = lbl_80387200 + lbl_80387224;
    va8.z = lbl_803871EC;
    fn_8015D214(&self->mtx);
    fn_8015EA1C(&va8, &va8);
    {
        f32 hit = fn_80065284(&va8, &v1e0, self, 0x40c, f30v);
        if (hit > lbl_803871EC) {
            fn_8015E8DC(&va8, &v1e8, lbl_80385B08);
            self->v80.x += va8.x;
            self->v80.y += va8.y;
            self->v80.z += va8.z;
        }
    }
    fn_8002C5DC(self, &v1c0, &v1d0, sp300);
    fn_8015D214(&self->mtx);
    fn_8015EAE8(&v1d0, &v1d0);
    if (self->v1f4.y > lbl_80387288) {
        v1d0.x *= lbl_80387220;
        v1d0.z *= lbl_80387220;
    }
    self->v20c.x += v1d0.x;
    self->v20c.y += v1d0.y;
    self->v20c.z += v1d0.z;
    v1d0.x *= lbl_80385B08;
    v1d0.y *= lbl_80385B08;
    v1d0.z *= lbl_80385B08;
    self->v80.x += v1d0.x;
    self->v80.y += v1d0.y;
    self->v80.z += v1d0.z;
    fn_8015D214(&self->mtx);
    r25i = 0x16800 / lbl_80385AF4;
    if (self->i2fc > 0) {
        self->i2fc -= r25i;
        fn_8015D660(-r25i);
        if (self->i2fc < 0) {
            self->i2fc = 0;
            self->i034 = 0;
        }
    } else {
        self->i2fc += r25i;
        fn_8015D660(r25i);
        if (self->i2fc > 0) {
            self->i2fc = 0;
            self->i034 = 0;
        }
    }
    fn_8015D25C(&self->mtx);
    fn_80031F94(self->v1f4.x * self->v1f4.x + self->v1f4.z * self->v1f4.z, self->v1f4.y);
    r25i = 0;
    {
        s32 a = fn_80031F94(self->v1f4.x * self->v1f4.x + self->v1f4.z * self->v1f4.z, self->v1f4.y);
        r25i = a + a / 2;
        if (fn_8015F068(r25i) < lbl_803871EC) {
            f30v = -fn_8015F068(r25i);
        } else {
            f30v = fn_8015F068(r25i);
        }
    }
    v13c.x = self->v80.x;
    v13c.y = lbl_80387200 + self->v80.y;
    v13c.z = self->v80.z;
    {
        f32 g = fn_80066520(&v13c, &v27c, self, 8, lbl_80387200);
        f32 d = self->v80.y - (lbl_803872B8 * f30v + lbl_80387200) - g;
        if (d < lbl_803871EC) {
            self->v80.y = self->v80.y - d;
            self->v20c.y = lbl_803871EC;
        }
    }

after_state:
    fn_80067728();
    if (self->h0ea < 0x190) {
        if (self->f2b8 > lbl_803871EC) {
            self->f2b8 -= lbl_80385B08;
        }
        if (self->f2b8 <= lbl_803871EC) {
            u32 seed;
            u8* rndp;
            seed = 0;
            rndp = (u8*)&seed;
            (void)rndp;
            rnd[0] = lbl_80387220 - lbl_8038727C * (f32)fn_800203E4(0x64);
            if (fn_800203E4(0x64) != 0) {
                rnd[0] += lbl_803871F0;
            } else {
                rnd[0] -= lbl_803871F0;
            }
            rnd[1] = lbl_80387220 + lbl_8038727C * (f32)fn_800203E4(0x64);
            rnd[2] = lbl_80387220 - lbl_8038727C * (f32)fn_800203E4(0x64);
            id2.w[0] = 0;
            id2.w[1] = -1;
            fn_800D335C(&v30, &id2, self, (void*)0x129, &rnd[0], (void*)0, (void*)0, (void*)1, lbl_80387220);
            fn_800D2D78(id2, &self->mtx[12]);
            fn_800D2DF8(id2, &self->mtx);
            fn_800D1D54(id2, 4);
            self->f2b8 = lbl_803871F8 * (f32)(self->h0ea + fn_800203E4(0xc8)) + lbl_803872BC;
        }
    }
    if (self->h0e2 != 0) {
        self->h0e2 = 0;
        r29i = 1;
    }
    if (f31v < lbl_803871EC) {
        f31v = lbl_803871EC;
    }
    if (f31v > lbl_80387200) {
        f31v = lbl_80387200;
    }
    self->f2d0 = fn_800317AC(0x898, self->f2d0, f31v, lbl_8038727C);
    {
        u8* q = (u8*)fn_8005751C();
        f32 d = fn_8015ECE4(&self->v80);
        if (d > *(f32*)(q + 4)) {
            fn_8015E8DC(&v120, &self->v80, (*(f32*)(q + 4) - d) / d);
            self->v80.x += v120.x;
            self->v80.y += v120.y;
            self->v80.z += v120.z;
        }
    }
    if (fn_8006F280(&self->v80, v248)) {
        f32* n = (f32*)(v248 + 8);
        f32  s = *(f32*)(v248 + 0x2c);
        self->v80.x += n[0] * s;
        self->v80.y += n[1] * s;
        self->v80.z += n[2] * s;
    }
    if (f31v > lbl_803871EC) {
        self->f0d0 *= lbl_80387248;
        self->f0d4 *= lbl_80387248;
        self->f0d8 *= lbl_80387248;
    }
    self->v80.x += self->f0d0;
    self->v80.y += self->f0d4;
    self->v80.z += self->f0d8;
    self->f0d0 = *(f32*)(lbl_802A2B50 + 0);
    self->f0d4 = *(f32*)(lbl_802A2B50 + 4);
    self->f0d8 = *(f32*)(lbl_802A2B50 + 8);
    fn_80024194(&v110, self, lbl_802A2B50);
    if (f31v > lbl_803871EC) {
        v110.x *= lbl_80387248;
        v110.y *= lbl_80387248;
        v110.z *= lbl_80387248;
    }
    self->v80.x += v110.x;
    self->v80.y += v110.y;
    self->v80.z += v110.z;
    {
        s32 a = fn_80031F94(self->v200.x, self->v200.z);
        self->u094 = fn_80031934(self->u094, (s32)(lbl_803872C0 * self->f1c4 + (f32)a), 0x2f8, 0xa);
        if ((self->u094 & 0xffff) >= 0x18000) {
            self->u094 -= 0x10000;
        }
        self->u090 = fn_80031934(self->u090, -(self->u2ec / 2), 0x2f8, 0xa);
        if ((self->u090 & 0xffff) >= 0x18000) {
            self->u090 -= 0x10000;
        }
    }
    fn_8015D214(&self->mtx);
    fn_8015D840(lbl_803871EC, lbl_80387200, lbl_803871EC);
    fn_8015D484(self->u2f0);
    fn_8015D840(lbl_803871EC, lbl_803871EC, lbl_80387260);
    fn_8015D2A4(-self->u2ec);
    vd8 = *(Vec3*)(gB + 0x94);
    fn_8015EA1C(&self->v1e8, &vd8);
    fn_8015D1C4();
    fn_8015D484(self->u2f0 + self->u094);
    fn_8015D2A4(-self->u2ec);
    fn_8015EAE8(&self->v230, lbl_80223480);
    fn_8015D214(&self->mtx);
    fn_8015DE64();
    fn_8015EAE8(&v100, &self->v104);
    {
        Vec3 n;
        n.x = -v100.x;
        n.y = -v100.y;
        n.z = -v100.z;
        fn_80031CC0(&self->i2f4, &self->i2f8, &n, &v100);
        self->i2f4 = -self->i2f4;
        if (self->i2f4 > 0x2000) {
            self->i2f4 = 0x2000;
        } else if (self->i2f4 < -0xaaa) {
            self->i2f4 = -0xaaa;
        }
    }
    fn_8015D214(&self->mtx);
    fn_8015D840(lbl_803871EC, lbl_80387200, lbl_803871EC);
    fn_8015D484(self->i2f8);
    fn_8015D840(lbl_803871EC, lbl_803871EC, lbl_80387260);
    fn_8015D2A4(-self->i2f4);
    vcc = *(Vec3*)(gB + 0xa0);
    fn_8015EA1C(&self->v1dc, &vcc);
    if (self->u1c8 & 0x200) {
        self->f2c4 += lbl_80385B08;
        if (self->f2c4 >= lbl_803871F0) {
            self->f2c4 = lbl_803871F0;
        }
    } else {
        self->f2c4 -= lbl_80385B08;
        if (self->f2c4 < lbl_803871EC) {
            self->f2c4 = lbl_803871EC;
        }
    }
    self->b312 = 0;
    if (self->f2c4 > lbl_80387240) {
        self->b311 = 1;
        if (self->b0e6 < 4) {
            self->b312 = 1;
        }
    } else {
        self->b311 = 0;
    }
    self->b30b = 0;
    if (self->c309 != 0) {
        self->b30b = 3;
    } else {
        if (self->f1b4 > lbl_80387244) {
            self->b30b = 1;
        }
        if (self->f1b4 < lbl_803872C4) {
            self->b30b = 2;
        }
    }
    if (self->f2c4 > lbl_80387200) {
        self->b30a = (self->b305 != 0) ? 0x25 : 0x24;
    } else {
        self->b30a = (self->b305 != 0) ? 0x23 : 0x22;
    }
    self->b313 = 0;
    if (self->f2bc > lbl_803871EC) {
        self->f2bc -= lbl_80385B08;
    } else if (self->u1c8 & 1) {
        if (self->f2c4 > lbl_80387200) {
            self->f2bc = fn_80026E48(self, &self->v1dc, &self->v230, self->b30a, *(u32*)&self->u100);
            fn_800355EC(&self->u100);
        } else {
            self->f2bc = fn_80028574(self, &self->u100, &self->v1dc, self->b30a);
            self->b313 = 1;
        }
        self->v20c.y += lbl_80387228;
        self->f2c4 = lbl_803871EC;
    }
    self->v104 = self->v230;

    if (self->b0e6 < 4) {
        s32 r25s = fn_80022BF0(&self->v80, self, lbl_803871F0);
        if (r25s >= 0) {
            switch (r25s) {
            case 13:
                break;
            case 17:
            case 27:
                self->b305 = 1;
                fn_80091A44(self->b0e6, 0x90, 0, 0, lbl_80387200, lbl_803871EC);
                break;
            case 18:
            case 19:
                fn_80032188(self, r25s);
                break;
            case 20:
                fn_80032210(self, r25s);
                fn_80091A44(self->b0e6, 0x94, 0, 0, lbl_80387200, lbl_803871EC);
                break;
            case 21:
                fn_80032210(self, r25s);
                fn_80091A44(self->b0e6, 0x93, 0, 0, lbl_80387200, lbl_803871EC);
                break;
            case 22:
                fn_80032210(self, r25s);
                fn_80091A44(self->b0e6, 0x93, 0, 0, lbl_80387200, lbl_803871EC);
                break;
            default:
                fn_800324F8(self, r25s);
                break;
            }
            fn_8001E2E8(r25s, self->b0e6);
        }
    }

    {
        f32 d = fn_8015ECE4(&self->v224);
        if (d > lbl_803872C8) {
            u8* g = lbl_802A65CC;
            g[0x20] = 3;
            *(u16*)(g + 0x28) = 0x26;
            g[0x2a] = self->b0e6;
            *(u32*)(g + 0x24) = 0x910;
            if (self->b0e6 < 4) {
                *(u32*)(g + 0x24) &= ~(1 << self->b0e6);
            }
            *(u32*)(g + 0) = (u32)self;
            *(f32*)(g + 4) = self->v80.x;
            *(f32*)(g + 8) = self->v80.y;
            *(f32*)(g + 0xc) = self->v80.z;
            fn_8015E8DC((Vec3*)(g + 0x10), &self->v224, lbl_80387254 / d);
            *(f32*)(g + 0x10) += *(f32*)(g + 4);
            *(f32*)(g + 0x14) += *(f32*)(g + 8);
            *(f32*)(g + 0x18) += *(f32*)(g + 0xc);
            {
                s32 r = fn_80024C8C((Vec3*)(g + 0x10), lbl_802A65F8, &vf0, 0x4000);
                if (r >= 0) {
                    f32 s = fn_8015ECE4(&self->v20c);
                    r25i = r;
                    if (r25i == 0) {
                        vf0.x *= lbl_803872CC * s;
                        vf0.y *= lbl_803872CC * s;
                        vf0.z *= lbl_803872CC * s;
                    } else if (r25i == 1) {
                        vf0.x *= lbl_803872D0 * s;
                        vf0.y *= lbl_803872D0 * s;
                        vf0.z *= lbl_803872D0 * s;
                        vf0.x -= self->v20c.x;
                        vf0.y -= self->v20c.y;
                        vf0.z -= self->v20c.z;
                    } else if (r25i == 2) {
                        vf0.x *= lbl_803872D0 * s;
                        vf0.y *= lbl_803872D0 * s;
                        vf0.z *= lbl_803872D0 * s;
                        vf0.x -= self->v20c.x;
                        vf0.y -= self->v20c.y;
                        vf0.z -= self->v20c.z;
                        if (self->h0ea > 0x64) {
                            self->h0ea -= 0x64;
                        } else {
                            self->h0ea = 0;
                        }
                    }
                    self->v20c.x += vf0.x;
                    self->v20c.y += vf0.y;
                    self->v20c.z += vf0.z;
                    self->c30c = 2;
                    fn_80091A44(self->b0e6, 0x37, 0, 0, lbl_80387200, lbl_803871EC);
                    r29i = 1;
                }
            }
        }
    }

    if (r29i != 0 && self->i034 != 2) {
        self->v20c.y = lbl_80385B08 * (lbl_803872A4 * (f32)(fn_800203E4(0x7d0) - 0x3e8) / lbl_803872A8);
        self->v1f4.y += lbl_80385B08 * ((f32)(fn_800203E4(0x3e8) - 0x1f4) / lbl_8038721C);
        self->v1f4.x += lbl_80385B08 * ((f32)(fn_800203E4(0x3e8) - 0x1f4) / lbl_803872D4);
        fn_8015E904(&self->v1f4, &self->v1f4);
        fn_80032044(&self->mtx, &self->v1f4, &self->v200);
        self->mtx[3] = lbl_803871EC;
        self->mtx[7] = lbl_803871EC;
        self->mtx[11] = lbl_803871EC;
        self->mtx[15] = lbl_80387200;
        self->mtx[12] = self->v80.x;
        self->mtx[13] = self->v80.y;
        self->mtx[14] = self->v80.z;
    }

    fn_8015E8A8(&self->v224, &self->v80, &self->v218);
    self->v224.x *= lbl_80385AF8;
    self->v224.y *= lbl_80385AF8;
    self->v224.z *= lbl_80385AF8;
    f30v = fn_8015ECBC(&self->v200, &self->v224);
    if (self->f2b0 <= lbl_803871EC) {
        if (self->i31c != -1) {
            fn_80091020(self->i31c, lbl_803871EC);
            self->i31c = -1;
        }
    } else if (self->i31c == -1) {
        self->i31c = fn_80091A44(self->b0e6, 8, 0, 0, lbl_80387200, lbl_803871EC);
    }
    if (self->i31c != -1) {
        fn_80090EBC(lbl_80385B08 * (f30v < lbl_803871EC ? -f30v : f30v));
    }
    f30v = lbl_803872D8 * (f32)self->u2e0 * lbl_803872A0 / lbl_8038722C;
    {
        f32 add = fn_8015ECBC(&self->v200, &self->v224);
        s32 i;
        for (i = 0; i < 4; i++) {
            self->f29c[i] = (*(s16*)((u8*)sp300 + 0x48 + i * 2) != 0) ? f30v : lbl_803871EC;
            if (i == 0 || i == 3) {
                self->f29c[i] *= lbl_80387228;
            }
            self->f29c[i] += add;
            *(f32*)((u8*)sp300 + 0x30 + i * 4) = self->f29c[i];
        }
    }
    fn_8002C52C(self, sp300);
    self->b310 = fn_8002AAE8(&self->u370, &self->v80, self, lbl_80387200);

    if (self->i034 != 2) {
        if (self->f2cc > lbl_803871EC) {
            self->f2cc -= lbl_80385B08;
        }
    } else {
        self->f2cc = lbl_80387244;
    }
    if ((self->u1c8 & 0x10) && self->f2cc == lbl_803871EC && gA[0x154] != 0) {
        fn_800328A8(self, 0, lbl_80225880);
        if (self->i318 != -1) {
            fn_80091020(self->i318, lbl_803871EC);
            self->i318 = -1;
        }
    }
    if (self->c30c >= 0 && self->b0e6 < 4) {
        fn_8012632C(self->c30c, self->b0e6);
    }
    self->c30c = -1;
    if (gA[0x13d] == 1 && self->b0e6 >= 4) {
        self->f2d4 += lbl_80387220 * lbl_80385B08;
        if (fn_8003C7E8(self->f2d4) < lbl_803871EC) {
            f30v = -(lbl_803871F0 * -fn_8003C7E8(self->f2d4));
        } else {
            f30v = lbl_803871F0 * fn_8003C7E8(self->f2d4);
        }
        f31v = fn_8003C180(0, lbl_803872DC, lbl_80387288, f30v);
        self->f334 = fn_8003C180(0, lbl_80387210, lbl_803872E0, f30v);
        self->f330 = f31v;
        self->f338 = lbl_80387200;
        self->f33c = lbl_80387200;
        self->f340 = lbl_803871EC;
        self->f344 = lbl_803871EC;
        self->f348 = lbl_803871EC;
    } else {
        fn_8008C92C(&self->v80, &self->f340, &self->v358, &self->f330, 0, 6, 0);
        self->f2d4 = lbl_80387220;
    }
    if (self->v1f4.y < lbl_803871EC) {
        fn_80067984(self->w3b4, 0);
        self->c314 = -1;
    } else if (self->v1f4.y > lbl_80387248) {
        fn_80067984(self->w3b4, 1);
        self->c314 = 0;
    }
}
