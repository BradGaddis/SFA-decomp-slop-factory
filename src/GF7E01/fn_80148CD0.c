#include <dolphin.h>
#include <dolphin/ax.h>

#include "__ax.h"

extern AXPROFILE* lbl_80386848;
extern u32 lbl_8038684C;
extern u32 lbl_80386850;
extern u32 lbl_80386854;

AXPROFILE* fn_80148CD0(void) {
    AXPROFILE* profile;

    if (lbl_80386854 != 0) {
        profile = &lbl_80386848[lbl_80386850];
        lbl_80386850 += 1;
        lbl_80386850 %= lbl_8038684C;
        return profile;
    }

    return 0;
}
