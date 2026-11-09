#include "types.h"

/* Map lookup on the handle at a1+0x18 (fn_8_3B174 fills the out slot with the
 * found node, or the sentinel at a1+0x1C).  When the node's entry has f04 == 2
 * the three request fields are latched and the entry's signed byte count is
 * validated against the latched limit before dispatching through vtable slot
 * 0xB0: fn_801F75F0 is the variadic format handler (retail clears CR1 before
 * each call), so it must be declared (const char *, ...).
 */

typedef struct Entry {
    void *f00;
    s32 f04;
    s32 f08;
} Entry;

typedef struct Node {
    u8 pad_00[0x1C];
    Entry *f1C;
} Node;

typedef struct Obj {
    u8 **vt;
    u8 pad_04[0x28];
    s32 f2C;
    s32 f30;
    s32 f34;
} Obj;

typedef s32 (*VFn)(void *, Obj *, s32, Entry *);

extern "C" void fn_8_3B174(Node **out, void *map, void *key);
extern "C" s32 fn_8_7634(void *out, void *v);
extern "C" void fn_801F75F0(const char *fmt, ...);
extern "C" u8 lbl_8_rodata_65C[];
extern "C" u8 lbl_8_rodata_6C0[];

extern "C" s32 fn_8_3034C(void *a0, Obj *a1, s32 a2, void *a3, s32 a4, s32 a5)
{
    Node *e;
    Node *ee;
    Entry *ep;
    s32 n;
    s32 m;

    fn_8_3B174(&e, (u8 *)a1 + 0x18, a3);
    ee = e;
    if (e != (Node *)((u8 *)a1 + 0x1C) && (ep = e->f1C)->f04 == 2) {
        a1->f2C = a2;
        a1->f30 = a4;
        a1->f34 = a5;
        m = a1->f30;
        n = ep->f08;
        if (n < 0) {
            if (m < -n) {
                fn_801F75F0((const char *)lbl_8_rodata_65C, ep->f00);
            }
        } else if (n != m) {
            fn_801F75F0((const char *)lbl_8_rodata_6C0, ep->f00);
        }
        return ((VFn)(*(void **)((u8 *)a1->vt + 0xB0)))(a0, a1, 2, ee->f1C);
    }
    return fn_8_7634(a0, 0);
}
