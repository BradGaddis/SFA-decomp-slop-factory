typedef struct {
    char pad[0x14];
    unsigned char* cursor;
} Obj;

void fn_8_D98(Obj* o) {
    unsigned char* p = o->cursor;
    int v = (int)(short)(p[0] | (p[1] << 8));

    o->cursor = p + 2;
    o->cursor = (unsigned char*)((unsigned int)o->cursor + v);
}
