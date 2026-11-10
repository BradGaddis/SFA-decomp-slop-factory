#include "types.h"

typedef struct {
    u8 pad[4];
    u32 count;
    u32 unk8;
    u32 unkC;
} Node;

typedef struct {
    Node *head;
    u8 *begin;
    u8 *end;
    u32 count;
    u32 unk10;
} List;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 id;
} Entry;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 unkC;
    f32 unk10;
    u32 id;
} Entry2;

extern List lbl_80260458;
extern u32 lbl_8038645C;
extern const f32 lbl_8038A910;

u32 fn_801273AC(void) {
    return lbl_8038645C;
}
u32 fn_801273B4(f32 *arg0, f32 *arg1, f32 *arg2, u32 arg3) {
    Entry2 *p;
    s32 n;
    s32 i;

    n = lbl_80260458.unk10;
    if (n <= 0) {
        return 0;
    }
    p = (Entry2 *)lbl_80260458.end;
    for (i = 0; i < n; i++) {
        if (p->id == arg3) {
            arg0[0] = p->x;
            arg0[1] = p->y;
            arg0[2] = p->z;
            *arg1 = p->unkC;
            if (*arg1 < lbl_8038A910) {
                *arg1 = -*arg1;
            }
            *arg2 = p->unk10;
            return 1;
        }
        p++;
    }
    return 0;
}
u32 fn_80127440(f32 *arg0, u32 arg1) {
    Entry *p;
    s32 n;
    s32 i;

    n = lbl_80260458.count;
    if (n <= 0) {
        return 0;
    }
    p = (Entry *)lbl_80260458.begin;
    for (i = 0; i < n; i++) {
        if (p->id == arg1) {
            arg0[0] = p->x;
            arg0[1] = p->y;
            arg0[2] = p->z;
            return 1;
        }
        p++;
    }
    return 0;
}
