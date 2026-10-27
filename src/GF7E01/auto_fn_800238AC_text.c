#include "types.h"

f32 fn_8015D214(u32);
f32 fn_8015EA1C(u32, u32, f32);

f32 fn_800238AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    f32 var_f1;

    var_f1 = fn_8015EA1C(arg0, arg2, fn_8015D214(arg4));
    if (arg5 != 0) {
        var_f1 = fn_8015D214(arg5);
    }
    return fn_8015EA1C(arg1, arg3, var_f1);
}
