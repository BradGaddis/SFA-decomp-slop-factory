/* dvdfs.c: shipped SDK source, reproduced as the retail object fn_8013C994.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define cbForSeekSync fn_8013CA40
#define DVDSeekAbsAsyncPrio fn_8013E7EC
#define OSSleepThread fn_80136C44
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include "__dvd.h"

#define DVDSeekPrio fn_8013C994
extern void cbForSeekSync(s32 result, DVDCommandBlock* block);
#include <dolphin.h>
#include <dolphin/dvd.h>
#include "__dvd.h"

s32 DVDSeekPrio(DVDFileInfo* fileInfo, s32 offset, s32 prio) {
    int result;
    DVDCommandBlock* block;
    s32 state;
    BOOL enabled;
    s32 retVal;

    ASSERTMSGLINE(955, fileInfo, "DVDSeek(): null pointer is specified to file info address  ");
    ASSERTMSGLINE(959, !(offset & 3), "DVDSeek(): offset must be multiple of 4 byte  ");
    ASSERTMSGLINE(963, (offset >= 0) && ((u32) offset <= (u32) fileInfo->length), "DVDSeek(): offset is out of the file  ");

    block = &fileInfo->cb;
    result = DVDSeekAbsAsyncPrio(block, (u32)(char*)fileInfo->startAddr + offset, cbForSeekSync, prio);
    if (!result) {
        return -1;
    }
    enabled = OSDisableInterrupts();

    while (1) {
        state = ((volatile DVDCommandBlock*)block)->state;
        if (state == 0) {
            retVal = 0;
            break;
        } else if (state == -1) {
            retVal = -1;
            break;
        } else if (state == 10) {
            retVal = -3;
            break;
        }
        OSSleepThread(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return retVal;
}
