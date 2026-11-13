#include "types.h"

typedef struct {
    void* next;
    void* prev;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void* addr;
    u32 currTransferSize;
    u32 transferredSize;
    void* id;
    void* callback;
    void* userData;
} DVDCommandBlock;

extern s32 fn_8013E710(void *, void *, s32, s32, s32, s32);
extern s32 DVDCheckDisk(void);
extern s32 DVDGetCommandBlockStatus(void *);
extern void fn_80134818(s32);

void fn_80130638(void* addr, s32 length, s32 offset) {
    DVDCommandBlock block;

    fn_8013E710(&block, addr, length, offset, 0, 0);
    while (DVDGetCommandBlockStatus(&block) != 0) {
        if (DVDCheckDisk() == 0) {
            fn_80134818(0);
        }
    }
}
