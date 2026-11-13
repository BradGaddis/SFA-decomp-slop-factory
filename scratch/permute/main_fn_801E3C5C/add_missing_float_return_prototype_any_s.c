#include "types.h"
typedef struct { u8 pad0[8]; u32 unk08; u32 unk0C; u8 obj[256]; s32 count; s32 list[16]; } Mgr;
extern Mgr lbl_8037F0B0;
extern u8 lbl_8021B678[];
extern u32 fn_801E52E4(u32 arg0, s32 arg1);
extern void fn_801F7320(...);
extern void fn_801E0538(...);
void fn_801E3C5C(u32 arg0, s32 arg1) {
    u8* tbl = lbl_8021B678;
    Mgr* mgr = &lbl_8037F0B0;
    s32 n;
    if (arg0 != 0) {
        u32 /* add `extern f32 fn_801E52E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
 tmp = fn_801E52E4(arg0, arg1);
        mgr->unk0C = arg0;
        mgr->unk08 = tmp;
    } else { mgr->unk0C = 0; mgr->unk08 = 0; }
    if (arg1 != 0) {
        n = mgr->count;
        *(volatile s32*)((u8*)mgr + 276 + n*4) = arg1;
        if (n < 15) mgr->count = n + 1;
    }
    switch (arg1) {
    case -3: case -2: fn_801F7320(mgr->obj, tbl + 156, arg1); break;
    case (s32) 0xFF000F17: case (s32) 0xFF000F18: fn_801F7320(mgr->obj, tbl + 176, arg1); break;
    case (s32) 0xFF000408: case (s32) 0xFF00040C: case (s32) 0xFF000F1C: fn_801F7320(mgr->obj, tbl + 272, arg1); break;
    case (s32) 0xFF000F15: fn_801F7320(mgr->obj, tbl + 356, arg1); break;
    case (s32) 0xFF000C04: fn_801F7320(mgr->obj, tbl + 468, arg1); break;
    default: fn_801F7320(mgr->obj, tbl + 600, arg1); break;
    }
    fn_801E0538(mgr->obj);
}
