#include "types.h"

class RefBase {
public:
    u32 refcount;
};

class Item : public RefBase {
public:
    virtual void v00(void* arg);
    virtual void v01(void* arg);
    virtual void v02(void* arg);
    virtual void v03(void* arg);
};

struct Inner {
    u8 gap0[0xd8];
    Item* item;
};

struct Table {
    void* data;
    u8 gap4[0x1c];
    void* field20;
};

struct Stream {
    u8 gap0[0xc];
    Inner* inner;
    u8 gap10[0x10];
    Table* table;
    u8 gap24[0x94];
    u8* cursor;
};

extern "C" void fn_8_4EC98(Stream* self) {
    u8* cursor = self->cursor;
    Inner* inner = self->inner;
    Item* item = inner->item;
    Table* table = self->table;
    u32 index;
    u8* data;
    u32 slot;

    index = *(u32*)(cursor + 4) << 3;
    data = (u8*)table->data;
    slot = *(u32*)((u8*)table->field20 + index + 4);
    if (item != 0)
        item->v03(*(void**)(data + slot));
    self->cursor = cursor + 8;
}
