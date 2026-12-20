// HLSLEmitter: private virtual overrides and buffer helpers.
#include "fleet/p2dpc_main.h"

// @ 0x1022e820 open other: needs the interface declarations and string globals
void HLSLEmitter::GenBufferInterfaceDecls() {}

// @ 0x1022e420 open other: needs the ptrInfo map and interface-class emission
void HLSLEmitter::GenBufferInterfaceClasses() {}

// @ 0x10230460 open other: opcode switch with string globals; exact method table not rebuilt
void HLSLEmitter::GenInterlockedMethodForClass(unsigned short, const ptrInfo &) {}

// @ 0x102306f0 open other: needs GenInterlockedMethodForInterface and the operand helpers
void HLSLEmitter::GenInterlockedOp(int, tagSYM *, Tuple *) {}

// @ 0x10230f40 open other: needs the math-memory prolog helper calls and opcode tests
void HLSLEmitter::GenMathMemOpProlog(Tuple *) {}

// @ 0x10232f80 open other: needs texture-index helpers and exact Format calls
void HLSLEmitter::GenTextureRead(int, unsigned int, const ptrInfo &, Tuple *, unsigned int, unsigned int,
                                 BASE_TYPE_ID_TYPE, unsigned int) {}

// @ 0x10233250 open other: needs texture-index helpers and exact Format calls
void HLSLEmitter::GenTextureWrite(int, unsigned int, const ptrInfo &, Tuple *, unsigned int, unsigned int,
                                  BASE_TYPE_ID_TYPE, unsigned int) {}
