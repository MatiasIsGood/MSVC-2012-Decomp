// Avoid base registers that would require extra address encoding bytes.
#include "tuple.h"

struct tagSYM {
    char field_0[0x44];
    tagBV *antiPreference;
};

extern __declspec(thread) tagBV *tls_119c8, *tls_119cc, *tls_119d0;

static __forceinline bool usesBase(Tuple *address, Tuple *base)
{
    return address && ((1u << (address->kind & 31)) & 0x60) && address->src == base;
}

// @ 0x10069010 open 78% regalloc: the base and index checks and both preference updates are present. c2 gives the tuple arguments different registers and computes hasIndex with setne.
void __fastcall NColMdAddToPreferences(Tuple *t, Tuple *other, tagBV *)
{
    tagSYM *sym = t->sym;
    bool hasIndex, hasDisplacement = false;
    if (!sym)
        return;

    if (other->opcode == 0x114) {
        if (other->dst == t)
            return;
        Tuple *addr = other->src;
        if (addr->kind != 5)
            return;
        if (addr->src != t &&
            (addr->src || addr->dst != t || (addr->operandFlags & 15) != 1))
            return;
        hasIndex = addr->dst != 0;
        if (addr->field_38)
            hasDisplacement = true;
    } else if (other->opcode == 0x13b) {
        Tuple *addr = other->dst;
        if (!usesBase(addr, t)) {
            addr = other->src;
            if (!addr)
                return;
            if (!usesBase(addr, t)) {
                addr = addr->next;
                if (!usesBase(addr, t))
                    return;
            }
        }
        hasIndex = addr->dst != 0;
        if (addr->field_38)
            hasDisplacement = true;
    } else {
        return;
    }

    tagBV *pref = sym->antiPreference;
    if (!hasIndex) {
        if (!pref)
            pref = tls_119c8;
        else if (pref == tls_119cc)
            pref = tls_119d0;
    }
    if (!hasDisplacement) {
        if (!pref)
            pref = tls_119cc;
        else if (pref == tls_119c8)
            pref = tls_119d0;
    }
    sym->antiPreference = pref;
}
