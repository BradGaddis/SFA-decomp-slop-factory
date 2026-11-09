#include "types.h"

__declspec(section ".data") extern s32 lbl_8037F0B0;
__declspec(section ".data") extern u8 lbl_8037F204;

extern void fn_801E1238(void *);
extern void fn_801E06DC(void);
extern void fn_801E0614(void);
extern void fn_801E0678(void);
extern void fn_801E11C0(void);
extern void fn_801A88A8(void);
extern void fn_801CEC34(void);
extern void fn_80197C54(void);
extern void fn_801E0924(void);
extern void fn_801AA57C(void);
extern void fn_801A9670(void);
extern void fn_801AA4A8(void);
extern void fn_801E0754(void);

void fn_801E3E34(void)
{
    u8 *p = &lbl_8037F204;
    s32 i;

    if (--lbl_8037F0B0 == 0) {
        for (i = 0; i < 8; i++) {
            if (*(s32 *)(p + 0x70) == 1) {
                fn_801E1238(p + 0x6C);
            }
            p += 0x2B8;
        }
        fn_801E06DC();
        fn_801E0614();
        fn_801E0678();
        fn_801E11C0();
        fn_801A88A8();
        fn_801CEC34();
        fn_80197C54();
        fn_801E0924();
        fn_801AA57C();
        fn_801A9670();
        fn_801AA4A8();
        fn_801E0754();
    }
}
