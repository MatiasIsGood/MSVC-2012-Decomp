// Top-level check insertion and wrapper calls.
// build: ltcg
#include "fleet/bgi_main.h"

// @ 0x101c4dd0 open other: needs the parameter shadowing walk
void __fastcall BGIShadowUnsafeParams(tagFUNC *fn) { (void)fn; }

// @ 0x101c6950 open other: needs the global initializer list walk
void __fastcall CreateGlobalInitializers(_tag_NSYMLIST *list) { (void)list; }

// @ 0x101c4260 open other: needs the check insertion walk
void __fastcall BGIInsertChecks(tagFUNC *fn) { (void)fn; }

// @ 0x101c4be0 open other: needs the second pass walk
void __fastcall BGISecondPass(tagFUNC *fn) { (void)fn; }

// @ 0x101c7300 open other: needs the entrypoint wrapper call walk
void __fastcall InsertEntrypointWrapperCalls(tagFUNC *fn, int n) { (void)fn; (void)n; }

// @ 0x101c71c0 open other: needs the entrypoint wrapper call walk
void __fastcall InsertEntrypointWrapperCall(tagFUNC *fn, Tuple *t, Tuple *t2)
{ (void)fn; (void)t; (void)t2; }
