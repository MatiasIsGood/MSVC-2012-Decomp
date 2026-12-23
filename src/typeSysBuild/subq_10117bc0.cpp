// TypeSystem::Builder::UnifyVftableSlots: unifies the slots of a vftable with a serialized record.
#include "pool.h"
#include <vector>

#pragma pack(push, 1)
struct lfVftable {
    char field_0[0xe];
    unsigned length;
    char names[1];
};
#pragma pack(pop)
struct tagSYMBOL;
char *getmem(unsigned, unsigned);
template <int Pool, class T> T *Allocate();
namespace TypeSystem {
struct VftableSlot {
    tagSYMBOL *function;
    VftableSlot *field_4;
};
typedef std::vector<VftableSlot *, UTCPoolAllocator<34, VftableSlot *> > Slots;
struct Vftable {
    int field_0;
    Slots *slots;
};
class Builder {
public:
    const char *GetString(const char *&);
    tagSYMBOL *GetSymbol(const char *);
    tagSYMBOL *MakeArtificialFunctionSymbol(const char *);
    void UnifyVftableSlots(Vftable *, const lfVftable *, int &);
};
}
template <> __declspec(noinline) void TypeSystem::Slots::push_back(TypeSystem::VftableSlot *const &);

// @ 0x10117bc0 open 83%
void TypeSystem::Builder::UnifyVftableSlots(Vftable *table, const lfVftable *record, int &changed)
{
    changed = 0;
    const char *cursor = record->names;
    GetString(cursor);
    const char *p = cursor;
    const char *end = record->names + record->length;
    unsigned index = 0;

    while (p < end) {
        cursor = p;
        while (*p)
            ++p;
        ++p;
        tagSYMBOL *function = GetSymbol(cursor);
        if (!function)
            function = MakeArtificialFunctionSymbol(cursor);
        if (index >= table->slots->size()) {
            VftableSlot *slot = (VftableSlot *)getmem(34, sizeof(VftableSlot));
            slot->function = function;
            slot->field_4 = 0;
            table->slots->push_back(slot);
            index++;
        } else {
            VftableSlot *slot = (*table->slots)[index++];
            if (slot->function != function) {
                while (slot->field_4 && slot->field_4->function != function)
                    slot = slot->field_4;
                if (!slot->field_4) {
                    VftableSlot *add = (VftableSlot *)getmem(34, sizeof(VftableSlot));
                    add->function = function;
                    add->field_4 = 0;
                    slot->field_4 = add;
                    changed = 1;
                }
            }
        }
    }
}
