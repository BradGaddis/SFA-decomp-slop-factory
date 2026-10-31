#include <dolphin/dvd.h>
#include <dolphin/os.h>

extern char lbl_80264208[];
extern char lbl_803857E8[8];

/* OSPanic() */
void fn_8012FE48(const char* file, int line, const char* msg, ...);
/* DVDReadAbsAsyncPrio() */
int fn_8013E710(DVDCommandBlock* block, void* addr, s32 length, s32 offset,
                DVDCBCallback callback, s32 prio);
/* cbForReadAsync() */
void fn_8013C760(s32 result, DVDCommandBlock* block);

BOOL DVDReadAsyncPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset,
                 DVDCallback callback, s32 prio) {
    if (!(0 <= offset && offset <= fileInfo->length)) {
        fn_8012FE48(lbl_803857E8, 750, lbl_80264208);
    }

    if (!(0 <= offset + length &&
          offset + length < fileInfo->length + DVD_MIN_TRANSFER_SIZE)) {
        fn_8012FE48(lbl_803857E8, 756, lbl_80264208);
    }

    fileInfo->callback = callback;
    fn_8013E710(&fileInfo->cb, addr, length, fileInfo->startAddr + offset, fn_8013C760, prio);
    return TRUE;
}
