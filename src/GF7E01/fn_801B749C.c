#include "types.h"

typedef struct {
    u8 pad[0x188];
    s32 f188;
} Obj;

typedef struct {
    u8 pad[0x190];
    s32 f190[1];
} Obj2;

extern u32 lbl_8036AAA0;
extern u8 lbl_8036AAAC[];
extern u32 fn_801B4FC4(u32, u32);
extern void fn_801BE2E4(void);
extern void fn_801B7580(void);

u32 fn_801B749C(Obj *o, s32 idx, s32 fn) {
    u8 *tbl;
    Obj *p;
    s32 i;
    s32 count;
    s32 v;

    if (idx == 8 && fn == 0) {
        fn = (s32) fn_801B7580;
    }
    if (o == 0) {
        count = M2C_FIELD(lbl_8036AAAC, s32 *, 0x54);
        p = M2C_FIELD(lbl_8036AAAC, Obj **, 0x58);
        for (i = 0; i < count; i++) {
            if (p->f188 == 2) {
                ((Obj2 *) p)->f190[idx] = fn;
            }
            p = (Obj *) ((u8 *) p + 0x1380);
        }
        tbl = lbl_8036AAAC;
    } else {
        lbl_8036AAA0 = (u32) o;
        if (o == 0) {
            v = -1;
        } else if (o->f188 != 2) {
            v = -1;
        } else {
            v = 0;
        }
        if (v != 0) {
            return fn_801B4FC4(0, 0xFF030202);
        }
        tbl = (u8 *) o + 0x190;
    }
    ((s32 *) tbl)[idx] = fn;
    fn_801BE2E4();
    return 0;
}
