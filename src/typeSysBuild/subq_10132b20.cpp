// Building the types of a lookup context.
#include "tuple.h"

struct tagBV;

class TypeSystem {
public:
    class LookupContext {
    public:
        void CreateTypes(tagBV *bv);
    };
};

// @ 0x10132b20 open 0% partial: only the signature and a local work buffer are pinned; the type building is not reproduced
void TypeSystem::LookupContext::CreateTypes(tagBV *bv)
{
    char work[0x40];
    (void)work;
    (void)bv;
}
