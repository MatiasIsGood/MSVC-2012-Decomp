#include "tuple.h"
#include "accessors.h"

CHECKED_READ(field_3c)

struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct Graph { tagBLOCK *first; };
struct tagFUNC { char field_0[8]; Graph *graph; };
struct Handler { char field_0[0x34]; tagFUNC *func; };
struct Funclet { int field_0; Handler *handler; };
typedef void (*Visitor)(tagFUNC *, Tuple *, Tuple *);

// @ 0x10051150 open 86% regalloc: spill visit and keep func in eax, context in ebx and kind in cl; nested still takes edi instead of a reload into ecx
void GSVisitAllAppearancesFwd(tagFUNC *func, Tuple *context, Tuple *t, Visitor visit)
{
    for (; t; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == 0x17 || !(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x579 && ((Funclet *)Read_field_3c(t))->handler->func) {
            tagFUNC *nested = ((Funclet *)Read_field_3c(t))->handler->func;
            GSVisitAllAppearancesFwd(nested, context, nested->graph->first->first, visit);
        } else if ((kind == 0x15 && t->opcode == 0x555) || t->opcode == 0x58d)
            GSVisitAllAppearancesFwd(func, context, t->inlineList, visit);
        visit(func, context, t);
    }
}
