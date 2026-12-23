#include "peepdecls.h"

struct tagMOD35c { char pad[0x35c]; unsigned short field_35c; };

int __fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
int __fastcall ItfUseInRange(Tuple *, Tuple *, Tuple *);
int __fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
int __fastcall PpSsaNotUseCarryOverflow(Tuple *, Tuple *, int);
void __fastcall MoveBefore(Tuple *, Tuple *);

// @ 0x1007ff90 open 61% partial: the src/next/reg validations, dst def-use lookup and def chain are reconstructed; the opcode dispatch handlers and most rewrite tails are not
int __fastcall PpSsaTest(Tuple *t, Tuple **out)
{
    int prev = 0;
    if (tls_state.mode == 1)
        return 0;

    Tuple *src = t->src;
    if (src->kind != 1)
        return 0;
    if (!src->reg)
        return 0;
    if (src->reg->kind != 1)
        return 0;
    Tuple *d = src->next;
    if (d->kind != 1)
        return 0;
    if (!d->reg)
        return 0;
    if (d->reg->kind != 1)
        return 0;
    if (d->reg->number != src->reg->number)
        return 0;
    unsigned char k = src->kind;
    if (((1u << k) & 6) == 0 && ((1u << k) & 0x60) == 0)
        return 0;
    if (k == 1 && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->number] & 4))
        return 0;
    if (!src->prev)
        return 0;

    Tuple *dst = t->dst;
    unsigned idx = dst->field_14 >> 2;
    if (tls_state.defUses[idx].count != 1)
        return 0;
    Tuple *use = (Tuple *)tls_state.defUses[idx].list[0].use;
    if (!use)
        return 0;

    Tuple *defOut;
    Tuple *def = PpSsaFindDef(src, &defOut);
    if (!def)
        return 0;

    if (def->opcode == 0x75 || def->opcode == 0xf7) {
        if (!def->src->next)
            return 0;
        if (!ItfUseInRange(def->dst, src->prev, defOut))
            return 0;
        tagSYM *sym = (tagSYM *)((char *)tls_state.symTable + 0x89e4);
        Tuple *interf = FindDstRegInterf(def, sym);
        unsigned ix = interf->field_14 >> 2;
        if (tls_state.defUses[ix].count != 0)
            return 0;
        MoveBefore(src, def);
        interf = FindDstRegInterf(def, sym);
        ix = interf->field_14 >> 2;
        Tuple *saved = interf;
        if (tls_state.defUses[ix].count != 0)
            return 0;
        interf = FindDstRegInterf(src, sym);
        PpSsaTupReplaceSpecificDst(def, interf, saved);
        *out = src->next;
        PpSsaTupRemove(src);
        return 1;
    }

    if (!PpSsaNotUseCarryOverflow(t, dst, prev))
        return 0;
    unsigned char cc = CCPTupCondcode(use);
    if (cc == 1) {
        prev = 1;
        if (def->field_2c != t->field_2c)
            return 0;
        unsigned tval = t->type & 0xfff;
        if ((def->type & 0xfff) != tval) {
            Tuple *def2Out;
            Tuple *def2 = PpSsaFindDef(def->src, &def2Out);
            int hit = 0;
            if (def2) {
                unsigned op2 = def2->opcode;
                if (op2 == 0x11f || op2 == 0x126 || op2 == 0x2b2 || (op2 > 0x122 && op2 <= 0x124))
                    hit = 1;
            }
            if (!hit) {
                Tuple *n = def->src->next;
                if (n->kind != 7 || (unsigned)n->reg >= (tval << 3))
                    return 0;
                if (prev != 1 && ((tagMOD35c *)tls_state.p850)->field_35c != 1)
                    return 0;
            }
        }
        unsigned op = def->opcode;
        if (op == 0x13b)
            return 0;
        if (op != 0x15b && op != 0x15c && op != 0x15d) {
            if (!prev || (op != 0x160 && op != 0x161 && op != 0x162)) {
                if (op > 0x16d)
                    return 0;
                if (op != 0x16d && op != 3 && op != 0xa && op != 0x75 && op != 0xf7 && op != 0x169)
                    return 0;
            }
        }
    } else if (cc == 2) {
        Tuple *def2 = PpSsaFindDef(def->src, &defOut);
        if (!def2)
            return 0;
    } else {
        prev = 0;
    }
    if (t->opcode == 0x2b5) {
        Tuple *s = t->src;
        if (s->kind != 1)
            return 0;
        if (!s->reg)
            return 0;
        if (s->reg->kind != 1)
            return 0;
        Tuple *dd = s->next;
        if (dd->kind != 1)
            return 0;
        if (!dd->reg)
            return 0;
        if (dd->reg->kind != 1)
            return 0;
        if (dd->reg->number != s->reg->number)
            return 0;
        tagSYM *sym2 = (tagSYM *)((char *)tls_state.symTable + 0x89e4);
        Tuple *interf = FindDstRegInterf(t, sym2);
        unsigned ix2 = interf->field_14 >> 2;
        if (tls_state.defUses[ix2].count != 0)
            return 0;
        if (ItfUseOrDefInRange(t, s->prev, s->dst))
            return 0;
        if (ItfUseOrDefInRange(use, s->prev, s->dst))
            return 0;
        MoveBefore(s, t);
        Tuple *endP = use->prev->next;
        Tuple *q = def->next;
        while (q != endP) {
            Tuple *nx = q->next;
            if (q->flags & 1) {
                if (FindDstRegInterf(q, sym2))
                    return 0;
            }
            q = nx;
        }
    }
    return 0;
}
