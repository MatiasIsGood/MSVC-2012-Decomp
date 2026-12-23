// Pogo (profile-guided optimisation) entry points. The bodies below are placeholders: the real functions walk the
// compiler's tuple graph, its basic blocks and its profile database. Reconstructing each one needs the internal
// structs of tagFUNC, tagBLOCK, tagPROBEINFO and the Pogo database interface, which are not in the public symbols.
#include "fleet/pogo_main.h"

// @ 0x102024e0 open other: walks a tagBLOCK's instructions to bind a call probe; not reconstructed
void PogoBindCallProbe(tagBLOCK *, Tuple *) {}

// @ 0x10202e80 open other: needs the call-tuple predicates; not reconstructed
int PogoCallNeedsProbes(Tuple *) { return 0; }

// @ 0x10203d20 open other: rewrites OPEXITGOTO tuples; not reconstructed
void PogoFixOPEXITGOTOs(tagFUNC *) {}

// @ 0x10204170 open other: builds the profile entry tuple; not reconstructed
void PogoGenEntry(tagFUNC *, Tuple *) {}

// @ 0x102053a0 open other: lowers probes over a whole function; not reconstructed
void PogoLowerProbes(tagFUNC *) {}

// @ 0x102054f0 open other: measures block counts and marks labels hot or cold; not reconstructed
void PogoMarkHotColdLabels(tagFUNC *) {}

// @ 0x10205650 open other: needs the Pogo database imports and tagMOD fields; not reconstructed
void PogoModuleInit(tagMOD *, unsigned short *) {}

// @ 0x10205750 open other: needs PogoDb* imports and the override struct; not reconstructed
void PogoOverridePragStat(tagSYMBOL *) {}

// @ 0x10205ab0 open other: places path probes over a function; not reconstructed
void PogoPlacePathProbes(tagFUNC *) {}

// @ 0x10205f90 open other: probes all branches of a function; not reconstructed
void PogoProbeBranches(tagFUNC *) {}

// @ 0x102060b0 open other: inserts a call probe in a tagBLOCK; not reconstructed
void PogoProbeCall(tagBLOCK *, Tuple *) {}

// @ 0x10206190 open other: inserts the entry probe of a function; not reconstructed
void PogoProbeEntry(tagFUNC *) {}

// @ 0x10206760 open other: needs tagPROBEINFO of an intrinsic function; not reconstructed
Tuple *PogoProbeIntrinsicFuncPre(Tuple *, tagPROBEINFO **) { return 0; }

// @ 0x10206d30 open other: quicksorts arcs by count; not reconstructed
void PogoQuickSortArcs(tagARC ***, unsigned **, long, long) {}

// @ 0x10206e00 open other: the bucket sort and comparison order of the original are not reproduced
void PogoQuickSortArcsRec(long, long) {}

// @ 0x102075c0 open other: needs tagCALLGRAPHNODE fields and symbol flags; not reconstructed
int PogoShouldSpeculativeInline(tagCALLGRAPHNODE *, __int64, tagSYMBOL *) { return 0; }

// @ 0x102078f0 open other: needs the tuple predicates for a simple probe; not reconstructed
int PogoTupNeedsSimpleProbe(Tuple *) { return 0; }

// @ 0x10207a90 open other: removes a branch tuple and fixes its neighbours; not reconstructed
void PogoTupRemoveBranch(Tuple *) {}

// @ 0x10207bb0 open other: removes a call tuple and fixes its neighbours; not reconstructed
void PogoTupRemoveCall(Tuple *) {}

// @ 0x10207db0 open other: writes the function's profile information to the database; not reconstructed
void PogoWriteFunctionInfo(tagFUNC *, long, int) {}
