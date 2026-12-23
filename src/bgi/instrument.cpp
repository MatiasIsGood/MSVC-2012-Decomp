// Instrumentation and check insertion.
// build: ltcg
#include "fleet/bgi_main.h"

// @ 0x101c81e0 open other: needs the write-check library walk
void __fastcall InsertWriteCheckLib(tagFUNC *fn, Tuple *t, Tuple *t2, Tuple *t3)
{ (void)fn; (void)t; (void)t2; (void)t3; }

// @ 0x101c7e80 open other: needs the BLK intrinsic walk
void __fastcall InsertWriteCheckBeforeBLKIntrinsic(tagFUNC *fn, Tuple *t) { (void)fn; (void)t; }

// @ 0x101c8c10 open other: needs the intrinsic replacement walk
void __fastcall ReplaceIntrinsicWithCall(tagFUNC *fn, Tuple *t) { (void)fn; (void)t; }

// @ 0x101c7d80 open other: needs the write-check walk
void __fastcall InsertWriteCheck(tagFUNC *fn, Tuple *t, Tuple *t2) { (void)fn; (void)t; (void)t2; }

// @ 0x101c7900 open other: needs the full write-check walk
void __fastcall InsertWriteCheck(tagFUNC *fn, Tuple *t, Tuple *t2, Tuple *t3)
{ (void)fn; (void)t; (void)t2; (void)t3; }

// @ 0x101c7f70 open other: needs the intrinsic write-check walk
void __fastcall InsertWriteCheckBeforeIntrinsic(tagFUNC *fn, Tuple *t) { (void)fn; (void)t; }

// @ 0x101c7460 open other: needs the indirect-call check walk
void __fastcall InsertIndirectCallCheck(tagFUNC *fn, Tuple *t) { (void)fn; (void)t; }

// @ 0x101c82d0 open other: needs the alloca instrumentation walk
void __fastcall InstrumentAlloca(tagFUNC *fn, Tuple *t, Tuple **a, Tuple **b)
{ (void)fn; (void)t; (void)a; (void)b; }

enum MemoryType { MT_UNKNOWN };

// @ 0x101c6010 open other: needs the memory colouring walk
void __fastcall ColorMemory(tagFUNC *fn, Tuple *t, Tuple *t2, int a, unsigned long long b, Tuple *t3, MemoryType type)
{ (void)fn; (void)t; (void)t2; (void)a; (void)b; (void)t3; (void)type; }
