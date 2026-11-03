#include "types.h"

typedef struct GXData_801583D8 {
    u32 field00;        /* 0x0000 */
    u8 pad0[0x5AC - 4];
    u32 field5AC;       /* 0x05AC */
} GXData_801583D8;

extern GXData_801583D8 *__GXData;

void fn_8015A408(void);
void fn_8015AD58(void);
void fn_80158654(void);
void fn_80156FE0(void);
void fn_801576D4(void);
void fn_8015709C(void);
void fn_801584A8(void);

void fn_801583D8(u32 arg0, u32 arg1, u16 arg2) {
    u32 flags;

    flags = __GXData->field5AC;
    if (flags != 0) {
        if (flags & 1) {
            fn_8015A408();
        }
        if (flags & 2) {
            fn_8015AD58();
        }
        if (flags & 4) {
            fn_80158654();
        }
        if (flags & 8) {
            fn_80156FE0();
        }
        if (flags & 0x10) {
            fn_801576D4();
        }
        if (flags & 0x18) {
            fn_8015709C();
        }
        __GXData->field5AC = 0;
    }
    if (__GXData->field00 == 0) {
        fn_801584A8();
    }
    *(u8 *)0xCC008000 = (u8) (arg1 | arg0);
    *(u16 *)0xCC008000 = arg2;
}
