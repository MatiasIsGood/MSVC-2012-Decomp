// TypeSystem::LookupContext::FillTypeDetails(unsigned): fills a rich type's details
// from the type tables.
// build: ltcg /GS /Zc:wchar_t-
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagSYMBOL;
struct tagRICHTYPE;
struct Argument;

enum PARAMETERKIND { PARAMETER_0, PARAMETER_ELLIPSIS = 2 };
enum CV_call_e { CV_CALL_0 };

#pragma pack(push, 1)
struct Signature {
    char field_0[9];
    Argument *arguments;
    unsigned parameterCount;
    unsigned ellipsisCount;
    unsigned ellipsisIndex;
};
#pragma pack(pop)

struct tagRICHTYPE {
    unsigned id;                                    // 0x00
    unsigned char kind;                             // 0x04
    char field_5[0xb];
    Signature *signature;                           // 0x10
    unsigned field_14;                              // 0x14
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;
};

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
                           std::equal_to<unsigned int>,
                           UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > UIntMap;

char *getmem(unsigned pool, unsigned size);
tagRICHTYPE *CreateTypeSymbol(unsigned short *);
void ProcessFieldList(tagRICHTYPE *, unsigned);
void BuildFunctionArgumentList(void *, tagRICHTYPE *, unsigned, unsigned, unsigned, unsigned);
int TypeIsConflicting(tagRICHTYPE *);

namespace TypeSystem {
struct SignatureReader {
    int field_0;
    int field_4;
    int field_8;
};
class LookupContextBase {
public:
    virtual int Describe(unsigned index, int *offset) = 0;
};
class LookupContext {
    void FillTypeDetails(unsigned index);
    static void SetCallingConvention(tagRICHTYPE *type, CV_call_e call);
public:
    UIntMap *map;                                   // 0x00
    int field_4;                                    // 0x04
    LookupContextBase *base;                        // 0x08
    static void AppendParameterToFuncType(tagRICHTYPE *function, tagRICHTYPE *type, PARAMETERKIND kind);
};
} // namespace TypeSystem

using namespace TypeSystem;

// @ 0x10132710 open 19%
void LookupContext::FillTypeDetails(unsigned index)
{
    int offset;
    int size = base->Describe(index, &offset);
    unsigned key = offset + size;
    UIntMap *m = map;
    UIntMap::iterator it = m->lower_bound(index);
    if (it == m->end())
        return;
    tagRICHTYPE *type = (tagRICHTYPE *)it->second;
    if (TypeIsConflicting(type)) {
        // the type is already known: nothing to fill
    }
    unsigned short code = *(unsigned short *)type;
    switch (code) {
    case 0x1009: {
        type->kind = 6;
        type->signature = (Signature *)getmem(0x22, 0x19);
        SetCallingConvention(type, CV_CALL_0);
        break;
    }
    case 0x1002: {
        type->kind = 7;
        break;
    }
    case 0x1008:
        type->kind = 5;
        break;
    case 0x1001:
        type->kind = 8;
        type->signature = (Signature *)getmem(0x22, 0x19);
        SetCallingConvention(type, CV_CALL_0);
        break;
    case 0x1503:
        type->kind = 2;
        break;
    default:
        type->kind = 9;
        break;
    }
    AppendParameterToFuncType(type, 0, PARAMETER_0);
    BuildFunctionArgumentList(this, type, 0, 0, 0, key);
}
