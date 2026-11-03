#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"
#include "__os.h"

extern OSAlarm lbl_802DE640;
extern OSAlarm AlarmForTimeout_802DE618;

int fn_8013C2A4(const OSAlarm* alarm) {
	if (alarm == &lbl_802DE640) {
        return 1;
    }
    if (alarm == &AlarmForTimeout_802DE618) {
        return 1;
    }

    return 0;
}
