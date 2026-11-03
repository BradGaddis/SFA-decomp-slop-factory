#include <string.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include "__gx.h"

extern u32 lbl_803868B0;
extern u32 lbl_803868A0;
extern OSTime lbl_803868A8;

 int fn_801553C0(BOOL final) {
    u32 reg;
    u32 peCountNew;
    OSTime timeNew;

    if (!final) {
        if (!lbl_803868B0) {
            lbl_803868A0 = __GXReadMEMCounterU32(0x28, 0x27);
            lbl_803868A8 = OSGetTime();
            lbl_803868B0 = 1;
            return 0;
        }

        timeNew = OSGetTime();
        peCountNew = __GXReadMEMCounterU32(0x28, 0x27);

        if (timeNew - lbl_803868A8 < 10) {
            return 0;
        }

        if (peCountNew != lbl_803868A0) {
            lbl_803868A0 = peCountNew;
            lbl_803868A8 = timeNew;
            return 0;
        }

    } else {
        fn_80156AF8(NULL);
        fn_80158154(NULL);
        fn_80158220(NULL);

        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);

        fn_8012D470();

        reg = 0;
        GX_SET_CP_REG(1, reg);

        reg = 3;
        GX_SET_CP_REG(2, reg);

        __GXData->abtWaitPECopy = 1;

        fn_80157B5C();
    }

    return 1;
}
