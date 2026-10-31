typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u8 pad00[0x38];
    u32 unk38;
    u8 pad3C[0xC0 - 0x3C];
    u32 unkC0;
    u32 unkC4;
    u32 unkC8;
    u32 unkCC;
    u32 unkD0;
    u32 unkD4;
    u32 unkD8;
    u32 unkDC;
} Ctx;

extern Ctx *lbl_80386018;

/* FP constants are literals (retail register order); 100% with the units.json "rehome" postprocess. */
f32 fn_800A375C(const Vec3 *a, const Vec3 *b) {
    f32 r;

    r = ((a->x + a->y + a->z) - (b->x + b->y + b->z) / 2.0f) / 3.0f;
    if (r < 0.0f) {
        r = 0.0f;
    }
    return r;
}

void fn_800A37A8(void) {
    if (lbl_80386018 == 0) {
        return;
    }
    lbl_80386018->unkC0 = 0;
    lbl_80386018->unkD0 = (u32)-1;
    lbl_80386018->unkC4 = 0;
    lbl_80386018->unkD4 = (u32)-1;
    lbl_80386018->unkC8 = 0;
    lbl_80386018->unkD8 = (u32)-1;
    lbl_80386018->unkCC = 0;
    lbl_80386018->unkDC = (u32)-1;
    lbl_80386018->unk38 = 0;
}
