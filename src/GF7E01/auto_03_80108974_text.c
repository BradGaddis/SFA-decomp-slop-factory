typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 w;
} Ent;

typedef struct {
    u32 e0[4];
    Vec3 v[4];
    u8 pad40[0x10];
    f32 f[4];
    u8 pad60[0x40];
} Sub;

typedef struct {
    u8 pad000[0xE0];
    Sub sub[4];
    Ent e[4];
} Elem;

extern Elem *lbl_80386388;
extern const f32 lbl_80389FF0;

void fn_80108974(s32 idx, Vec3 *v, u32 w) {
    if (lbl_80386388 == 0) {
        return;
    }
    if (idx < 0 || idx >= 4) {
        return;
    }
    lbl_80386388->e[idx].x = v->x;
    lbl_80386388->e[idx].y = v->y;
    lbl_80386388->e[idx].z = v->z;
    lbl_80386388->e[idx].w = w;
}

void fn_801089D4(s32 a, s32 b) {
    if (lbl_80386388 == 0) {
        return;
    }
    if (a < 0 || a >= 4) {
        return;
    }
    if (b < 0 || b >= 4) {
        return;
    }
    lbl_80386388->sub[a].e0[b] = b;
    lbl_80386388->sub[a].v[b].x = lbl_80386388->e[b].x;
    lbl_80386388->sub[a].v[b].y = lbl_80386388->e[b].y;
    lbl_80386388->sub[a].v[b].z = lbl_80386388->e[b].z;
    lbl_80386388->sub[a].f[b] = lbl_80389FF0;
}
