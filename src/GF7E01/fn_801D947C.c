#include "types.h"

extern u32 lbl_8036C3E8[];
extern s32 fn_801CEA44(u8* o);
extern u32 fn_801CEB3C(s32 a, s32 b);

typedef struct Obj {
    u8 pad[0xA04];
    u32 tbl[1];
} Obj;

u32 fn_801D947C(u8* arg0, s32 arg1, u32* arg2)
{
    Obj* o;

    if (arg0 == NULL) {
        *arg2 = lbl_8036C3E8[arg1];
    } else if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0, -0xFFFEED);
    } else {
        o = (Obj*)arg0;
        *arg2 = o->tbl[arg1];
    }
    return 0;
}
