#include "types.h"

typedef struct {
    u8 pad0[0x68];
    u32 unk68;
} Node;

typedef struct {
    u16 f0;
    u16 f1;
    u16 f2;
    u16 f3;
    u16 f4;
    u16 f5;
    u16 f6;
    u16 f7;
} Rec16;

typedef struct {
    u8 pad0[0xA8];
    u32 unkA8;
    u8 pad1[0x101 - 0xAC];
    u8 unk101;
    u8 pad2[0x154 - 0x102];
    u8 unk154;
    u8 pad3[0x159 - 0x155];
    u8 unk159[2];
    u8 unk15B;
    u8 pad4[0x168 - 0x15C];
    Node *unk168;
    Node *unk16C;
    Node *unk170;
    Node *unk174;
    Node *unk178;
    Node *unk17C;
    Node *unk180;
    Node *unk184;
    Node *unk188;
    Node *unk18C;
    Node *unk190;
    Node *unk194;
} Obj;

extern u8 lbl_80227558[];
extern u16 lbl_803851F0;

u32 fn_8004980C(Obj *arg0) {
    u8 *p;
    u8 *t;
    u8 *t2;
    u8 *t3;
    u8 *w;
    u16 *term;
    s32 i;
    s32 k;

    p = lbl_80227558;
    if (arg0->unk154 == 2) {
        t = p + 0x180;
        w = (u8 *) arg0;
        term = &lbl_803851F0;
        k = 0;
        t2 = t + 2;
        arg0->unkA8 = *(u16 *) (t + arg0->unk15B * 0x10);
        arg0->unk168->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x10);
        arg0->unk16C->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x10 + 2);
        arg0->unk170->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x10 + 4);
        arg0->unk174->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x10 + 6);
        arg0->unk178->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x10 + 8);
        arg0->unk17C->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x10 + 0xA);
        t += arg0->unk15B * 0x10;
        arg0->unk180->unk68 = *(u16 *) (t + 0xE);
        arg0->unk194->unk68 = 0x915;
        for (i = 0; i < 2; i++) {
            if (arg0->unk159[i] != 0) {
                u8 *q = p + 0x1B0;
                *(u32 *) ((u8 *) *(void **) (w + 0x184) + 0x68) = *(u16 *) (q + (arg0->unk15B * 0x10 + k) + 8);
                *(u32 *) ((u8 *) *(void **) (w + 0x188) + 0x68) = *(u16 *) (q + (arg0->unk15B * 0x10 + k) + 0xA);
            } else {
                if (arg0->unk101 == 2) {
                    *(u32 *) ((u8 *) *(void **) (w + 0x184) + 0x68) = *term;
                } else {
                    u8 *q2 = p + 0x1B0;
                    *(u32 *) ((u8 *) *(void **) (w + 0x184) + 0x68) = *(u16 *) (q2 + (arg0->unk15B * 0x10 + k));
                }
                {
                    u8 *q3 = p + 0x1B0;
                    *(u32 *) ((u8 *) *(void **) (w + 0x188) + 0x68) = *(u16 *) (q3 + (arg0->unk15B * 0x10 + k) + 2);
                }
            }
            w += 8;
            k += 4;
            term += 1;
        }
    } else {
        t = p + 0x1E0;
        w = (u8 *) arg0;
        term = &lbl_803851F0;
        k = 0;
        t2 = t + 2;
        t3 = t + 0xE;
        arg0->unkA8 = *(u16 *) (t + arg0->unk15B * 0x16);
        arg0->unk168->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x16);
        arg0->unk16C->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x16 + 2);
        arg0->unk170->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x16 + 4);
        arg0->unk174->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x16 + 6);
        arg0->unk178->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x16 + 8);
        arg0->unk17C->unk68 = *(u16 *) (t2 + arg0->unk15B * 0x16 + 0xA);
        arg0->unk188->unk68 = *(u16 *) (t3 + arg0->unk15B * 0x16);
        arg0->unk18C->unk68 = *(u16 *) (t3 + arg0->unk15B * 0x16 + 2);
        arg0->unk190->unk68 = *(u16 *) (t3 + arg0->unk15B * 0x16 + 4);
        arg0->unk194->unk68 = *(u16 *) (t3 + arg0->unk15B * 0x16 + 6);
        t2 = (u8 *) arg0;
        for (i = 0; i < 2; i++) {
            if (arg0->unk159[i] != 0) {
                u8 *r = p + 0x224;
                *(u32 *) ((u8 *) *(void **) (w + 0x180) + 0x68) = *(u16 *) (r + (arg0->unk15B * 0xC + k) + 8);
                *(u32 *) ((u8 *) *(void **) (t2 + 0x18C) + 0x68) = 0xFFFFFFFF;
                *(u32 *) ((u8 *) *(void **) (t2 + 0x188) + 0x68) = 0xFFFFFFFF;
            } else if (arg0->unk154 == 1) {
                u8 *r2 = p + 0x224;
                *(u32 *) ((u8 *) *(void **) (w + 0x180) + 0x68) = *(u16 *) (r2 + (arg0->unk15B * 0xC + k) + 4);
            } else {
                u8 *r3 = p + 0x224;
                *(u32 *) ((u8 *) *(void **) (w + 0x180) + 0x68) = *(u16 *) (r3 + (arg0->unk15B * 0xC + k));
            }
            w += 4;
            t2 += 8;
            k += 2;
        }
    }
    return (u32) arg0;
}
