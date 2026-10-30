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
extern u8 lbl_21_text_3490[];
extern u8 lbl_21_text_34B4[];
extern void fn_21_1088();
extern void fn_21_1C28();
extern void fn_21_1014();
extern void fn_21_5B7C();
extern void fn_21_3550();

void fn_21_34D4(void) {
    lbl_80386140->f0 = lbl_21_text_3490;
    lbl_80386140->f4 = lbl_21_text_34B4;
    lbl_80386140->fC = fn_21_1088;
    lbl_80386140->f10 = fn_21_1C28;
    lbl_80386140->f14 = fn_21_1014;
    lbl_80386140->f18 = fn_21_5B7C;
    lbl_80386140->f1C = fn_21_3550;
}
