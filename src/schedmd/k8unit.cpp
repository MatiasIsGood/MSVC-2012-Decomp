// K8 unit selection. Reject a busy unit or an instruction that cannot share the cycle.
#include "tuple.h"

struct tagDAGNODE {
    char field_0[0x1c];
    Tuple *atom;                    // 0x1c
    char field_20[0x3e - 0x20];
    unsigned short func_unit;       // 0x3e
};

struct FuncUnit {
    short limit;
    short field_2;
    int field_4;
    int avail;
};

extern __declspec(thread) FuncUnit tls_11c00[];
extern __declspec(thread) int tls_11c4c;
extern __declspec(thread) int tls_11444;
extern __declspec(thread) int tls_1144c;
extern __declspec(thread) int tls_11c50;

int SchmdTupRequiresSeparaterResource(Tuple *t);

// @ 0x100e5950 forced 0,3,4,2,5,6,7,8,1; counts entry=1000 fill; speed off
short __fastcall SchmdGetK8FuncUnit(tagDAGNODE *node, tagDAGNODE **, int bias)
{
    unsigned short unit = node->func_unit;
    const FuncUnit &resource = tls_11c00[unit];
    if (resource.avail >= resource.limit)
        return -1;
    if (SchmdTupRequiresSeparaterResource(node->atom)) {
        int count = tls_11c4c;
        if (count && (tls_11444 - count + bias) % 4 != 2 &&
            (unsigned)(tls_1144c - tls_11c50) < 100)
            return -1;
    }
    return unit;
}
