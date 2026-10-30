#include "types.h"

extern u8 lbl_80333EE8[];

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u32 index;
} Handle;

void fn_80192BF0(Handle* handle, u32 value) {
    u8* entry = lbl_80333EE8 + handle->index * 0x68;

    *(u32*) (entry + 0x8) = value;
    *(u32*) (entry + 0x4) |= 0x10000000;
}
