// InterProceduralCrossPointer::MarkDoublePointers (ip-crosspointer.obj): numbers the
// cross-pointer nodes of a function; the return value is how many were numbered.
// The build was profiled, so most of the tuple-buffer walk sits in the cold area.
#include "fleet/tuple_s083.h"
#include "accessors.h"

struct tagBV;
struct tagFUNC;
struct IPNode;
struct LoptNode;

CHECKED_READ(field_58)

#pragma pack(push, 1)
struct BottomUpInformation {
    bool __thiscall get_ipIsNoReturn();
};
struct CallGraphNodeData {
    unsigned char pad_0[0x50];
    BottomUpInformation bui;               // 0x50
};
struct tagSYMBOL {
    unsigned char pad_0[0x20];
    unsigned char field_20;                // 0x20
    unsigned char pad_21[0x30 - 0x21];
    IPNode *field_30;                      // 0x30
    unsigned char field_34;                // 0x34
    unsigned char pad_35[0x3b - 0x35];
    unsigned field_3b;                     // 0x3b
    unsigned char pad_3f[0x58 - 0x3f];
    CallGraphNodeData *field_58;           // 0x58
};
struct IPNode {
    IPNode *field_0;                       // 0x00
    union {
        IPNode *field_4;                   // 0x04  next node of a chain
        int kind_4;                        // 0x04  kind word, low byte is the kind
    };
    unsigned char field_8;                 // 0x08
    unsigned char pad_9[3];
    IPNode *field_c;                       // 0x0c
    IPNode *field_10;                      // 0x10
    unsigned char pad_14[0x08];
    Tuple *field_1c;                       // 0x1c
    unsigned char pad_20[0x04];
    IPNode *field_24;                      // 0x24
    unsigned char pad_28[0x04];
    IPNode *field_2c;                      // 0x2c
    IPNode *field_30;                      // 0x30
    int field_34;                          // 0x34
    int field_38;                          // 0x38
    unsigned char pad_3c[0x64 - 0x3c];     // one entry of the tuple buffer
};
struct IPOuter {
    IPNode *field_0;                       // 0x00
    IPNode *field_4;                       // 0x04
};
struct tagFUNC {
    tagSYMBOL *field_0;                    // 0x00
    unsigned char pad_4[4];
    IPOuter *field_8;                      // 0x08
    unsigned char pad_c[0xe4 - 0xc];
    unsigned field_e4;                     // 0xe4
};
struct LoptNode {
    LoptNode *next;                        // 0x00
    IPNode *end;                           // 0x04
    unsigned char pad_8[4];
    IPNode entries[1];                     // 0x0c
};
struct LoptFuncState {
    unsigned char pad_0[0x10];
    LoptNode *field_10;                    // 0x10
};
#pragma pack(pop)

extern __declspec(thread) LoptFuncState *tls_1152c[];

namespace InterProceduralCrossPointer {
unsigned long __fastcall MarkDoublePointers(tagFUNC *func);
}

// @ 0x10135430 open 97% layout: profile block order hot/cold; TLS base split (add eax,8 / [eax+0x1152c]); chain registers swapped
unsigned long __fastcall InterProceduralCrossPointer::MarkDoublePointers(tagFUNC *func)
{
    if (!(func->field_e4 & 0x80000)) {
        tagSYMBOL *sym = func->field_0;
        if (sym->field_20 & 0x80)
            return 0;
        if (sym->field_34 == 4) {
            unsigned hasEntry = (sym->field_3b >> 15) & 1;
            __assume(hasEntry <= 1);
            if (hasEntry) {
                CallGraphNodeData *entry = Read_field_58(sym);
                if (entry->bui.get_ipIsNoReturn())
                    return 0;
            }
        }
    }
    IPNode *node = func->field_0->field_30;
    if (!node)
        return 0;
    if ((node->kind_4 & 0xff) == 6 || (node->kind_4 & 0xff) == 8) {
        IPNode *p = node->field_10;
        if (*(int *)((char *)p + 0xd) != 1)
            return 0;
        IPNode *q = *(IPNode **)((char *)p + 9);
        IPNode *r = (IPNode *)q->field_4;
        if (*(unsigned char *)((char *)r + 4) != 1 || *(int *)((char *)r + 0x10) != 8)
            return 0;

        unsigned long index = 0;
        Tuple *t = Tuple::FindNext((Tuple *)((IPOuter *)func->field_8)->field_0->field_1c, 0x17);
        if (!t)
            return 0;
        for (LoptNode *ln = tls_1152c[2]->field_10; ln; ln = ln->next) {
            for (IPNode *e = (IPNode *)((char *)ln + 0xc); e < ln->end;
                 e = (IPNode *)((char *)e + 0x64)) {
                if (e->field_8 != 0x10 && e->field_c == e) {
                    for (IPNode *m = e; m; m = m->field_10)
                        m->field_38 = index;
                }
            }
        }
        for (IPNode *n = (IPNode *)t->field_2c; n; n = n->field_4) {
            IPNode *s = (IPNode *)n->field_24;
            IPNode *u = (IPNode *)s->field_4;
            if (!u)
                continue;
            u = u->field_30;
            if (!u || *(unsigned char *)((char *)u + 4) != 7)
                continue;
            IPNode *v = u->field_10;
            if (!v)
                continue;
            if ((v->kind_4 & 0xff) == 7) {
                for (IPNode *m = (IPNode *)s->field_c; m; m = m->field_10)
                    m->field_38 = ++index;
            } else if ((v->kind_4 & 0xff) == 1 && (*(int *)((char *)v + 0x10) & 0x700)) {
                for (IPNode *m = v; m; m = m->field_10)
                    m->field_38 = ++index;
            }
        }
        return index;
    }
    return 0;
}
