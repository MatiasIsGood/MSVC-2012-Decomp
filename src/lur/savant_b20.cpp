// build: ltcg /GS
// Functions of mdmisc.obj and lur.obj reconstructed from their disassembly.
#include "tuple.h"
#include "sym.h"

struct tagFUNCDATA;
struct DATABUF;

int __fastcall decode(tagFUNC *func, Tuple *t, char *buf, long, int, tagSYMBOL *, DATABUF *);
unsigned long __fastcall MapOpcode(unsigned long opcode);

extern const int Vex_Opcodes[];
extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_113f4;

// The compiler's thread block, with the fields these functions read.
struct tagMOD {
    char gap_0[0x364];
    unsigned char vex;                              // 0x364
};
struct ThreadState {
    char gap_0[0x850];
    tagMOD *module;                                 // 0x850
};
extern __declspec(thread) ThreadState tls_0;

// The function descriptor: the first block of its instruction stream, and
// the register slot the lowering keeps there.
struct tagBLOCK {
    char gap_0[0x1c];
    Tuple *first;                                   // 0x1c
};
struct tagFUNCDATA {
    tagBLOCK *blocks;                               // 0x00
};
struct tagFUNC {
    char gap_0[8];
    tagFUNCDATA *field_8;                            // 0x08
    char gap_c[0x74 - 0xc];
    int field_74;                                   // 0x74
};

// @ 0x100c0780 open 71%
void __fastcall MdPrepAdjustBranchLength(tagFUNC *func)
{
    char buf[0x44];
    int saved = func->field_74;
    Tuple *t = func->field_8->blocks->first;
    while (t) {
        if (t->flags & TUPLE_IS_INSTR) {
            if (t->kind == 0x11) {
                Tuple *src = t->src;
                if (src->kind == 4 && src->sym->kind == 3) {
                    if (t->opcode == 0xff)
                        t->opcode = MapOpcode(0x100);
                    else if (t->opcode == 0x103)
                        t->opcode = MapOpcode(0x107);
                }
            }
            unsigned long op = t->opcode;
            if (op >= 0x83 && op < 0x141) {
                op = 0x4f6;
            } else {
                switch (op) {
                case 0x7e: t->opcode = MapOpcode(0x13b); break;
                case 0x80: t->opcode = MapOpcode(0x1d4); break;
                case 0x81: t->opcode = MapOpcode(0x1fd); break;
                case 0x82: t->opcode = MapOpcode(0x212); break;
                case 0x141: t->opcode = MapOpcode(0x13d); break;
                default: op = 0x4f6; break;
                }
            }
            unsigned long savedOp = t->opcode;
            int size = decode(func, t, buf, 0, 0, 0, 0);
            t->opcode = MapOpcode(savedOp);
            t->field_24 = size;
            if (op != 0x4f6)
                t->opcode = MapOpcode(op);
        } else if (t->kind == KIND_LABEL) {
            t->field_24 = 0;
            int c = ((tagSYM *)t->indirectSym)->field_35[0];
            if (c == 0x54 || c == 0x55)
                func->field_74 = tls_113f4 + 0x258;
        }
        t = t->next;
    }
    func->field_74 = saved;
}

// The body of tuple.obj's MapOpcode, which the original inlines once.
__declspec(noinline) unsigned long __fastcall MapOpcode(unsigned long opcode)
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    if (state->module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}

// A stand-in for code.obj's decode: its body never reads the first argument.
__declspec(noinline) int __fastcall decode(tagFUNC *func, Tuple *t, char *buf, long, int, tagSYMBOL *, DATABUF *)
{
    volatile char *p = buf;
    *p = (char)t->kind;
    return *p;
}
