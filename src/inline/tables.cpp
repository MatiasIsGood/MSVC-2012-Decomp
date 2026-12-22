// Construction of parameter comparison tables and maximum loop size analysis.
#include "fleet/tuple_s012.h"
#include "accessors.h"

CHECKED_READ(child1n)

struct tagFUNC;
extern int NoCodeGenPass;
extern void *__fastcall getmem(unsigned flags, unsigned bytes);

// The public symbol spells the array bound PAY0A@ (old compiler); cl 17.00 emits
// PAY09 for [10], so name the compiled symbol after its address.
#define InlNewParamCmpTable sub_101a2de0

#pragma pack(push, 1)
struct tagPARAMCMP {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
    tagPARAMCMP (*child2)[10];
    tagPARAMCMP (*child1)[10];
    char rest[15];
};
#pragma pack(pop)

struct tagPARAMCMPLIST {
    char pad_0[0x14];
    unsigned short child2n;
    unsigned short child1n;
    tagPARAMCMP sample;
};

// @ 0x101a2de0 open 58% layout: whole body present; the profiled cold blocks that build the two children are placed away from the main loop
tagPARAMCMP (*__fastcall InlNewParamCmpTable(tagPARAMCMPLIST *list, unsigned short n))[10]
{
    unsigned flags = NoCodeGenPass ? 4 : 0x12;
    tagPARAMCMP (*out)[10] = (tagPARAMCMP (*)[10])getmem(flags, n * 0x1f);
    char *dst = (char *)out;
    const char *src = (const char *)&list->sample;
    unsigned short left = n;
    while (left) {
        unsigned long k;
        for (k = 0; k < 0x1f; ++k)
            dst[k] = src[k];
        tagPARAMCMP *e = (tagPARAMCMP *)dst;
        if (list->child2n) {
            e->child2 = InlNewParamCmpTable(list, list->child2n);
            e->f0 = list->child2n;
        }
        if (Read_child1n(list)) {
            e->child1 = InlNewParamCmpTable(list, Read_child1n(list));
            e->f4 = Read_child1n(list);
        }
        dst += 0x1f;
        --left;
    }
    return out;
}

struct LoopTls {
    char pad[0x123f4];
    int flag;
};
extern __declspec(thread) LoopTls tls_123f4;

// @ 0x10084790 open layout: whole body present; the build keeps the candidate list in different registers and orders the two TLS tests differently
unsigned char __fastcall InlGetMaxLoopSize(tagFUNC *f)
{
    unsigned char best = 0;
    void *b = *(void **)((char *)f + 0xc);
    if (!b || *(int *)((char *)b + 8))
        return best;
    void *first = *(void **)((char *)b + 0x18);
    void *cur = *(void **)((char *)b + 0x14);
    void *end = *(void **)first;
    if (cur == end)
        return best;
    unsigned char depth = 0;
    do {
        void *x = *(void **)((char *)cur + 0x1c);
        void *e = *(void **)((char *)x + 4);
        if (e != *(void **)((char *)cur + 0x20)) {
            if (*(unsigned char *)((char *)e + 0xd) & 1) {
                ++depth;
                if (depth > (unsigned char)(&tls_123f4)->flag)
                    best = depth;
            }
        }
        cur = *(void **)((char *)cur + 4);
    } while (cur != end);
    return best;
}
