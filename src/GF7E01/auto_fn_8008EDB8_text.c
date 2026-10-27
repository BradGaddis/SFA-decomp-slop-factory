#include "types.h"

extern s32 lbl_80385F18;
extern char lbl_8020B424[];
void fn_8001747C(char *, ...);

void fn_8008EDB8(void) {
    fn_8001747C(lbl_8020B424);
    lbl_80385F18 = 0;
}
