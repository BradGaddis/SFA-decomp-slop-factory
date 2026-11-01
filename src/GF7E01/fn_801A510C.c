#include "types.h"

typedef struct { u8 p0[0x18]; s32 f24; u8 p1[0xC90-0x1C]; s32 fC90; s32 fC94; } G;
extern __declspec(section ".data") G lbl_80350F48;
void fn_80140570(void);
void fn_801AAC74(void);
void fn_801A510C(void) {
    G *p = &lbl_80350F48;
    while (p->fC94 == 1) {
        fn_80140570();
        p->f24 = p->f24 + 1;
        fn_801AAC74();
    }
    p->fC90 = 1;
}
