struct tagSYM;
class Tuple;
enum BASE_TYPE_ID_TYPE { BT_INVALID };
struct ptrInfo {
    unsigned kind;
    char pad[0x1c];
    tagSYM *sym;
};
struct Resource {
    char pad[0x38];
    unsigned id;
};
struct Context {
    char pad[0x8c];
    Resource *resource;
};
extern "C" Context *__fastcall sub_102342d0();

class DPCCodeEmitter {
    char pad[0xd8];
    unsigned limit;
protected:
    static unsigned GetSymHLSLSize(tagSYM *);
    static unsigned GetTupHLSLSize(Tuple *);
    template<int N> int GenNoOp(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
};

// @ 0x10227e90 forced 0,1,4,3,2,5,6
template<> int DPCCodeEmitter::GenNoOp<0>(unsigned a, const ptrInfo &pi, Tuple *t, unsigned,
                                         BASE_TYPE_ID_TYPE, unsigned)
{
    int result = 0;
    if (a == sub_102342d0()->resource->id) {
        result = 1;
    } else if (a > limit) {
        unsigned size = GetSymHLSLSize(pi.sym);
        if (size < GetTupHLSLSize(t))
            result = 1;
    } else if (!pi.kind) {
        result = 1;
    }
    return result;
}
