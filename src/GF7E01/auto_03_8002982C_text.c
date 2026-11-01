#define auto_03_8002982C_text fn_8002982C
#include "types.h"

typedef struct Node { u32 key; } Node;
typedef struct Obj { Node *node; u32 id; } Obj;
static inline u32 get(Obj *o) {
    if (o->node != 0 && o->node->key == o->id) return (u32)o->node;
    return 0;
}
u32 auto_03_8002982C_text(Obj *o) { return get(o) != 0; }
