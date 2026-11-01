#include "types.h"

void OSReport(const char *msg, ...);

void *fn_8012F93C(void);

extern char lbl_11_section4_44[];
extern char lbl_11_section4_6C[];
extern char lbl_11_section4_94[];
extern char lbl_11_section4_B0[];

void _unresolved(void) {
    u32 count;
    u32 *frame;

    OSReport(lbl_11_section4_44);
    OSReport(lbl_11_section4_6C);
    count = 0;
    frame = fn_8012F93C();
    while (frame != NULL && frame != (u32 *) -1 && count++ < 16) {
        OSReport(lbl_11_section4_94, frame, frame[0], frame[1]);
        frame = (u32 *) frame[0];
    }
    OSReport(lbl_11_section4_B0);
}
