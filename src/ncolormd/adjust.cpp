// Moving one much used value of the several-block list ahead, so that it gets its register before the one-block values.
#include "tuple.h"

struct tagNCOLLIFETIME {
    tagNCOLLIFETIME *next;       // 0x0
    tagSYM *sym;                 // 0x4
    char field_8[0x40];
    int priority;                // 0x48
};
struct FuncState {
    char field_0[0xe4];
    unsigned char field_e4;
};
extern __declspec(thread) FuncState *tls_dccc;

// lists: the six lists of NColPrioritizeCandidates; 2 holds integers and pointers that live in one block, 3 those that
// live in several. The best value of list 3 goes to the front of list 2 when its priority is more than 16 times the best
// one there. Nothing moves when the function has no loop.
// @ 0x10185150 open 84% regalloc: whole body. With c2force cse L15 off (the priority read again, not shared), the original's block order, reg lists#1 eax, beforeFound#1 eax and beforeFound#2 edi it has the original's 165 bytes; left is which registers hold before (edx there) and the later pieces of beforeFound, and the order of two stores
void __fastcall NColMdAdjustPriority(tagNCOLLIFETIME **lists, unsigned maxDepth)
{
    int best = 1;
    tagNCOLLIFETIME *life = lists[2];
    tagNCOLLIFETIME *beforeFound = 0;
    tagNCOLLIFETIME *found = 0;
    if (!maxDepth || (tls_dccc->field_e4 & 0x80))
        return;
    for (; life; life = life->next)
        if (life->priority > best)
            best = life->priority;
    best <<= 4;
    tagNCOLLIFETIME *before = 0;
    for (life = lists[3]; life; before = life, life = life->next) {
        if (!(((unsigned char *)life->sym)[9] & 2) && life->priority > best) {
            best = life->priority;
            beforeFound = before;
            found = life;
        }
    }
    if (found) {
        if (beforeFound)
            beforeFound->next = found->next;
        else
            lists[3] = found->next;
        found->next = lists[2];
        lists[2] = found;
    }
}
