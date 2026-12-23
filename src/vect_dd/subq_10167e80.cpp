// @ 0x10167e80 open 17% partial: only the first validation block is written; the two long kind/sym/def chains, the 0x69/0x6a/0x62 reports and the cold-area copies are missing; profile-driven block order
// DataDependence::DD_RuntimeChecksParseSubscript (vect_dd.obj): validates the
// subscript term the vectorizer will guard at run time and reports a
// diagnostic when it cannot be used.
#include "tuple.h"

struct Subscript;
struct Term;
struct DataDependence;

struct Term {
    Term *next;                    // 0x00
    Tuple *field_4;                // 0x04
    void *field_8;                 // 0x08
    int field_c;                   // 0x0c
    int field_10;                  // 0x10
    int field_14;                  // 0x14
    int field_18;                  // 0x18
    unsigned char field_19;        // 0x19
    unsigned char field_1a;        // 0x1a
    unsigned char field_1b;        // 0x1b
};

struct Subscript {
    Subscript *next;               // 0x00
    Term *term;                    // 0x04
};

class DataDependence {
    static bool __fastcall DD_RuntimeChecksParseSubscript(Tuple *, Subscript *, int *, Tuple **, char *);
};

extern __declspec(thread) unsigned char tls_0[0x13000];
#define DIAG (*(void **)(tls_0 + 0xf5b0))

void __fastcall QueueVectorizationDiagnostic(void *, Tuple *, unsigned);

static bool __forceinline Report(Tuple *t, unsigned code)
{
    QueueVectorizationDiagnostic(DIAG, t, code);
    return false;
}

static bool __forceinline IsClean(Term *t)
{
    return t->field_18 == 0 && t->field_14 == 0 && t->field_10 == 0 && t->field_1b == 0;
}

bool __fastcall DataDependence::DD_RuntimeChecksParseSubscript(
    Tuple *owner, Subscript *sub, int *count, Tuple **subs, char *level)
{
    Term *term = sub->term;
    if (!IsClean(term))
        return Report(owner, 0x68);
    for (Term *n = term->next; n; n = n->next)
        if (!IsClean(n))
            return Report(owner, 0x67);
    if (term->field_8)
        return Report(owner, 0x66);
    *count = 0;
    *subs = (Tuple *)term->field_c;
    *level = (char)term->field_19;
    Tuple *t = term->field_4;
    if (!t)
        return true;
    Tuple *info = (Tuple *)owner->field_3c;
    if (t == (Tuple *)info->field_28)
        return true;
    return true;
}
