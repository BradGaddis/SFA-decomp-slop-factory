#include "types.h"

M2C_UNK fn_80146030();                              /* extern */
M2C_UNK fn_801463B8();                              /* extern */
M2C_UNK fn_80146F3C();                              /* extern */
u32 fn_8014734C(u32);                               /* extern */
M2C_UNK fn_80148610();                              /* extern */
extern u32 lbl_80385868;

u32 fn_80145F58(u32 arg0) {
    OSRegisterVersion(lbl_80385868);
    fn_80146030();
    fn_80148610();
    fn_80147B34();
    fn_801463B8();
    fn_80146F3C();
    return fn_8014734C(arg0);
}
