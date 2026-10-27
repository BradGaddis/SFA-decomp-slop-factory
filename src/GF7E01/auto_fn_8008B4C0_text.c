#include "types.h"
extern void fn_80019C50(void *);
extern void fn_80019C7C();
extern void fn_80019808(s32, void *, void *);
extern void fn_800185E4(void *, void *, s32);
__declspec(section ".data") extern u8 lbl_802C0370;
extern s32 lbl_80385EF0;
extern u8 lbl_80385EF4;
void fn_8008B4C0(void) {
    u8 * base = (u8 *) &lbl_802C0370;
    fn_80019C7C();
    fn_80019C50(base + 0x290);
    fn_80019808(0, base + 0x278, base + 0x260);
    if (lbl_80385EF0 != 0) {
        fn_800185E4(base + 0x410, &lbl_80385EF4, 4);
    }
}
