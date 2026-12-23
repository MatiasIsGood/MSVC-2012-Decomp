// ECGSynthesizeTypeForVirtualFunction (ecg.obj): records a rich type for a virtual function's symbol.
#include <vector>

struct tagSYMBOL;

struct tagRICHTYPE {
    int field_0;                    // 0x00: its index in the type table
    char field_4[0xc];
    void *field_10;                 // 0x10
    char field_14[0xc];
    void *field_20;                 // 0x20
    char field_24[0xc];
    int field_30;                   // 0x30
};

template <class T> class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef size_t size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<U> &) {}
    pointer allocate(size_type n) const { return (pointer)::operator new(n * sizeof(T)); }
    void deallocate(pointer p, size_type) const { ::operator delete(p); }
};

typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<tagRICHTYPE *> > RichTypeVector;
typedef std::vector<tagSYMBOL *, UTCPoolAllocator<tagSYMBOL *> > SymbolVector;

struct TypeSystemTable {
    RichTypeVector *vector;         // 0x00
};
extern TypeSystemTable typeTable;   // TypeSystem::typeTable

struct RichTypeNode {
    int field_0;                    // 0x00
    SymbolVector *field_4;          // 0x04
    char field_8[8];                // 0x08
    void *field_10;                 // 0x10
    RichTypeNode *field_18;         // 0x18
};

struct SlotEntry {
    tagRICHTYPE *first;             // 0x00
    SlotEntry *next;                // 0x04
};

extern "C" void *__fastcall getmem(int pool, int size);
SlotEntry *__fastcall GetSlot(tagSYMBOL *sym, int index);

// @ 0x10053490 open 67% regalloc: the rich-type search, the type-table append and the 0xc-byte node chain are reconstructed; the allocator instantiations and the exact iterator/chain forms differ (ours folds the chain walk into +4 pointer steps and uses a range iterator over the symbol vector)
void __fastcall ECGSynthesizeTypeForVirtualFunction(tagSYMBOL *sym, tagRICHTYPE *type)
{
    tagRICHTYPE *result = 0;
    RichTypeNode *node;
    RichTypeVector *vector;
    int count;
    int i;

    for (node = (RichTypeNode *)type->field_20; node; node = node->field_18) {
        vector = (RichTypeVector *)node->field_4;
        count = (int)(vector->size());
        for (i = 0; i < count; ++i) {
            tagRICHTYPE *p;
            for (p = (*vector)[i]; p; p = (tagRICHTYPE *)p->field_4)
                if (p->field_0 == (int)sym)
                    break;
            if (p)
                break;
        }
        if (i < count)
            break;
    }
    if (!node)
        return;
    SymbolVector *symbols = (SymbolVector *)node->field_10;
    if (!symbols)
        return;
    for (SymbolVector::iterator it = symbols->begin(); it != symbols->end(); ++it) {
        SlotEntry *slot;
        for (slot = GetSlot(*it, i); slot; slot = slot->next) {
            if (slot->first->field_30 != 0) {
                result = slot->first;
                break;
            }
        }
        if (result)
            break;
    }
    if (!result)
        return;
    tagRICHTYPE *base = (tagRICHTYPE *)result->field_30;
    tagRICHTYPE *entry = (tagRICHTYPE *)getmem(0x22, 0x30);
    typeTable.vector->push_back(entry);
    for (int w = 0; w < 0xc; ++w)
        ((int *)entry)[w] = ((int *)base)[w];
    entry->field_0 = (int)(typeTable.vector->size() - 1);
    RichTypeNode *tail = 0;
    for (RichTypeNode *src = (RichTypeNode *)base->field_10; src; src = src->field_18) {
        RichTypeNode *copy = (RichTypeNode *)getmem(0x22, 0xc);
        ((int *)copy)[0] = ((int *)src)[0];
        ((int *)copy)[1] = ((int *)src)[1];
        ((int *)copy)[2] = ((int *)src)[2];
        if (tail)
            tail->field_18 = copy;
        else
            ((RichTypeNode *)entry)->field_10 = copy;
        tail = copy;
    }
}

