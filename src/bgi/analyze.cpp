// Analysis passes.
// build: ltcg
#include "fleet/bgi_main.h"

struct tagSYMBOL;
struct tagTUPLIST;

// @ 0x101c3c20 open other: needs the symbol appearance walk
void __fastcall AnalyzeInit(tagSYMBOL *sym) { (void)sym; }

// @ 0x101c3d20 open other: needs the intrinsic appearance walk
void __fastcall AnalyzeIntrinsic(tagFUNC *fn, Tuple *t, Tuple **a, Tuple **b)
{ (void)fn; (void)t; (void)a; (void)b; }

// @ 0x101c4960 open other: needs the unsafe symbol marking walk
void __fastcall BGIMarkUnsafeSymbols(tagFUNC *fn, Tuple *t, Tuple *t2)
{ (void)fn; (void)t; (void)t2; }
