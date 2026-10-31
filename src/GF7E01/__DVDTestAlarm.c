#include "types.h"

__declspec(section ".data") extern u8 lbl_802DE6F0;
extern s32 fn_8013C2A4(void *);

s32 __DVDTestAlarm(void *p) {
    if (p == (void *)&lbl_802DE6F0) {
        return 1;
    }
    return fn_8013C2A4(p);
}
