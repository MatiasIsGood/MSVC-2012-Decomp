// build: ltcg /Ob1
// Finds the parameters that a function hands on unchanged to the functions it calls.
#include "partial_inline.h"

int MscNumFormalParameters(tagSYMBOL *);
tagSYM *SSGetBESym(tagSYMBOL *);
int InlParamBasedSrc(Tuple *, Tuple *, tagSYM **, int *);
int PogoInlineGetSymParamNumber(Tuple *, tagSYM *, tagSYM *);
void PogoInlineSetParamMapping(tagCALLGRAPHNODE *, unsigned long, unsigned long, unsigned long, unsigned long);
void PogoInlineMarkDataAddrParam(tagCALLGRAPHNODE *, unsigned long, unsigned long);

enum { KIND_REGISTER = 1, KIND_VARIABLE = 2, KIND_DATAADDR = 3 };
static __forceinline int IsKindIn(Tuple *t, int kinds) { return 1 << t->kind & kinds; }
static __forceinline tagPROBEINFO *Kept(tagPROBEINFO *info) { __assume(info != 0); return info; }

// The called function, when it is known and its body can be read.
static __forceinline tagCALLGRAPHNODE *CalledNode(tagCALLGRAPHNODE *caller, tagPROBEINFO *info)
{
    if (info->callSiteId < 1 || info->callSiteId >= caller->data->callees)
        return 0;
    tagSYMBOL *symbol = caller->data->symbols[info->callSiteId - 1];
    if (!symbol || !Bit(symbol->bits, 15))
        return 0;
    return symbol->node;
}

// @ 0x10211df0 open 91% regalloc: the node and the info stand in other registers and slots
void PogoInlineTryDirectSubstParams(tagFUNC *func)
{
    tagCALLGRAPHNODE *node = func->sym->node;
    if (!node->data->callees)
        return;
    int params;
    Tuple *entry;
    tagSYM *result;
    if (node->data->first) {
        params = MscNumFormalParameters(func->sym);
        entry = Tuple::FindNext(func->blocks->first->first, KIND_ENTRY);
        result = func->result ? SSGetBESym(func->result) : 0;
    }
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR) || t->kind != KIND_CALL)
            continue;
        tagPROBEINFO *info = t->probe;
        if (!info)
            continue;
        tagCALLGRAPHNODE *callee = CalledNode(node, info);
        if (!callee || (callee->field_fe & 1) || !(callee->flags & 0x2000))
            continue;
        int number = 0;
        for (Tuple *arg = t->src->next; arg; arg = arg->next) {
            if (!IsKindIn(arg, 1 << KIND_REGISTER | 1 << KIND_VARIABLE) || !arg->sym->definition)
                continue;
            Tuple *definition = arg->sym->definition;
            if (definition->opcode != OP_ASSIGN && definition->opcode != OP_CONVERT)
                continue;
            if (definition->src->kind == KIND_DATAADDR)
                PogoInlineMarkDataAddrParam(node, info->callSiteId - 1, number);
            else if (node->data->first
                && IsKindIn(arg->sym->definition->src, 1 << KIND_REGISTER | 1 << KIND_VARIABLE)) {
                tagSYM *source;
                int offset;
                if (InlParamBasedSrc(arg->sym->definition->src, arg->sym->definition, &source, &offset)
                    && (source->owner->field_8 & 0x20000000))
                    PogoInlineSetParamMapping(node, info->callSiteId - 1, params, number,
                                              PogoInlineGetSymParamNumber(entry, source, result));
            }
            number++;
        }
    }
}
