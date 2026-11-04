#include "types.h"
typedef struct Unk { u8 pad[0x920]; s32 f920; } Unk;
extern s32 lbl_8021A6D0[];
void fn_801D9D84(Unk *p, s32 *__restrict a, s32 *__restrict b) {
    s32 i = p->f920;
    if (i == 0) { *a = 0; *b = 0x7512; return; }
    *a = 1000; *b = lbl_8021A6D0[i];
}
