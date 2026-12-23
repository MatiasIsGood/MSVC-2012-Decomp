#include "pool.h"
#include <vector>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#pragma pack(push, 1)
struct lfVftable {
    char field_0[0xe];
    unsigned length;
    char names[1];
};
#pragma pack(pop)
struct tagSYMBOL;
char *getmem(unsigned, unsigned);
namespace TypeSystem {
struct VftableSlot {
    tagSYMBOL *sym;
    VftableSlot *next;
};
typedef std::vector<VftableSlot *, UTCPoolAllocator<34, VftableSlot *> > Slots;
struct Vftable {
    int field_0;
    Slots *slots;
    VftableSlot *GetSlot(unsigned long index);
};
class Builder {
public:
    const char *GetString(const char *&);
    tagSYMBOL *GetSymbol(const char *);
    tagSYMBOL *MakeArtificialFunctionSymbol(const char *);
    void UnifyVftableSlots(Vftable *, const lfVftable *, int &);
};

inline __forceinline VftableSlot *Vftable::GetSlot(unsigned long index)
{
    Slots *table = slots;
    if (!table || index >= table->size())
        return 0;
    _ReadWriteBarrier(); // Reload begin after checking the slot index.
    return (*table)[index];
}
}
template<> __declspec(noinline) void TypeSystem::Slots::push_back(TypeSystem::VftableSlot *const &);

// @ 0x10117bc0 open 92%
void TypeSystem::Builder::UnifyVftableSlots(TypeSystem::Vftable *table, const lfVftable *record, int &changed)
{
    changed = 0;
    const char *cursor = record->names;
    GetString(cursor);
    const char *end = record->names + record->length;
    int index = 0;
    while (cursor < end) {
        const char *name = cursor;
        while (*cursor)
            ++cursor;
        ++cursor;
        tagSYMBOL *sym = GetSymbol(name);
        if (!sym)
            sym = MakeArtificialFunctionSymbol(name);
        if (index >= table->slots->size()) {
            VftableSlot *newSlot = (VftableSlot *)getmem(34, sizeof(VftableSlot));
            newSlot->sym = sym;
            newSlot->next = 0;
            table->slots->push_back(newSlot);
        }
        VftableSlot *slot = table->GetSlot(index);
        ++index;
        while (slot->sym != sym && slot->next)
            slot = slot->next;
        if (slot->sym != sym) {
            slot->next = (VftableSlot *)getmem(34, sizeof(VftableSlot));
            slot->next->next = 0;
            slot->next->sym = sym;
            changed = 1;
        }
    }
}
