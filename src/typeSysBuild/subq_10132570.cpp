// @ 0x10132570 open 78% regalloc: the whole flow is reconstructed (parameter appends, type array scan, map lower_bound loop, ellipsis tail), but c2 rotates one/idx/func through esi/edi/ebx differently and inlines the list-iterator comparison the original calls; the profile's block order is also not reproduced
#include "pool.h"
#include <unordered_map>
#include <utility>

enum PARAMETERKIND { PARAMETER_0, PARAMETER_1, PARAMETER_2 = 2, PARAMETER_3 = 3, PARAMETER_4 = 4 };

struct tagRICHTYPE;
struct Argument {
    PARAMETERKIND kind;
    tagRICHTYPE *type;
    Argument *next;
};
#pragma pack(push, 1)
struct Signature {
    char field_0[9];
    Argument *arguments;        // 9
    unsigned parameterCount;    // 0xd
    unsigned ellipsisCount;     // 0x11
    unsigned ellipsisIndex;     // 0x15
};
#pragma pack(pop)
struct tagRICHTYPE {
    unsigned id;
    unsigned char kind;
    char field_5[0xb];
    Signature *signature;       // 0x10
};
#pragma pack(push, 1)
struct TypeArray {
    unsigned short kind;        // 0
    unsigned count;             // 2
    unsigned elements[1];       // 6
};
#pragma pack(pop)

namespace TypeSystem {
class TRP {
public:
    virtual TypeArray *GetType(unsigned id, tagRICHTYPE **out);
};
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > > PrimitiveTypeMap;
class LookupContext {
public:
    PrimitiveTypeMap *primitiveTI2TypeMap;   // 0
    unsigned field_4;
    TRP *trp;                               // 8
private:
    void BuildFunctionArgumentList(tagRICHTYPE *, tagRICHTYPE *, tagRICHTYPE *, unsigned, int, int);
public:
    static void AppendParameterToFuncType(tagRICHTYPE *, tagRICHTYPE *, PARAMETERKIND);
};
}

void TypeSystem::LookupContext::BuildFunctionArgumentList(tagRICHTYPE *func, tagRICHTYPE *a, tagRICHTYPE *b, unsigned id, int f1, int f2)
{
    int one = 1;
    int idx = 0;
    if (b) {
        AppendParameterToFuncType(func, b, PARAMETER_0);
        idx = one;
    }
    if (f2) {
        AppendParameterToFuncType(func, a, PARAMETER_1);
        ++idx;
    }
    tagRICHTYPE *local;
    TypeArray *type = trp->GetType(id, &local);
    Signature *sig = func->signature;
    if (sig->field_0[0] != 0xc && type->count != 0 && type->elements[type->count - 1] == 0)
        one = 0;
    if (f1) {
        if (one)
            AppendParameterToFuncType(func, 0, PARAMETER_3), ++idx;
        else
            AppendParameterToFuncType(func, 0, PARAMETER_2), ++idx;
    }
    f2 = 0;
    sig->ellipsisIndex = 0xffffffff;
    PrimitiveTypeMap *map = primitiveTI2TypeMap;
    for (unsigned i = 0; i < type->count; ++i) {
        unsigned key = type->elements[i];
        if (!one) {
            PrimitiveTypeMap::iterator it = map->lower_bound(key);
            if (it != map->end())
                AppendParameterToFuncType(func, it->second, PARAMETER_4), ++idx;
        }
    }
    if (f1) {
        if (sig->arguments == (Argument *)type->count)
            AppendParameterToFuncType(func, 0, PARAMETER_3), ++idx;
        else
            sig->ellipsisIndex = sig->parameterCount + idx, AppendParameterToFuncType(func, 0, PARAMETER_2), ++idx;
    }
    func->signature->ellipsisCount = idx;
}
