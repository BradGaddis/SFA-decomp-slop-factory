#include <dolphin/os.h>

extern char lbl_80264128[];

void fn_8013AC14(void) {
    u32* contextAddr;
    OSContext* context;

    contextAddr = (u32*)0xC0;
    context = OSPhysicalToCached(*contextAddr);
    OSReport(lbl_80264128);
    OSDumpContext(context);
    PPCHalt();
}
