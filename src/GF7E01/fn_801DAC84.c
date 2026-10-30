#include "types.h"

typedef struct {
    /* 0x294 */ s32 base;
    /* 0x298 */ s32 spanA;
    /* 0x29C */ s32 spanB;
} Obj;

s32 fn_801DAC84(u8* objPtr, s32 value) {
    Obj* obj = (Obj*) (objPtr + 0x294);
    s32 limitA = obj->base + obj->spanA;
    s32 limitB = obj->base + obj->spanB;

    if (value < limitA) {
        return limitA;
    }
    if (value < limitB) {
        return limitB;
    }
    return 0x7FFFFFFF;
}
