typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Node {
    u8 pad00[0x04];
    u8 unk04;
    u8 pad05[0x18 - 0x05];
    struct Node *unk18;
    u8 pad1C[0xE6 - 0x1C];
    s16 unkE6;
    u8 padE8[0xEB - 0xE8];
    u8 unkEB;
    u8 padEC[0x11C - 0xEC];
    f32 unk11C;
    f32 unk120;
    f32 unk124;
} Node;

typedef struct {
    Node *unk00;
    u8 pad04[0x20 - 0x04];
    u32 unk20;
    u8 pad24[0x3C - 0x24];
    u32 unk3C;
    u8 pad40[0x58 - 0x40];
    u32 unk58;
    u8 pad5C[0x74 - 0x5C];
    u32 unk74;
} Glob;

extern Glob lbl_802B2900;

void fn_8008A6F0(void) {
}

/* Declaration order matters: `n` is declared before `count`, which is what
   puts the loop counter in r7 (the accumulator of the four-count sum) and
   lets the node pointer reuse r5.  The count is summed left to right with
   separate statements, and the squared-distance sum is spelled with dx
   first, which is what fixes the order of the subtractions and the FPR
   assignment. */
void fn_8008A6F4(Vec3 *v, f32 r) {
    Node *n;
    signed int count;
    f32 d2;
    f32 dx;
    f32 dy;
    f32 dz;
    u32 c0;
    u32 c1;
    u32 c2;
    u32 c3;
    f32 r2;

    c0 = lbl_802B2900.unk20;
    c1 = lbl_802B2900.unk3C;
    c2 = lbl_802B2900.unk58;
    c3 = lbl_802B2900.unk74;
    r2 = r * r;
    count = c0 + c1;
    count += c2;
    count += c3;
    n = lbl_802B2900.unk00;
    while (count > 0) {
        if (n->unk04 == 0xD) {
            if (n->unkE6 > 0) {
                dx = n->unk11C - v->x;
                dy = n->unk120 - v->y;
                dz = n->unk124 - v->z;
                d2 = dx * dx + dy * dy + dz * dz;
                if (d2 <= r2) {
                    n->unkEB = 0x3C;
                    n->unkE6 = 0;
                }
            }
        }
        n = n->unk18;
        count--;
    }
}
