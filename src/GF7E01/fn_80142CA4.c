#include <dolphin.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>
#include "__si.h"

extern u32 lbl_8038583C;
extern u32 lbl_803866CC;
extern u32 lbl_80385840;
typedef void(*SPECCallback)(s32, PADStatus*, u32*);

void fn_80142CA4(s32 chan, u32 command) {
    BOOL enabled;
    u32 chanBit;

    ASSERTMSGLINE(1244, !(command & 0xFFFFFFFC), "fn_80142CA4(): invalid command");

    enabled = OSDisableInterrupts();
    chanBit = PAD_CHAN0_BIT >> chan;
    if ((lbl_803866CC & chanBit) && !(SIGetType(chan) & SI_GC_NOMOTOR)) {
        if (lbl_80385840 < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD)
            command = PAD_MOTOR_STOP;
        if (__gUnknown800030E3 & 0x20)
            command = PAD_MOTOR_STOP;
        fn_8013A024(chan, (0x40 << 16) | lbl_8038583C | (command & (0x00000001 | 0x00000002)));
        fn_8013A038();
    }

    OSRestoreInterrupts(enabled);
}
