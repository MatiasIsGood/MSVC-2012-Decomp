// HLSLEmitter: private virtual overrides and buffer helpers.
#include "fleet/p2dpc_main.h"

// @ 0x1022e420 open other: needs the ptrInfo map and interface-class emission
void HLSLEmitter::GenBufferInterfaceClasses() {}

// @ 0x102306f0 open other: needs GenInterlockedMethodForInterface and the operand helpers
void HLSLEmitter::GenInterlockedOp(int, tagSYM *, Tuple *) {}

// @ 0x10230f40 open other: needs the math-memory prolog helper calls and opcode tests
void HLSLEmitter::GenMathMemOpProlog(Tuple *) {}
