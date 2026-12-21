// Count aliases propagated through an operand tree. A disallowed
// address counts as two so the caller cannot treat it as unique.
#include "tuple.h"

struct tagBV {
    tagBV *nextFree;
    signed char pool;
};

struct tagSYM {
    unsigned field_0;
    tagSYMBOL *fe;
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[8];
    Tuple *def;
};

struct tagINTR_INFO {
    unsigned __int64 flags;
    char pad_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];

extern __declspec(thread) int tls_123f4;
int MscCorManagedMemAccessIntrin(unsigned short);
tagSYM *ItfCheckForMBarg(Tuple *);
void ItfMarkParamDeref(tagSYM *);

// @ 0x100d1bc0 open 87% layout: the managed intrinsic and nested operand cases are split into cold blocks
int GetSymsAliased(tagSYM *sym, tagSYM **out, int allow)
{
    int count = 0;
    Tuple *def = sym->def;
    if (def->kind == 0xe || def->opcode == 0x53d)
        return 0;
    if (def->kind == 0x12) {
        if (tls_123f4 && MscCorManagedMemAccessIntrin(def->intrinNum)) {
            def = def->src->sym->def;
        } else {
            if (Intrin_attrs[def->intrinNum].flags & 0x10000)
                return GetSymsAliased(def->src->sym, out, allow);
            if (Intrin_attrs[def->intrinNum].flags & 0x20000)
                return GetSymsAliased(def->src->next->sym, out, allow);
            if (def->intrinNum == 0xdf) {
                tagSYM *arg = ItfCheckForMBarg(def);
                if (arg) {
                    *out = arg;
                    return 1;
                }
            }
            return 0;
        }
    }
    switch (def->opcode) {
    case 0x50d:
    case 0x514:
    case 0x52c:
        break;
    case 0x52d: {
        Tuple *rhs = def->src->next;
        if (rhs->kind != 7 || (rhs->field_28 | rhs->field_2c))
            allow = 0;
        break;
    }
    default:
        allow = 0;
    }
    for (Tuple *src = def->src; src; src = src->next) {
        if (src->operandFlags & 0x80)
            continue;
        if (src->kind == 3) {
            if (!allow && (src->sym->flags & 2)) {
                count += 2;
            } else {
                *out = src->sym->base;
                ++count;
            }
        } else if (src->kind == 5) {
            Tuple *inner = src->src;
            if (((1u << (inner->kind & 31)) & 6) && inner->sym->def)
                count += GetSymsAliased(inner->sym, out, allow);
        } else if (((1u << (src->kind & 31)) & 6) && src->sym->def) {
            count += GetSymsAliased(src->sym, out, allow);
        } else if (src->kind == 2) {
            ItfMarkParamDeref(src->sym);
        }
    }
    return count;
}
