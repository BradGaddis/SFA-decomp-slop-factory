#include "types.h"

void OSReport(const char* msg, ...);

void* fn_8012F93C(void);

extern char lbl_10_rodata_0[];
extern char lbl_10_rodata_28[];
extern char lbl_10_rodata_50[];
extern char lbl_10_rodata_6C[];

void _unresolved(void) {
    u32 count;
    u32* frame;

    OSReport(lbl_10_rodata_0);
    OSReport(lbl_10_rodata_28);
    count = 0;
    frame = fn_8012F93C();
    while (frame != NULL && frame != (u32*)-1 && count++ < 16) {
        OSReport(lbl_10_rodata_50, frame, frame[0], frame[1]);
        frame = (u32*)frame[0];
    }
    OSReport(lbl_10_rodata_6C);
}
