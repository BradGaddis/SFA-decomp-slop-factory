#include "types.h"

typedef struct Node {
    u8  pad00[4];
    u8  f4;
    u8  pad05[3];
    u16 f8;
    u8  pad0A[0xE];
    struct Node *next;
    u8  pad1C[0x64];
    u8  f80[0xE8];
    u16 f168;
    u8  pad16A[0x8];
    u8  f172;
    u8  pad173[5];
    u32 f178;
} Node;

typedef struct Mgr {
    u8 pad[0x184];
    Node *head;
} Mgr;

extern "C" Mgr lbl_802A2B60;
extern "C" __declspec(section ".sdata2") f32 lbl_80386FDC;
extern "C" u8 lbl_80223B40[];

extern "C" void fn_8015E8A8(f32 *, u32, u8 *);
extern "C" f32 fn_8015ECE4(f32 *);

extern "C" s32 fn_80022BF0(u32 a0, u32 a1, f32 dist) {
    u8 sp_frame[0x10] __attribute__((aligned(16)));
    Node *n;
    Node *best;
    f32 min;
    s32 cnt;

    n = lbl_802A2B60.head;
    best = 0;
    min = lbl_80386FDC + dist;
    if (n == 0) {
        return -1;
    }
    cnt = n->f8;
    while (cnt-- > 0) {
        n = n->next;
        if (n == 0) {
            break;
        }
        if (n->f4 != 9) {
            continue;
        }
        fn_8015E8A8((f32 *)sp_frame, a0, n->f80);
        f32 d = fn_8015ECE4((f32 *)sp_frame);
        if (min > d) {
            min = d;
            best = n;
        }
    }
    if (best == 0) {
        return -1;
    }
    if (best->f168 >= 0x1E) {
        return -1;
    }
    best->f178 = a1;
    best->f172 = 2;
    return lbl_80223B40[best->f168 * 0xE];
}
