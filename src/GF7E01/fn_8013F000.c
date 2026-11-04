/* dvd.c: shipped SDK source, reproduced as the retail object fn_8013F000.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define cbForCancelSync fn_8013F0AC
#define OSSleepThread fn_80136C44
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include "__dvd.h"

#define DVDCancel fn_8013F000
int DVDCancelAsync(DVDCommandBlock* block, DVDCBCallback callback);
void DVDReset(void);
void stateBusy(DVDCommandBlock* block);
void stateCoverClosed();
void stateError(u32 error);
void stateMotorStopped();
void stateReady();
extern void cbForCancelSync(s32 result, DVDCommandBlock* block);
#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"

s32 DVDCancel(volatile DVDCommandBlock* block) {
    int result;
    s32 state;
    u32 command;
    BOOL enabled;

    result = DVDCancelAsync((void*)block, cbForCancelSync);
    if (result == 0) {
        return -1;
    }

    enabled = OSDisableInterrupts();
    while (1) {
        state = block->state;
        if (state == DVD_STATE_END || state == DVD_STATE_FATAL_ERROR || state == DVD_STATE_CANCELED) {
            break;
        }

        if (state == DVD_STATE_COVER_CLOSED) {
            command = block->command;
            if ((command == DVD_COMMAND_BSREAD) || (command == DVD_COMMAND_READID) || (command == DVD_COMMAND_AUDIO_BUFFER_CONFIG) || (command == DVD_COMMAND_BS_CHANGE_DISK)) {
                break;
            }
        }
        OSSleepThread(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return 0;
}
