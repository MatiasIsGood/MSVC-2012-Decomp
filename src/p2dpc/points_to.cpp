// PointsToAnalysis: address-of propagation and preprocessing passes.
#include "fleet/p2dpc_main.h"

// @ 0x1022acc0 open other: needs the array allocations and the AddressOfPhase1 calls
void PointsToAnalysis::AddressOfPropagation() {}

// @ 0x1022afd0 open other: needs the thread-local state and symbol-table walk
void PointsToAnalysis::AddressOfPropagationPhase1() {}

// @ 0x10235be0 open type: the nested TAddrOf* parameter's tag cannot be reproduced by a C++ declaration
void PointsToAnalysis::ProcessInstrForAddrOfPropagation(Tuple *, TAddrOf *) {}
// Publish the address as well: the decorated name above differs in the TAddrOf tag from the original.
void sub_10235be0() {}

// @ 0x102368b0 open other: needs FindDefSym and the exact opcode constants
void PointsToAnalysis::ReplaceMemsetMemcpy(Tuple *) {}

// @ 0x102356d0 open other: needs the thread-local list walk and symbol flag updates
void PointsToAnalysis::Preprocess() {}
