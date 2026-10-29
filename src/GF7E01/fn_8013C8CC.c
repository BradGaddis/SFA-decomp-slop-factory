#include <dolphin/dvd.h>
#include <dolphin/os.h>

extern char lbl_8026426C[];
extern char lbl_803857E8[8];

/* OSPanic() */
void fn_8012FE48(const char* file, int line, const char* msg, ...);
/* DVDSeekAbsAsyncPrio() */
int fn_8013E7EC(DVDCommandBlock* block, s32 offset, DVDCBCallback callback, s32 prio);
/* cbForSeekAsync() */
void fn_8013C964(s32 result, DVDCommandBlock* block);

BOOL fn_8013C8CC(DVDFileInfo* fileInfo, s32 offset, DVDCallback callback, s32 prio) {
    if (!(0 <= offset && offset <= fileInfo->length)) {
        fn_8012FE48(lbl_803857E8, 907, lbl_8026426C);
    }

    fileInfo->callback = callback;
    fn_8013E7EC(&fileInfo->cb, fileInfo->startAddr + offset, fn_8013C964, prio);
    return TRUE;
}
