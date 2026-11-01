/* dvd.c: shipped SDK source, reproduced as the retail object DVDInit.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include "__dvd.h"

#define DVDInit DVDInit
extern int DVDInitialized;
extern const char* __DVDVersion;
extern u32 MotorState;
extern OSBootInfo* bootInfo;
extern DVDDiskID* IDShouldBe;
extern BOOL FirstTimeInBootrom;
#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"

void DVDInit(void) {
    if (!DVDInitialized) {
        OSRegisterVersion(__DVDVersion);
        DVDInitialized = TRUE;

        __DVDFSInit();
        __DVDClearWaitingQueue();
        __DVDInitWA();

        MotorState = 0;
        bootInfo = (void*)OSPhysicalToCached(0);
        IDShouldBe = &bootInfo->DVDDiskID;

        __OSSetInterruptHandler(0x15, __DVDInterruptHandler);
        __OSUnmaskInterrupts(0x400);
        OSInitThreadQueue(&__DVDThreadQueue);
        __DIRegs[0] = 0x2A;
        __DIRegs[1] = 0;

        if (bootInfo->magic == 0xE5207C22) {
            OSReport("load fst\n");
            __fstLoad();
        } else if (bootInfo->magic == 0x0D15EA5E) {

        } else {
            FirstTimeInBootrom = TRUE;
        }
    }
}
