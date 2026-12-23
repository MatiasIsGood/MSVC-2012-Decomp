// Analysis passes.
// build: ltcg
#include "fleet/bgi_main.h"

struct tagSYMBOL;
struct tagTUPLIST;

// @ 0x101c3c20 open other: needs the symbol appearance walk
void __fastcall AnalyzeInit(tagSYMBOL *sym) { (void)sym; }

// @ 0x101c4960 open other: needs the unsafe symbol marking walk
void __fastcall BGIMarkUnsafeSymbols(tagFUNC *fn, Tuple *t, Tuple *t2)
{ (void)fn; (void)t; (void)t2; }
