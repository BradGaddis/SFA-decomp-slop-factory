#include <dolphin/dvd.h>
#include <dolphin/os.h>

extern char lbl_8026423C[];
extern char lbl_803857E8[8];
extern OSThreadQueue __DVDThreadQueue;

/* OSPanic() */
void fn_8012FE48(const char* file, int line, const char* msg, ...);
/* DVDReadAbsAsyncPrio() */
int fn_8013E710(DVDCommandBlock* block, void* addr, s32 length, s32 offset,
                DVDCBCallback callback, s32 prio);
/* cbForReadSync() */
void fn_8013C8A8(s32 result, DVDCommandBlock* block);
/* OSWakeupThread() */
void fn_80136C44(OSThreadQueue* queue);

int fn_8013C790(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio) {
    BOOL enabled;
    DVDCommandBlock* block;
    s32 state;
    s32 retVal;
    int result;

    if (!(0 <= offset && offset <= fileInfo->length)) {
        fn_8012FE48(lbl_803857E8, 820, lbl_8026423C);
    }

    if (!(0 <= offset + length &&
          offset + length < fileInfo->length + DVD_MIN_TRANSFER_SIZE)) {
        fn_8012FE48(lbl_803857E8, 826, lbl_8026423C);
    }

    block = &fileInfo->cb;
    result = fn_8013E710(block, addr, length, fileInfo->startAddr + offset, fn_8013C8A8, prio);
    if (result == 0) {
        return -1;
    }

    enabled = OSDisableInterrupts();

    while (1) {
        state = ((volatile DVDCommandBlock*)block)->state;
        if (state == 0) {
            retVal = (s32)block->transferredSize;
            break;
        } else if (state == -1) {
            retVal = -1;
            break;
        } else if (state == 10) {
            retVal = -3;
            break;
        }
        fn_80136C44(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return retVal;
}
