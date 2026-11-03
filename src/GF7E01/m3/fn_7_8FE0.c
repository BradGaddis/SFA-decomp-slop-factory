#include "types.h"

typedef struct Obj {
    u8  pad000[0x40];
    u32 res40;
    u8  pad044[0x64];
    u8  flagA8;
    u8  pad0A9[0x157];
    u32 res200;
    u32 res204;
    u32 res208;
    u8  pad20C[0xC4];
    u32 res2D0;
    u32 res2D4;
    u32 res2D8;
} Obj;

void fn_8018D130(void);
void fn_800A7204(void);
void fn_8017AEF8(u32);
void fn_8017B3E8(u32);
void fn_80160030(void*);
void fn_8_4E5C(void*);
void fn_7_8FE0(Obj* o) {
    s32 i;

    fn_8018D130();
    fn_800A7204();
    i = 0;
    if (o->res2D0 != 0) {
        fn_8_4E5C((void*)o->res2D0);
        fn_80160030((void*)o->res2D8);
        o->res2D0 = i;
    }
    o->flagA8 = 0;
    for (i = 0; i < 5; i++) {
        fn_8017AEF8(0x10100020 + i);
    }
    fn_8017B3E8(0xFA);
    if (o->res40 != 0) {
        fn_80160030((void*)o->res40);
        o->res40 = 0;
    }
    if (o->res200 != 0) {
        fn_80160030((void*)o->res200);
        o->res200 = 0;
    }
    if (o->res208 != 0) {
        fn_80160030((void*)o->res208);
        o->res208 = 0;
    }
    if (o->res204 != 0) {
        fn_80160030((void*)o->res204);
        o->res204 = 0;
    }
}
