#include <dolphin.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "os/__os.h"
#include "__dvd.h"

extern int lbl_8038660C;
extern DVDCommandBlock DummyCommandBlock_802DE6C0;
extern void (*lbl_80386640)(DVDCommandBlock*);
void fn_8013E0B8(u32 intType);
extern DVDCommandChecker lbl_803857F8;
extern DVDCommandBlock *executing_803865F8;
void stateBusy_8013DD78(DVDCommandBlock* block);
void stateReady_8013DA90();

void stateBusy_8013DD78(DVDCommandBlock* block) {
    DVDCommandBlock* finished;
    lbl_80386640 = stateBusy_8013DD78;

    switch(block->command) {
    case DVD_COMMAND_READID:
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize = 0x20;
        fn_8013BD5C(block->addr, fn_8013E0B8);
        return;
    case DVD_COMMAND_READ:
    case DVD_COMMAND_BSREAD:
        if (block->length == 0) {
            finished = executing_803865F8;
            executing_803865F8 = &DummyCommandBlock_802DE6C0;
            finished->state = 0;

            if (finished->callback != 0) {
                (*finished->callback)(0, finished);
            }

            stateReady_8013DA90();
        } else {
            __DIRegs[1] = __DIRegs[1];
            block->currTransferSize = (block->length - block->transferredSize > 0x80000) ? 0x80000 : (block->length - block->transferredSize);
            fn_8013BA04((char*)block->addr + block->transferredSize, block->currTransferSize, block->offset + block->transferredSize, fn_8013E0B8);
        }
        return;
    case DVD_COMMAND_SEEK:
        __DIRegs[1] = __DIRegs[1];
        fn_8013BC9C(block->offset, fn_8013E0B8);
        return;
    case DVD_COMMAND_CHANGE_DISK:
        DVDLowStopMotor(fn_8013E0B8);
        return;
    case DVD_COMMAND_BS_CHANGE_DISK:
        DVDLowStopMotor(fn_8013E0B8);
        return;
    case DVD_COMMAND_INITSTREAM:
        __DIRegs[1] = __DIRegs[1];
        if (lbl_8038660C != 0) {
            executing_803865F8->currTransferSize = 0;
            fn_8013C04C(0, fn_8013E0B8);
            return;
        }
        executing_803865F8->currTransferSize = 1;
        fn_8013BFB4(0, block->length, block->offset, fn_8013E0B8);
        return;
    case DVD_COMMAND_CANCELSTREAM:
        __DIRegs[1] = __DIRegs[1];
        fn_8013BFB4(0x10000, 0U, 0U, fn_8013E0B8);
        return;
    case DVD_COMMAND_STOP_STREAM_AT_END:
        __DIRegs[1] = __DIRegs[1];
        lbl_8038660C = 1;
        fn_8013BFB4(0, 0U, 0U, fn_8013E0B8);
        return;
    case DVD_COMMAND_REQUEST_AUDIO_ERROR:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C04C(0, fn_8013E0B8);
        return;
    case DVD_COMMAND_REQUEST_PLAY_ADDR:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C04C(0x10000, fn_8013E0B8);
        return;
    case DVD_COMMAND_REQUEST_START_ADDR:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C04C(0x20000, fn_8013E0B8);
        return;
    case DVD_COMMAND_REQUEST_LENGTH:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C04C(0x30000, fn_8013E0B8);
        return;
    case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
        __DIRegs[1] = __DIRegs[1];
        fn_8013C0D8(block->offset, block->length, fn_8013E0B8);
        return;
    case DVD_COMMAND_INQUIRY:
        __DIRegs[1] = __DIRegs[1];
        block->currTransferSize = 0x20;
        fn_8013BF18(block->addr, fn_8013E0B8);
        return;
    case DVD_COMMAND_UNK_16:
        __DIRegs[1] = __DIRegs[1];
        DVDLowStopMotor(fn_8013E0B8);
        return;
    default:
        lbl_803857F8(block, fn_8013E0B8);
        return;
    }
}
