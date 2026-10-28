#include "types.h"

extern s32 BootInfo_803865D8;
extern u8 *FstStart_803865DC;
extern void *FstStringStart_803865E0;
extern s32 MaxEntryNum_803865E4;

void __DVDFSInit(void) {
    BootInfo_803865D8 = 0x80000000;
    FstStart_803865DC = *(void **)0x80000038;
    if ((void *) FstStart_803865DC != NULL) {
        MaxEntryNum_803865E4 = M2C_FIELD(FstStart_803865DC, s32 *, 8);
        FstStringStart_803865E0 = FstStart_803865DC + (MaxEntryNum_803865E4 * 0xC);
    }
}
