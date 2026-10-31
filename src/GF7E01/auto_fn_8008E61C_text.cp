#include "types.h"

extern "C" {

extern u32 lbl_80385F08;
extern u32 lbl_80385F0C;
void fn_80011C68(void *, u32);
void fn_8008E670(u32, u32, void *);

u32 fn_8008E61C(u32 arg0, void *arg1) {
    u8 sp8[0x24];

    fn_80011C68(sp8, (u32) arg1);
    if (lbl_80385F08 != 0) {
        lbl_80385F0C = 1;
        fn_8008E670(lbl_80385F08, arg0, sp8);
    }
}

}
