#include <dolphin.h>
#include <dolphin/os.h>

#define OSInitStopwatch fn_80135B44
#define OSStartStopwatch fn_80135B70
#define OSCheckStopwatch fn_80135BAC
#include <dolphin.h>
#include <dolphin/os.h>

void OSInitStopwatch(OSStopwatch* sw, char* name) {
    sw->name = name;
    sw->total = 0;
    sw->hits = 0;
    sw->min = 0x00000000FFFFFFFF;
    sw->max = 0;
}

void OSStartStopwatch(OSStopwatch* sw) {
    sw->running = TRUE;
    sw->last = OSGetTime();
}



OSTime OSCheckStopwatch(OSStopwatch* sw) {
    OSTime currTotal;

    currTotal = sw->total;
    if (sw->running) {
        currTotal += OSGetTime() - sw->last;
    }
    return currTotal;
}




