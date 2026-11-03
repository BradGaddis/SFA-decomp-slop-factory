#include <dolphin.h>
#include <dolphin/ar.h>
#include "__ar.h"


extern ARQCallback lbl_80386774;
extern u32 lbl_80386778;
extern ARQRequest *lbl_8038676C;
extern ARQRequest *lbl_80386760;

void fn_80145B98(void) {
    if (lbl_8038676C == 0 && lbl_80386760) {
        lbl_8038676C = lbl_80386760;
        lbl_80386760 = lbl_80386760->next;
    }

    if (lbl_8038676C) {
        if (lbl_8038676C->length <= lbl_80386778) {
            if (lbl_8038676C->type == 0) {
                fn_80144064(lbl_8038676C->type, lbl_8038676C->source, lbl_8038676C->dest, lbl_8038676C->length);
            } else {
                fn_80144064(lbl_8038676C->type, lbl_8038676C->dest, lbl_8038676C->source, lbl_8038676C->length);
            }
            lbl_80386774 = lbl_8038676C->callback;
        } else if (lbl_8038676C->type == 0) {
            fn_80144064(lbl_8038676C->type, lbl_8038676C->source, lbl_8038676C->dest, lbl_80386778);
        } else {
            fn_80144064(lbl_8038676C->type, lbl_8038676C->dest, lbl_8038676C->source, lbl_80386778);
        }

        lbl_8038676C->length -= lbl_80386778;
        lbl_8038676C->source += lbl_80386778;
        lbl_8038676C->dest += lbl_80386778;
    }
}
