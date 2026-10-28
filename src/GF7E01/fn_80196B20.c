#include "types.h"

__declspec(section ".data") extern u8 lbl_80336728[];
typedef struct { u8 pad[8]; u32 val; } E;
E *fn_80196B20(s32 idx, u32 val) {
    E *p = (E *)(lbl_80336728 + idx * 0x120);
    p->val = val;
    return p;
}
