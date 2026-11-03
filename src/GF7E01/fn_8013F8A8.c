#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"

extern void (*lbl_80386648)();

void fn_8013F8A8(void) {
    if (lbl_80386648) {
        lbl_80386648();
    }
}
