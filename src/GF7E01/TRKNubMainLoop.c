#include "types.h"

typedef struct {
    u32 type;
    u32 length;
    u32 data[2];
} MessageBuffer;

s32 TRKGetNextEvent(MessageBuffer *);
void *TRKGetBuffer(u32);
void TRKDispatchMessage(void *);
void TRKDestructEvent(MessageBuffer *);
void TRKTargetInterrupt(MessageBuffer *);
void TRKTargetSupportRequest(void);
void TRKGetInput(void);
s32 TRKTargetStopped(void);
void TRKTargetContinue(void);
__declspec(section ".data") extern u8 *gTRKInputPendingPtr;

void TRKNubMainLoop(void) {
    MessageBuffer message;
    s32 done;
    s32 input;

    done = 0;
    input = 0;
    while (!done) {
        if (TRKGetNextEvent(&message) != 0) {
            input = 0;
            switch (message.type) {
            case 0:
                break;
            case 2:
                TRKDispatchMessage(TRKGetBuffer(message.data[0]));
                break;
            case 1:
                done = 1;
                break;
            case 3:
            case 4:
                TRKTargetInterrupt(&message);
                break;
            case 5:
                TRKTargetSupportRequest();
                break;
            }
            TRKDestructEvent(&message);
        } else if (input == 0 || *gTRKInputPendingPtr != 0) {
            input = 1;
            TRKGetInput();
        } else {
            if (TRKTargetStopped() == 0) {
                TRKTargetContinue();
            }
            input = 0;
        }
    }
}
