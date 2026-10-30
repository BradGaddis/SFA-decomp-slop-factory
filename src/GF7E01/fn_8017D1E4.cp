class CSub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};

class CObj {
public:
    char pad[0x24];
    CSub* sub;
};

extern "C" CSub* lbl_80386AC8;

extern "C" void fn_8017D1E4(CObj* obj) {
    obj->sub->v6();
    obj->sub = lbl_80386AC8;
}
