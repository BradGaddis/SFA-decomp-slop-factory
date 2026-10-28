#include "types.h"

extern u8 lbl_802DE640[];
extern u8 AlarmForTimeout_802DE618[];

BOOL fn_8013C2A4(void *arg0) {
    if (arg0 == lbl_802DE640) {
        return TRUE;
    }
    if (arg0 == AlarmForTimeout_802DE618) {
        return TRUE;
    }
    return FALSE;
}
