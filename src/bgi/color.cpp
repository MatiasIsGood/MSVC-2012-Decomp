// Colouring and uncolouring of unsafe locals.
// build: ltcg
#include "fleet/bgi_main.h"

struct tagSYM;

// @ 0x101c5d20 open other: needs the address-taken walk
void __fastcall CheckFunctionAddressTaken(Tuple *t, Tuple *t2) { (void)t; (void)t2; }

// @ 0x101c59b0 open other: needs the fixup-symbol range-check logic
int __fastcall CanInsertRangeCheckForFixupSym(tagFUNC *fn, tagSYM *sym, Tuple *t, Tuple *t2, long long n)
{ (void)fn; (void)sym; (void)t; (void)t2; (void)n; return 0; }

// @ 0x101c5870 open other: needs the range-check logic
int __fastcall CanInsertRangeCheck(tagFUNC *fn, Tuple *t, Tuple *t2, long long n)
{ (void)fn; (void)t; (void)t2; (void)n; return 0; }

// @ 0x101c5ae0 open other: needs the symbol range-check logic
int __fastcall CanInsertRangeCheckForSym(tagFUNC *fn, tagSYM *sym, Tuple *t, Tuple *t2, long long n)
{ (void)fn; (void)sym; (void)t; (void)t2; (void)n; return 0; }

// @ 0x101c64c0 open other: needs the entry colouring walk
void __fastcall ColorOnEntry(tagFUNC *fn, _tag_NSYMLIST *a, _tag_NSYMLIST *b, _tag_NSYMLIST *c)
{ (void)fn; (void)a; (void)b; (void)c; }
