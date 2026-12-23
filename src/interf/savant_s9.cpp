// build: /GS /Oi
// interf.obj: aliasing of exception-handling scopes (register allocation).
#include "tuple.h"
#include <string.h>

struct tagSYMBOL {
    char pad_0[0x34];
    unsigned char field_34;                          // 0x34
};

struct tagSYM {
    int field_0;                                     // 0x00
    tagSYMBOL *fe;                                   // 0x04
    unsigned char kind;                              // 0x08
    unsigned char flags;                             // 0x09
    unsigned char field_a;                           // 0x0a
    char field_b;                                    // 0x0b
    tagSYM *field_c;                                 // 0x0c
    tagSYM *field_10;                                // 0x10
    int field_14;                                    // 0x14
    Tuple *field_18;                                 // 0x18
    char field_1c[4];                                // 0x1c
    int field_20;                                    // 0x20
    char field_24[0x10];                             // 0x24
    int field_34;                                    // 0x34
    struct SymInfo *field_38;                        // 0x38
};

struct SymInfo {
    int field_0;                                     // 0x00
    int field_4;                                     // 0x04
    void *accesses;                                  // 0x08
    tagSYM *aliases;                                 // 0x0c
};

struct tagPAS {
    tagPAS *next;                                    // 0x00
    tagSYM *sym;                                     // 0x04
};

struct PasEntry {
    tagSYM *field_0;                                 // 0x00
    tagPAS *list;                                    // 0x04
    struct tagBV *field_8;                           // 0x08
    char field_c[8];                                 // 0x0c
    tagPAS *field_14;                                // 0x14
};

struct tagUSERSCOPELIST {
    void *syms;                                      // 0x00
    tagUSERSCOPELIST *next;                          // 0x04
};

struct tagBV;

struct ThreadState {
    char pad_0[0xec28];
    PasEntry *pas;                                   // 0xec28
    tagSYM *field_ec30;                              // 0xec30
};

extern __declspec(thread) ThreadState tls_0;

void SbvSetBit(tagBV *, unsigned long);
void SymSetAddrTaken(tagSYM *);
tagUSERSCOPELIST *ItfPushNestedLocals(tagUSERSCOPELIST *, Tuple *);
int ItfSymIsInScopes(tagUSERSCOPELIST *, tagSYM *);

// @ 0x1018acd0 open 91% regalloc: t is edi where the original has ebx (the operand cursor takes ebx), the scopes list is spilled, and the profile's cold blocks stand in line. Found on an earlier version (90%, ichxorya): a guessed profile (counts, main loop left unrotated by bi@9.0=0:0:0), speed off, scopes in ecx and depth in eax give the original's head and tail of the loop; the original loads last again only after the dst loop and after the call
void __fastcall ProcessEhAliasing(Tuple *first, Tuple *last, int, int doSrc, int flag, int doScopes)
{
    int depth = 0;
    tagUSERSCOPELIST *scopes = 0;
    int isLabelEnd = last && last->kind == KIND_LABEL;
    Tuple *t = first;
    while (t != last) {
        if (isLabelEnd && t->kind == KIND_LABEL) {
            Tuple *p = t->dst;
            while (p && p != last)
                p = p->next;
            if (p == last)
                return;
        }
        if (doScopes) {
            if (t->opcode == 0x598) {
                if (t->field_28) {
                    ++depth;
                    scopes = ItfPushNestedLocals(scopes, t);
                }
            } else if (t->opcode == 0x599) {
                if (t->field_28 && depth > 0) {
                    --depth;
                    scopes = scopes->next;
                }
            }
        }
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (doSrc) {
            for (Tuple *s = t->src; s; s = s->next) {
                tagSYM *sym;
                switch (s->kind) {
                case 3: sym = s->sym; break;
                case 5: sym = s->indirectSym; break;
                default: continue;
                }
                if (!sym || sym->kind == 3)
                    continue;
                if (doScopes && ItfSymIsInScopes(scopes, sym))
                    continue;
                if (sym->field_c->fe && sym->field_c->fe->field_34 != 4) {
                    if (sym->field_c->field_10)
                        SymSetAddrTaken(sym);
                    else
                        sym->flags |= 2;
                }
                if (!flag) {
                    char *state = (char *)&tls_0 + 8;
                    __assume(state != 0);
                    SbvSetBit(*(tagBV **)(state + 0xec10), sym->field_c->field_20);
                }
                for (tagSYM *p = sym->field_c; p; p = p->field_10)
                    if (!flag)
                        p->field_a |= 1;
            }
        }
        for (Tuple *d = t->dst; d; d = d->next) {
            tagSYM *sym;
            switch (d->kind) {
            case 2: sym = d->sym; break;
            case 6: sym = d->indirectSym; break;
            default: continue;
            }
            if (!sym || sym->kind == 3)
                continue;
            if (doScopes && ItfSymIsInScopes(scopes, sym))
                continue;
            if (sym->field_c->fe && sym->field_c->fe->field_34 != 4) {
                if (sym->field_c->field_10)
                    SymSetAddrTaken(sym);
                else
                    sym->flags |= 2;
            }
        }
        t = t->next;
    }
}

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagPAS *AddToPas(tagPAS *, tagSYM *, int);
char *getmem(unsigned, unsigned);

// @ 0x10052240 open 87% regalloc: the thread block and the entry pointer spill (frame 0x34 against 0x30), so the two scans and the pas merge use other registers. Found on an earlier version (82%): the original addresses the table as [table + index], ours as [index + table]; pass in ecx gives the original's code up to the first table access; cse off at both reads of sources together brings back its second load of the table
void __fastcall ComputeDefAliasesClosure(unsigned first, unsigned last)
{
    unsigned changed;
    unsigned pass = 0;
    do {
        changed = 0;
        if (first < last) {
            unsigned count = last - first;
            unsigned i = first;
            do {
                if (tls_0.pas[i].field_8) {
                    tagSYM *aliases = tls_0.pas[i].field_0->field_38->aliases;
                    tagSBVNEXTPOS pos;
                    for (unsigned bit = SbvNextEx(tls_0.pas[i].field_8, &pos); bit != (unsigned)-1;
                         bit = SbvNextEx(0, &pos)) {
                        if (bit < first) {
                            if (pass == 0) {
                                tagPAS *old = tls_0.pas[i].list;
                                tls_0.pas[i].list = AddToPas(old, tls_0.field_ec30, 8);
                                if (tls_0.pas[i].list != old)
                                    changed = 1;
                            }
                            continue;
                        }
                        for (tagPAS *p = tls_0.pas[bit].list; p; p = p->next) {
                            tagSYM *sym = p->sym;
                            tagPAS *old = tls_0.pas[i].list;
                            tagPAS *list = old;
                            if (sym->kind != 10 && sym->kind != 11) {
                                while (list && list->sym != sym)
                                    list = list->next;
                                if (!list) {
                                    list = (tagPAS *)getmem(8, 8);
                                    list->sym = sym;
                                    list->next = old;
                                }
                            }
                            tls_0.pas[i].list = list;
                            if (tls_0.pas[i].list != old) {
                                changed = 1;
                                if (sym->kind == 14 && aliases && aliases != sym->field_c)
                                    sym->field_c->field_34 = (int)AddToPas((tagPAS *)sym->field_c->field_34,
                                                                          aliases, 8);
                            }
                        }
                    }
                }
                ++i;
            } while (--count);
        }
        ++pass;
    } while (changed);
    if (first < last) {
        unsigned count = last - first;
        unsigned i = first;
        do {
            if (tls_0.pas[i].field_14)
                for (tagPAS *p = tls_0.pas[i].list; p; p = p->next)
                    if (p->sym->flags & 2)
                        p->sym->flags |= 4;
            ++i;
        } while (--count);
    }
}

extern const char g_10003a18[];
extern const unsigned short g_100194a0[];

__declspec(noreturn) void assert(const unsigned short *, int);
int our_ltoa(long number, char *out, int capacity, int unused);
unsigned SSGetPASIndex(tagSYMBOL *sym);
long ItfManagedGetObjectFieldOffset(Tuple *t);
int MscCorObjectAccessIntrin(unsigned short op);

static __forceinline void FormatNumber(long number, char *out, int capacity)
{
    char digits[32];
    digits[0] = 0;
    char *end = digits + 1;
    unsigned long magnitude = number;
    if (number < 0) {
        *out++ = '-';
        --capacity;
        magnitude = -magnitude;
    }
    do {
        *end++ = g_10003a18[magnitude % 10];
        magnitude /= 10;
    } while (magnitude);
    if (capacity < end - digits)
        assert(g_100194a0, 0x342);
    while ((*out = *--end) != 0)
        ++out;
}

// @ 0x10055b00 open 90% regalloc: t is edi where the original has edx, len is esi where it has edi, and the profile's cold blocks stand in line
int __fastcall GetShapeAndOffset(Tuple *t, char *buf, unsigned *len, long *offset, int *shape)
{
    char text[32];
    long firstShape;
    long secondShape;
    int isRegFirst;
    int isRegSecond;

    // Kinds 1 and 2 (a register operand) get a shape of their own; the rest are handled below.
    if (((1 << t->kind) & 6) != 0) {
        tagSYM *sym = t->sym;
        Tuple *def = sym->field_18;
        if (!def) {
            if (!(sym->flags & 8))
                return 0;
            ++*shape;
            FormatNumber(sym->field_38->field_4, text, 0x32);
            unsigned n = strlen(text);
            if (*len + 1 + n >= 0x1ff)
                return 0;
            buf[(*len)++] = 'S';
            memcpy(buf + *len, text, n);
            *len += n;
            return 1;
        }
        switch (def->opcode) {
        case 0x514:
            if (((1 << def->dst->type.BaseType()) & 0x1e) == 0)
                return 0;
            if (((1 << def->src->type.BaseType()) & 0x1e) == 0)
                return 0;
            if (((unsigned short)def->dst->type.bits & 0xfff) <
                ((unsigned short)def->src->type.bits & 0xfff))
                return 0;
            return GetShapeAndOffset(def->src, buf, len, offset, shape);
        case 0x52d:
            if (def->src->kind == 7)
                return 0;
            // falls into the general case
        case 0x52c:
        case 0x52e:
        case 0x553: {
            if (def->opcode == 0x553 && !MscCorObjectAccessIntrin(def->intrinNum))
                return 0;
            if (def->kind == 0x12) {
                secondShape = (int)ItfManagedGetObjectFieldOffset(def);
                if (secondShape == -1)
                    return 0;
                firstShape = 0;
                if (!GetShapeAndOffset(def->src->sym->field_18->src, buf, len, &firstShape, shape))
                    return 0;
                *offset = secondShape + firstShape;
                return 1;
            }
            Tuple *s = def->src;
            firstShape = 0;
            isRegFirst = s->kind == 7;
            if (!GetShapeAndOffset(s, buf, len, &firstShape, shape))
                return 0;
            Tuple *n = s->next;
            secondShape = 0;
            isRegSecond = n->kind == 7;
            if (!GetShapeAndOffset(n, buf, len, &secondShape, shape))
                return 0;
            if (def->opcode == 0x52c) {
                *offset = firstShape + secondShape;
                if ((isRegFirst | isRegSecond) != 0)
                    return 1;
                if (*len == 0x1ff)
                    return 0;
                buf[(*len)++] = '+';
                return 1;
            }
            if (def->opcode == 0x52d) {
                *offset = firstShape - secondShape;
                if ((isRegFirst | isRegSecond) != 0)
                    return 1;
                if (*len == 0x1ff)
                    return 0;
                buf[(*len)++] = '-';
                return 1;
            }
            if ((isRegFirst | isRegSecond) != 0) {
                *offset = firstShape * secondShape;
                if ((isRegFirst & isRegSecond) != 0) {
                    if (*len == 0x1ff)
                        return 0;
                    buf[(*len)++] = '*';
                    return 1;
                }
            } else if ((firstShape | secondShape) != 0) {
                return 0;
            }
            our_ltoa(isRegFirst ? firstShape : secondShape, text, 0x32, 0);
            unsigned m = strlen(text);
            if (*len + 1 + m >= 0x1ff)
                return 0;
            buf[(*len)++] = 'C';
            memcpy(buf + *len, text, m);
            *len += m;
            if (*len == 0x1ff)
                return 0;
            buf[(*len)++] = '*';
            return 1;
        }
        default:
            return 0;
        }
    } else {
        if (t->kind == 7) {
            *offset = t->field_28;
            return 1;
        }
        if (t->kind == 3) {
            int pas = (int)SSGetPASIndex(t->sym->field_c->fe);
            our_ltoa(pas, text, 0x32, (int)t->sym);
            unsigned n = strlen(text);
            if (*len + 1 + n >= 0x1ff)
                return 0;
            buf[(*len)++] = 'A';
            memcpy(buf + *len, text, n);
            *len += n;
            return 1;
        }
        return 0;
    }
}






