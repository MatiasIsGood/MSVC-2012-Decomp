// Find the symbols overlaid on a stack location (stack.obj).
#include "internal.h"
#include "accessors.h"

CHECKED_READ(length)
CHECKED_READ(sym)

extern __declspec(thread) int tls_index;

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

struct OverlayNode {
    int start;                  // +0
    int length;                 // +4
    tagSYMLIST *syms;           // +8
    OverlayNode *next;          // +0xc
};

extern __declspec(thread) OverlayNode *tls_11500;

// @ 0x100914e0 open 79% regalloc: the original keeps the symbol in ebx, the begin offset in esi, the size in edi and the scanned node in eax; this compiler assigns edx/ebx/edi/ecx to those values instead. All /O and ltcg settings tried keep the difference.
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym)
{
    tagSYM *p = sym->field_c;
    int begin;
    if (p->byte_8 == 3)
        begin = p->field_2c;
    else
        begin = ((tagSYM *)p->field_4)->field_18;
    int size = p->field_24;
    for (OverlayNode *node = tls_11500; node; node = node->next) {
        int lo = node->start;
        if (begin >= lo + Read_length(node))
            break;
        if (lo >= begin + size)
            continue;
        tagSYMLIST *list = node->syms;
        for (tagSYMLIST *e = list; e; e = e->next)
            if (Read_sym(e) == p)
                return list;
        begin = p->field_2c;
        node = tls_11500;
    }
    return 0;
}
