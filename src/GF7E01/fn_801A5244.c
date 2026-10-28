#include "types.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC90];
    s32 unkCA0;
} Blk;

void fn_80136E34(void *, u32);
void fn_8013684C(void *);
void fn_801AB464(void *);

__declspec(section ".data") extern Blk lbl_80350F48;
__declspec(section ".data") extern M2C_UNK lbl_80217B10;
__declspec(section ".data") extern u32 lbl_802971C0[];

void fn_801A5244(void) {
    s32 i;
    Blk *b = &lbl_80350F48;

    if (b->unkCA0 == 1) {
        return;
    }
    b->unkC = 1;
    fn_80136E34(&b->unkC + 7, lbl_802971C0[0]);
    for (i = 0; i < 0x0BEBC200; i++) {
        fn_8013684C(&b->unkC + 7);
        if (b->unkC == 0) {
            break;
        }
    }
    if (i == 0x0BEBC200) {
        fn_801AB464(&lbl_80217B10);
    }
    fn_80136E34(&b->unkC + 7, lbl_802971C0[5]);
}
