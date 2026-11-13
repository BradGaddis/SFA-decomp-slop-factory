#include "types.h"

/*
Internal error in function long2str_801F8DA4:

Traceback (most recent call last):
  File "/var/home/brad/Projects/starfox-decomp-v5/tools/m2c/main.py", line 335, in run
    function_text = get_function_text(decomp.state.info, options)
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