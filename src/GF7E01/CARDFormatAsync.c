#include "types.h"

u32 fn_80153394(u32, u32, u32);
u32 __CARDGetFontEncode(void);

u32 CARDFormatAsync(u32 arg0, u32 arg1) {
    return fn_80153394(arg0, __CARDGetFontEncode(), arg1);
}
