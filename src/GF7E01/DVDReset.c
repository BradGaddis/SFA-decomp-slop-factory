#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"

void DVDReset(void);
extern int ResetRequired_80386630;
extern volatile u32 ResumeFromHere_80386620;

void DVDReset(void) {
    DVDLowReset();
    __DIRegs[0] = 0x2A;
    __DIRegs[1] = __DIRegs[1];
    ResetRequired_80386630 = 0;
    ResumeFromHere_80386620 = 0;
}
