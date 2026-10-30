#include "types.h"

typedef struct Node Node;
typedef struct Obj Obj;

struct Node {
    Node* unk0;
    Node* unk4;
    Node* unk8;
};

struct Obj {
    Node* unk0;
    Node* unk4;
    u8 pad8[0x18];
    Node node;
    u8 pad2C[0x14];
    Node* unk40;
    Node* unk44;
};

void fn_80181658(Obj* obj)
{
    Node* n = obj->unk40;

    n->unk8 = obj->unk44;
    obj->unk0 = n;
    n->unk4 = (Node*)obj;
    n->unk0 = (Node*)obj;
    obj->unk4 = n;
    obj->node.unk0 = &obj->node;
    obj->node.unk4 = &obj->node;
}
