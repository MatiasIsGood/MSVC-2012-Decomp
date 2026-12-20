struct tagSYM { char pad[0xc]; unsigned int f0c; };
class Tuple;
enum BASE_TYPE_ID_TYPE { BT_VOID = 0, BT_FLOAT, BT_INT, BT_UINT, BT_BOOL, BT_DOUBLE };

struct __declspec(align(8)) ptrInfo { char pad[8]; };

extern "C" void *__fastcall sub_102342d0();

struct GlobalGetter {
    char pad[0x8c];
    void *field_8c;
};

class DPCCodeEmitter {
protected:
    template <int N> int GenNoOp(unsigned int a, const ptrInfo &pi, Tuple *t, unsigned int b,
                                 BASE_TYPE_ID_TYPE type, unsigned int c);
    static unsigned GetSymHLSLSize(tagSYM *s);
    static unsigned GetTupHLSLSize(Tuple *t);
};

// @ 0x10227c70 forced reg t167 ecx
template <int N>
int DPCCodeEmitter::GenNoOp(unsigned int a, const ptrInfo &pi, Tuple *t, unsigned int b,
                            BASE_TYPE_ID_TYPE type, unsigned int c)
{
    int r = 0;
    GlobalGetter *g = (GlobalGetter *)sub_102342d0();
    void *p = g->field_8c;
    unsigned int eq = *(unsigned int *)((char *)p + 0x38);
    const unsigned int *info = (const unsigned int *)&pi;
    if (a == eq) {
        r = 1;
    } else if (a <= *(unsigned int *)((char *)this + 0xd8)) {
        if (!info[0] || !info[1])
            r = 1;
    } else {
        tagSYM *s = *(tagSYM **)((char *)&pi + 0x20);
        unsigned sa = GetSymHLSLSize(s);
        unsigned ta = GetTupHLSLSize(t);
        if (sa < ta)
            r = 1;
    }
    return r;
}

template int DPCCodeEmitter::GenNoOp<1>(unsigned int, const ptrInfo &, Tuple *, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
