#include <dolphin.h>
#include <dolphin/pad.h>
#include <dolphin/si.h>
#include "__si.h"

extern u32 lbl_8038583C;
extern u32 lbl_803866CC;
extern u32 lbl_80385840;
typedef void(*SPECCallback)(s32, PADStatus*, u32*);

void fn_80142BD8(const u32* commandArray) {
    BOOL enabled;
    int chan;
    u32 command;
    BOOL commit;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    commit = FALSE;

    for (chan = 0; chan < SI_MAX_CHAN; chan++, commandArray++) {
        chanBit = PAD_CHAN0_BIT >> chan;
        if ((lbl_803866CC & chanBit) && !(SIGetType(chan) & 0x20000000)) {
            command = *commandArray;
            ASSERTMSGLINE(0x4B5, !(command & 0xFFFFFFFC), "fn_80142BD8(): invalid command");
            if (lbl_80385840 < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD)
                command = PAD_MOTOR_STOP;
            if (__gUnknown800030E3 & 0x20)
                command = PAD_MOTOR_STOP;
            fn_8013A024(chan, (0x40 << 16) | lbl_8038583C | (command & (0x00000001 | 0x00000002)));
            commit = TRUE;
        }
    }

    if (commit)
        fn_8013A038();

    OSRestoreInterrupts(enabled);
}
