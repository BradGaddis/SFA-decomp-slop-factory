#include "types.h"

extern void DVDReset(void);
extern void DCInvalidateRange(void *, u32);
extern void stateCoverClosed_CMD(u32);
extern u32 executing_803865F8;
extern u32 lbl_80386640;
__declspec(section ".data") extern u8 lbl_802DE6A0;

void AlarmHandler_8013D7D0(void) {
    DVDReset();
    DCInvalidateRange(&lbl_802DE6A0, 0x20);
    lbl_80386640 = (u32)stateCoverClosed_CMD;
    stateCoverClosed_CMD(executing_803865F8);
}
