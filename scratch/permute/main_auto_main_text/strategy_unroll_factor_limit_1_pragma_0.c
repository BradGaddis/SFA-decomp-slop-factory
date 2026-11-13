#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_80016744();                              /* extern */
M2C_UNK fn_800167FC();                              /* extern */
M2C_UNK fn_80016BD8();                              /* extern */
M2C_UNK fn_8001957C();                              /* extern */
M2C_UNK fn_800685DC();                              /* extern */
M2C_UNK fn_800A7208(M2C_UNK);                       /* extern */
u32 fn_80126188();                                  /* extern */
u32 fn_8013576C();                                  /* extern */
M2C_UNK fn_80135B44(void *, M2C_UNK *);             /* extern */
M2C_UNK fn_801415D4();                              /* extern */
M2C_UNK fn_801759C0();                              /* extern */
M2C_UNK fn_80175CCC();                              /* extern */
M2C_UNK fn_801945A0();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021CF00;
__declspec(section ".data") extern M2C_UNK lbl_80298F40;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern s32 lbl_80385120;
extern s32 lbl_80385AE0;
extern s32 lbl_80385AE4;
extern u32 lbl_80385AE8;
extern s32 lbl_80385AEC;
extern u32 lbl_80385AF0;
extern s32 lbl_80385AF4;
extern u32 lbl_80385B04;
extern f32 lbl_80385B08;
extern s32 lbl_80385B0C;
extern s32 lbl_80385B20;
extern s32 lbl_80385B24;
extern s32 lbl_80385B28;
extern M2C_UNK lbl_80385B2C;
extern s32 lbl_80385B30;
extern M2C_UNK lbl_80385B34;
extern s32 lbl_80385B38;
extern u32 lbl_80385B3C;
extern s32 lbl_80385B40;
extern s32 lbl_80385B44;
extern s32 lbl_80385B48;
extern s32 lbl_80385B4C;
extern f32 lbl_80385B50;
extern s32 lbl_80385B54;
extern f32 lbl_80385B68;
extern u8 lbl_80385B70;
extern u32 lbl_80385B74;
extern s32 lbl_80385B78;
extern s32 lbl_80385B7C;
extern s8 lbl_80385B80;
extern u8 lbl_80385B81;
extern void *lbl_80385B88;
extern s32 lbl_80385B90;
extern s8 lbl_80386940;
extern const f32 lbl_80386C24;
extern const f32 lbl_80386C28;
extern const f32 lbl_80386C2C;
extern const f32 lbl_80386C30;
extern const M2C_UNK lbl_80386C34;
extern f32 lbl_80386C38;
extern const f32 lbl_80386C3C;

/*
Internal error in function main:

Traceback (most recent call last):
  File "/var/home/brad/Projects/starfox-decomp-v5/tools/m2c/main.py", line 332, in run
    raise decomp.state from None
  File "/var/home/brad/Projects/starfox-decomp-v5/tools/m2c/main.py", line 259, in run
    get_function_text(info, options)
    ~~~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^
  File "/var/home/brad/Projects/starfox-decomp-v5/tools/m2c/if_statements.py", line 1433, in get_function_text
    body: Body = build_body(context, options)
                 ~~~~~~~~~~^^^^^^^^^^^^^^^^^^
  File "/var/home/brad/Projects/starfox-decomp-v5/tools/m2c/if_statements.py", line 1406, in build_body
    body.extend(build_naive(context, context.flow_graph.nodes))
                ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
  File "/var/home/brad/Projects/starfox-decomp-v5/tools/m2c/if_statements.py", line 1356, in build_naive
    index = add_labels_for_switch(
        context,
    ...<3 lines>...
        default_node=None,
    )
  File "/var/home/brad/Projects/starfox-decomp-v5/tools/m2c/if_statements.py", line 461, in add_labels_for_switch
    assert cases, "jtbl list must not be empty"
           ^^^^^
AssertionError: jtbl list must not be empty
*/
