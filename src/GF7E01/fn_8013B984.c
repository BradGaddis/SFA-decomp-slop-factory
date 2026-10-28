#include <dolphin.h>

typedef struct {
    s32 command;
    void *address;
    u32 length;
    u32 offset;
    DVDLowCallback callback;
} DVDCommand;

extern DVDCommand CommandList_802DE5B0[3];
extern u32 WorkAroundSeekLocation_803865B8;
extern u32 NextCommandNumber_803865D4;
extern BOOL fn_8013BC9C(u32, DVDLowCallback);

#define CommandList CommandList_802DE5B0
#define WorkAroundSeekLocation WorkAroundSeekLocation_803865B8
#define NextCommandNumber NextCommandNumber_803865D4
#define DVDLowSeek fn_8013BC9C

void fn_8013B984(void *addr, u32 length, u32 offset, DVDLowCallback callback) {
    u32 newOffset;
    DVDCommand *list = CommandList;

    if ((offset & ~0x7FFF) == 0) {
        newOffset = 0;
    } else {
        newOffset = (offset & ~0x7FFF) + WorkAroundSeekLocation;
    }

    list[0].command = 2;
    list[0].offset = newOffset;
    list[0].callback = callback;
    list[1].command = 1;
    list[1].address = addr;
    list[1].length = length;
    list[1].offset = offset;
    list[1].callback = callback;
    list[2].command = -1;
    NextCommandNumber = 0;
    DVDLowSeek(newOffset, callback);
}
