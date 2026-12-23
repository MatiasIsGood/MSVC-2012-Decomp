// Extracting a function's size estimate from its call-graph node.
#include "fleet/tuple_s012.h"

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct TlsState {
    char pad_0[0x850];
    void *field_850;
    char pad_854[0xdd24 - 0x854];
    void *field_dd24;
    char pad_dd28[0x1073c - 0xdd28];
    int field_1073c;
};
extern __declspec(thread) TlsState tls_0;

struct tagFUNC {
    char pad_0[0x84];
    int size;                                   // +0x84: what this function returns
    char pad_88[0xfc - 0x88];
    int flags_fc;                               // +0xfc
};
struct tagSYMBOL {
    char pad_0[0x58];
    tagFUNC *func;                              // +0x58
};
struct CompileState {
    char pad_0[0x58];
    tagFUNC *func;                              // +0x58
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char pad_0[4];
    tagSYMBOL *sym;                             // +4
    char pad_8[0xbb - 8];
    int field_bb;                               // +0xbb: the recorded size
};
#pragma pack(pop)

struct ProfileState {
    char pad_0[0x398];
    unsigned char flag_398;
};

// @ 0x1010af20 forced 0,1,2,4,5,6/3
int __fastcall InlExtractFuncSize(tagCALLGRAPHNODE *node)
{
    tagSYMBOL *sym = node->sym;
    if (!NoCodeGenPass.value &&
        !(((ProfileState *)tls_0.field_850)->flag_398 & 2) &&
        (!tls_0.field_1073c || (((CompileState *)tls_0.field_dd24)->func->flags_fc & 0x40000)))
        return sym->func->size;
    return node->field_bb;
}
