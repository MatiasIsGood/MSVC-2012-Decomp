// @ 0x101b2e20 exact
// TypeSystem::MergedTRP::New from typeSysBuild.obj: allocates a merged type-record provider
// and points it at the merged-record vector.
#include "pool.h"
#include <vector>

namespace TypeSystem {

struct MergedTR {
    unsigned int field_0;
    unsigned int field_4;
};

struct TypeRecord {
    const void *record;
    int size;
};

class RecordProvider {
protected:
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    TypeRecord **records;   // 0x14
public:
    virtual const void *GetTypeRecord(unsigned id, int *size) = 0;
};

class MergedTRP : public RecordProvider {
public:
    virtual const void *GetTypeRecord(unsigned id, int *size);
    static MergedTRP *New(std::vector<MergedTR, UTCPoolAllocator<37, MergedTR> > *v);
};

} // namespace TypeSystem

char *getmem(unsigned pool, unsigned size);

template<int Pool, class T> T *Allocate()
{
    char *storage = getmem(Pool, sizeof(T));
    if (storage)
        return new (storage) T;
    return 0;
}

template TypeSystem::MergedTRP *Allocate<37, TypeSystem::MergedTRP>();

TypeSystem::MergedTRP *TypeSystem::MergedTRP::New(std::vector<TypeSystem::MergedTR, UTCPoolAllocator<37, TypeSystem::MergedTR> > *v)
{
    MergedTRP *p = Allocate<37, MergedTRP>();
    p->records = (TypeSystem::TypeRecord **)v;
    p->field_4 = 0;
    p->field_8 = 0;
    p->field_c = 0;
    return p;
}
