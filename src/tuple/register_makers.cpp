#include "control_types.h"
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
extern __declspec(thread) Tuple *tls_7ac, *tls_7fc;
extern __declspec(thread) tagSYM *tls_113f4;
tagSYM *SymMakeTmpReg(TupleType);

class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *reg;
    RegTuple() : Tuple(1) {}
};
class LabelTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_28;
    tagSYMBOL *symbol;
    char field_30[16];
    LabelTuple() : Tuple(26) {}
};

// Bind the free list at compile time so its TLS offset stays in the load.
template<class T, Tuple *&list> __forceinline T *allocateNode()
{
    Tuple *p = list;
    if (p) {
        list = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}

// @ 0x10113930 forced 0,2,3,1; frame align pad; reg t224 ecx; speed off
Tuple *Tuple::MakeLabel(tagSYMBOL *sym)
{
    LabelTuple *t = allocateNode<LabelTuple, tls_7fc>();
    t->symbol = sym;
    t->opcode = 0x590;
    sym->label = t;
    t->line = 0;
    return t;
}

// @ 0x100b0030 forced 0,2,3,1
Tuple *Tuple::MakePhysReg(unsigned long number, TupleType type)
{
    tagSYM *sym = &tls_113f4[number];
    TupleType saved = type;
    RegTuple *t = allocateNode<RegTuple, tls_7ac>();
    t->type = saved;
    t->sym = sym;
    t->reg = sym;
    t->opcode = 0x4fb;
    return t;
}

// @ 0x100c0170 forced 0,1,3,2
Tuple *Tuple::MakeTmpUnary(unsigned long op, TupleType type, Tuple *src, Insert insert, Tuple *where)
{
    TupleType saved = type;
    tagSYM *sym = SymMakeTmpReg(saved);
    RegTuple *dst = allocateNode<RegTuple, tls_7ac>();
    dst->opcode = MapOpcode(0x4fb);
    dst->type = saved;
    dst->sym = sym;
    dst->reg = sym;
    Tuple *t = MakeUnary(op, type, dst, src, insert, where);
    dst->sym->definition = t;
    return t;
}
