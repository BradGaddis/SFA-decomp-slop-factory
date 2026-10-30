#include "types.h"

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
    void *f10;
    void *f14;
    void *f18;
    void *f1C;
} VT;

extern VT *lbl_80386140;
extern u8 lbl_20_text_3478[];
extern u8 lbl_20_text_349C[];
extern void fn_20_1088();
extern void fn_20_1C34();
extern void fn_20_1014();
extern void fn_20_5B64();
extern void fn_20_3538();

void fn_20_34BC(void) {
    lbl_80386140->f0 = lbl_20_text_3478;
    lbl_80386140->f4 = lbl_20_text_349C;
    lbl_80386140->fC = fn_20_1088;
    lbl_80386140->f10 = fn_20_1C34;
    lbl_80386140->f14 = fn_20_1014;
    lbl_80386140->f18 = fn_20_5B64;
    lbl_80386140->f1C = fn_20_3538;
}
