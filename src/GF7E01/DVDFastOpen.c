#include "types.h"

typedef struct {
    /* 0x0 */ u32 isDirAndStringOff;
    /* 0x4 */ u32 parentOrPosition;
    /* 0x8 */ u32 nextEntryOrLength;
} FSTEntry;

extern FSTEntry* FstStart_803865DC;
extern u32 MaxEntryNum_803865E4;

#define entryIsDir(i) (((FstStart_803865DC[i].isDirAndStringOff & 0xff000000) == 0) ? 0 : 1)
#define filePosition(i) (FstStart_803865DC[i].parentOrPosition)
#define fileLength(i) (FstStart_803865DC[i].nextEntryOrLength)

s32 DVDFastOpen(s32 entrynum, u8* fileInfo) {
    if (entrynum < 0 || (u32) entrynum >= MaxEntryNum_803865E4 || entryIsDir(entrynum)) {
        return 0;
    }

    *(u32*) (fileInfo + 0x30) = filePosition(entrynum);
    *(u32*) (fileInfo + 0x34) = fileLength(entrynum);
    *(u32*) (fileInfo + 0x38) = 0;
    *(u32*) (fileInfo + 0xC) = 0;

    return 1;
}
