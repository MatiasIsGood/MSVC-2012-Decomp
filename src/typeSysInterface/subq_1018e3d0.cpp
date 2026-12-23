// build: ltcg
// TypeSystem::ComputeTypeDerivedSizes (typeSysInterface.obj):
// sizes every type of the table bottom-up over the base-class graph.
#include "pool.h"

struct tagRICHTYPE;
struct Tuple;
struct WorkItem { tagRICHTYPE *type; int field_4; };

struct BaseNode { tagRICHTYPE *type; BaseNode *next; };
struct DerivedNode { tagRICHTYPE *type; DerivedNode *next; };

struct tagRICHTYPE {
    unsigned id;                 // 0
    unsigned kind : 8;           // 4
    unsigned : 24;
    tagRICHTYPE *field_8;         // 8
    char field_c[4];
    DerivedNode *derived;        // 0x10
    union {
        BaseNode *bases;         // 0x14
        tagRICHTYPE *unqualified;
    };
    char field_18[0xc];
    unsigned size;               // 0x24
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

namespace std {
template <class T> struct _Simple_types { typedef T value_type; typedef T *pointer; };
template <class Tr> class _Vector_val {
public:
    typedef typename Tr::pointer pointer;
    pointer _Myfirst, _Mylast, _Myend;
};
template <class Myval> class _Vector_const_iterator {
public:
    typedef typename Myval::pointer pointer;
    _Vector_const_iterator(pointer p = 0) : _Ptr(p) {}
    bool operator!=(const _Vector_const_iterator &) const;   // external, as in the original
    __forceinline tagRICHTYPE *operator*() const { return *_Ptr; }
    __forceinline _Vector_const_iterator &operator++() { ++_Ptr; return *this; }
    pointer _Ptr;
};
template <class T, class A> class vector {
public:
    typedef _Vector_val<_Simple_types<T> > _Myt;
    typedef _Vector_const_iterator<_Myt> const_iterator;
    __forceinline const_iterator begin() const { return const_iterator(_Myfirst); }
    __forceinline const_iterator end() const { return const_iterator(_Mylast); }
    T *_Myfirst, *_Mylast, *_Myend;
};

template <class T, class A> class list {
public:
    struct _Node { _Node *next, *prev; T value; };
    _Node *_Myhead;
    bool empty() const;
    void erase(_Node *);
    template <class V> void _Insert(_Node *, V &&);
};
}

typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<8, tagRICHTYPE *> > TypeTable;
typedef std::vector<unsigned, UTCPoolAllocator<8, unsigned> > UIntVec;
typedef std::list<tagRICHTYPE *, UTCPoolAllocator<8, tagRICHTYPE *> > WorkList;

template <int Pool, class T> T *Allocate();
template <int Pool, class T, class A> T *Allocate(A &);
void freemem(int pool);

namespace TypeSystem {
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;

// @ 0x1018e3d0 open 79% regalloc: frame 0x10 vs 0xc, sizes kept in ebx instead of its stack slot and worklist in edi vs ebx; the list/erase/empty calls also carry unfolded COMDAT names
void __fastcall ComputeTypeDerivedSizes()
{
    WorkList *worklist = Allocate<8, WorkList>();
    unsigned count = typeTable.value->_Mylast - typeTable.value->_Myfirst + 1;
    UIntVec *sizes = Allocate<8, UIntVec, unsigned>(count);
    for (TypeTable::const_iterator it = typeTable.value->begin(); it != typeTable.value->end(); ++it) {
        tagRICHTYPE *type = *it;
        unsigned depth = 0;
        if (type->kind == 4 || type->kind == 3) {
            tagRICHTYPE *t = type;
            while (t->kind == 5)
                t = t->unqualified;
            for (BaseNode *b = t->bases; b; b = b->next)
                ++depth;
        }
        sizes->_Myfirst[type->id] = depth;
        if (depth == 0)
            worklist->_Insert(worklist->_Myhead, *it);
    }
    while (!worklist->empty()) {
        tagRICHTYPE *type = worklist->_Myhead->value;
        worklist->erase(worklist->_Myhead);
        tagRICHTYPE *t = type->field_8;
        unsigned size = 1;
        while (t->kind == 5)
            t = t->unqualified;
        for (BaseNode *b = t->bases; b; b = b->next)
            size += b->type->size;
        t->size = size;
        for (DerivedNode *d = t->derived; d; d = d->next) {
            if (--sizes->_Myfirst[d->type->id] == 0)
                worklist->_Insert(worklist->_Myhead, d->type);
        }
    }
    freemem(8);
}
} // namespace TypeSystem
