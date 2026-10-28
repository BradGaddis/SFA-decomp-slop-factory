#include <dolphin.h>

extern DVDBB2 *bb2_80386654;
extern DVDDiskID *idTmp_80386658;
extern s32 lbl_80386650;
extern s32 fn_8013E8B8(DVDCommandBlock *, void *, u32, u32, void *);

#define status lbl_80386650
#define bb2 bb2_80386654
#define idTmp idTmp_80386658
#define DVDReadAbsAsyncForBS fn_8013E8B8

void cb_8013F8D8(s32 result, DVDCommandBlock *block) {
    if (result > 0) {
        switch (status) {
        case 0:
            status = 1;
            DVDReadAbsAsyncForBS(block, bb2, 0x20, 0x420, cb_8013F8D8);
            return;
        case 1:
            status = 2;
            DVDReadAbsAsyncForBS(block, bb2->FSTAddress, (bb2->FSTLength + 0x1F) & 0xFFFFFFE0, bb2->FSTPosition, cb_8013F8D8);
        default:
            return;
        }
    }

    if (result == -1) {
        return;
    } else if (result == -4) {
        status = 0;
        DVDReset();
        DVDReadDiskID(block, idTmp, cb_8013F8D8);
    }
}
