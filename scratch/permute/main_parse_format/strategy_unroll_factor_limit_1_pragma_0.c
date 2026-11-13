#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80298858;

/*
Internal error in function parse_format_801F8FFC:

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
