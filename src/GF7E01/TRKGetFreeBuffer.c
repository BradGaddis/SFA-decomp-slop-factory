#include "types.h"

extern u8 lbl_80382010[];
extern char lbl_8021C080[];
extern void fn_801EB6C8(u8 *);
extern void fn_801EB6C0(u8 *);
extern void fn_801E9D3C(char *);

u32 TRKGetFreeBuffer(u32 *out_idx, u8 **out_ptr) {
    u8 *p;
    s32 status = 0x300;
    s32 i = 0;

    *out_ptr = NULL;
    while (i < 3) {
        p = NULL;

        if (i >= 0 && i < 3) {
            p = lbl_80382010 + i * 0x890;
        }
        fn_801EB6C8(p);
        if (*(s32 *)(p + 4) == 0) {
            *(s32 *)(p + 8) = 0;
            status = 0;
            *(s32 *)(p + 0xC) = 0;
            *(s32 *)(p + 4) = 1;
            *out_ptr = p;
            *out_idx = i;
            i = 3;
        }
        fn_801EB6C0(p);
        i++;
    }
    if (status == 0x300) {
        fn_801E9D3C(lbl_8021C080);
    }
    return status;
}
