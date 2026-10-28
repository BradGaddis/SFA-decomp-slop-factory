#include "types.h"

typedef struct FragmentInfo_80384CC0 {
    s32 textStart;  /* 0x0 */
    s32 textEnd;    /* 0x4 */
    s32 dataSize;   /* 0x8 */
} FragmentInfo_80384CC0;

__declspec(section ".data") extern FragmentInfo_80384CC0 fragmentinfo_80384CC0[];

void __unregister_fragment(s32 arg0) {
    FragmentInfo_80384CC0 *frag;

    if (arg0 >= 0 && arg0 < 1) {
        frag = &fragmentinfo_80384CC0[arg0];
        frag->textStart = 0;
        frag->textEnd = 0;
        frag->dataSize = 0;
    }
}
