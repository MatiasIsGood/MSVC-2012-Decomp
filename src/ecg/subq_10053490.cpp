// @ 0x10053490 open 83% regalloc: the modifier-list copy and the second type-creation path keep different registers/slots; source uses the same vftable-slot scan and TypeTable push_back
// ECGSynthesizeTypeForVirtualFunction from ecg.obj: finds the vftable slot that
// a virtual member function occupies in its class type's virtual function list
// and caches a synthesized pointer-to-member type (kind 7) on the symbol.
#include "pool.h"

struct tagSYMBOL;
struct tagRICHTYPE;

template<int Pool, class T> class UTCPoolAllocator;

struct VFEntry {
    tagSYMBOL *symbol;              // 0
    VFEntry *next;                  // 4
};
struct PtrVector {
    void **first;                   // 0
    void **last;                    // 4
};
struct VFNode {
    char field_0[4];
    PtrVector *entries;             // 4
    char field_8[8];
    PtrVector *slots;               // 0x10
    char field_14[4];
    VFNode *next;                   // 0x18
};
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long id;               // 0x28
    char field_2c[4];
    tagRICHTYPE *type;              // 0x30
};
struct tagRICHTYPE {
    unsigned id;                    // 0
    unsigned char kind;             // 4
    char field_5[0xb];
    tagRICHTYPE *classType;         // 0x10
    char field_14[0xc];
    VFNode *vfList;                 // 0x20
    char field_24[0xc];
};

namespace TypeSystem {
struct VftableSlot { tagSYMBOL *sym; VftableSlot *next; };
struct Vftable { unsigned field_0; void *slots; VftableSlot *GetSlot(unsigned long); };
}

namespace std {

template <class T> struct _Simple_types { typedef T value_type; };
template <class T> class _String_val { public: typedef T value_type; };
template <class _Myval> class _String_const_iterator {
public:
    bool operator==(const _String_const_iterator &) const;
    bool operator!=(const _String_const_iterator &_Right) const { return !(*this == _Right); }
protected:
    void *_Ptr;
};

template <class T, class A> class vector;

template <class _Vec> class _Vector_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef typename _Vec::value_type value_type;
    typedef value_type *pointer;
    _Vector_iterator() { }
    _Vector_iterator(pointer _Parg) { _Ptr = _Parg; }
    value_type &operator*() const { return *(pointer)_Ptr; }
    _Vector_iterator &operator++() { _Ptr = (pointer)_Ptr + 1; return (*this); }
};

template <class T, class A> class vector {
public:
    typedef T value_type;
    typedef _Vector_iterator<vector<T, A> > iterator;
    iterator begin() { return (iterator(_Myfirst)); }
    iterator end() { return (iterator(_Mylast)); }
    void push_back(const T &);
    T *_Myfirst, *_Mylast, *_Myend;
};

}

namespace TypeSystem {
typedef std::vector<Vftable *, UTCPoolAllocator<0x22, Vftable *> > VftableVector;
typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<0x22, tagRICHTYPE *> > TypeTable;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;
}

char *getmem(unsigned, unsigned);

struct ModNode {
    unsigned field_0;               // 0
    unsigned field_4;               // 4
    ModNode *next;                  // 8
};
#pragma pack(push, 1)
struct ModList {
    char field_0[9];
    ModNode *list;                  // 9
};
#pragma pack(pop)

static __forceinline bool FindFunction(VFNode *node, tagSYMBOL *function, int &index)
{
    PtrVector *entries = node->entries;
    int count = (int)(entries->last - entries->first);
    for (index = 0; index < count; ++index) {
        for (VFEntry *e = (VFEntry *)entries->first[index]; e; e = e->next) {
            if (e->symbol == function)
                return true;
        }
    }
    return false;
}

void __fastcall ECGSynthesizeTypeForVirtualFunction(tagSYMBOL *function, tagRICHTYPE *type)
{
    int index = -1;
    VFNode *node = type->vfList;

    if (node) {
        do {
            if (FindFunction(node, function, index))
                break;
        } while (node = node->next);
    }

    if (!node->slots)
        return;

    tagSYMBOL *source = 0;
    TypeSystem::VftableVector *slots = (TypeSystem::VftableVector *)node->slots;
    TypeSystem::VftableVector::iterator it = slots->begin();
    TypeSystem::VftableVector::iterator end = slots->end();
    while (it != end) {
        TypeSystem::Vftable *table = *it;
        TypeSystem::VftableSlot *slot = table->GetSlot(index);
        if (slot) {
            for (TypeSystem::VftableSlot *s = slot; s; s = s->next) {
                if (s->sym->type) {
                    source = s->sym;
                    break;
                }
            }
            if (source)
                break;
        }
        ++it;
    }
    if (!source)
        return;

    tagRICHTYPE *base = source->type;
    tagRICHTYPE *newType = (tagRICHTYPE *)getmem(0x22, 0x30);
    TypeSystem::typeTable.value->push_back(newType);
    *newType = *base;
    newType->id = TypeSystem::typeTable.value->_Mylast - TypeSystem::typeTable.value->_Myfirst;

    ModNode *prev = 0;
    for (ModNode *m = ((ModList *)base->classType)->list; m; m = m->next) {
        ModNode *copy = (ModNode *)getmem(0x22, 0xc);
        *copy = *m;
        if (copy->field_0) {
            if (!prev)
                ((ModList *)newType->classType)->list = copy;
            else
                prev->next = copy;
            prev = copy;
        }
    }

    newType->kind = 7;
    newType->classType = type;
    function->type = newType;
}
