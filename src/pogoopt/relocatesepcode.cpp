// build: ltcg
// Moving the blocks that belong to other code segments behind the function, one run of blocks per segment.
#include <string.h>
#include "tuple.h"

#pragma intrinsic(strcmp)

struct tagSYMBOL { char pad_0[4]; char *name; char pad_8[0xc - 8]; tagSYMBOL *segment; };
struct tagBLOCK { tagBLOCK *next; tagBLOCK *prev; char pad_8[0x1c - 8]; Tuple *first; Tuple *last; };
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; };
// The blocks of one segment, listed in both directions.
struct POGOSEGNODE { tagBLOCK *block; POGOSEGNODE *next; POGOSEGNODE *prev; };
struct tagPOGOSEPCODE { tagSYMBOL *seg; int field_4; POGOSEGNODE *blocks; tagPOGOSEPCODE *next; };
struct PogoOptState { char pad_0[0x107f4]; int separated; };

void __fastcall PogoOptMoveBlock(tagBLOCK *, tagBLOCK *, tagFUNC *, int);
char *__fastcall PogoOptExtractSegName(tagSYMBOL *, int);
tagSYMBOL *__fastcall extract_base_text_segm(tagSYMBOL *);
unsigned long __fastcall newkey();
tagSYMBOL *__fastcall newseg(const char *name, char *attributes, unsigned long key, int, int);
tagSYMBOL *__fastcall seginit(tagSYMBOL *);
tagSYMBOL *__fastcall symadd(tagSYMBOL *, int);
extern char g_10016728[];                                 // the attributes of a separated code segment
extern __declspec(thread) PogoOptState tls_8;             // the thread's state from offset 8 on

// This walk preserves edx, in which the caller keeps the function.
__declspec(noinline) Tuple *__fastcall Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

// @ 0x10215630 open 87% other: with `frame align on; conv ?PogoOptMoveBlock@@YIXPAUtagBLOCK@@0PAUtagFUNC@@H@Z dead=2; reg t274 eax; reg t278 edx; reg t280 ecx` only the first loop differs: the original tests at its top without a second copy of the test in front
void __fastcall PogoOptRelocateSepCode(tagFUNC *func, tagPOGOSEPCODE *sep)
{
    tagBLOCK *last = func->graph->last->prev;
    for (;;) {
        if (Tuple::FindNextInstr(last->first))
            break;
        last = last->prev;
    }
    tagSYMBOL *base = extract_base_text_segm(func->symbol->segment);
    tagBLOCK *firstMoved = 0;
    for (; sep; sep = sep->next) {
        char *name = PogoOptExtractSegName(sep->seg, 1);
        if (strcmp(name, base->name) == 0)
            continue;
        POGOSEGNODE *node = sep->blocks;
        while (node->next)
            node = node->next;
        tagBLOCK *b = node->block;
        if (!firstMoved)
            firstMoved = b;
        if (b != last) {
            PogoOptMoveBlock(last, b, func, 1);
            last = b;
        }
        Tuple *pragma = Tuple::MakePragma(0x59f);
        tagSYMBOL *seg = newseg(name, g_10016728, newkey(), 0, 0);
        seginit(seg);
        pragma->field_28 = (int)symadd(seg, 0);
        Tuple::InsertAfter(b->prev->last, pragma);
        PogoOptState *state = &tls_8;
        __assume(state != 0);                   // keeps the address in a register of its own
        ++state->separated;
        for (node = node->prev; node; node = node->prev) {
            b = node->block;
            PogoOptMoveBlock(last, b, func, 1);
            last = b;
        }
    }
}
