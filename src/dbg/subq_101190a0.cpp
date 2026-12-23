// @ 0x101190a0 open 81% regalloc: this and fn are in different places (fn in a register here, the parameter slot in the original), extra frame slot, cold block not split
// DebugSSymbols::db_funcwalk(tagFUNC *f): when call-site info is on, walks the first block's
// instruction stream and writes an S_CALLSITEINFO for every call that has a signature type.
#include "tuple.h"

struct tagSYMBOL;
struct tagBLOCK {
    char pad[0x1c];
    Tuple *first;                                   // +0x1c
};
struct tagFG {
    tagBLOCK *first;                                // +0
};
struct tagFUNC {
    tagSYMBOL *entry;                               // +0
    void *field_4;                                  // +4
    tagFG *fg;                                      // +8
};
struct tagTLSBig {
    char pad[0x123ec];
    int wvmFlag;                                    // +0x123ec
};
extern __declspec(thread) tagTLSBig tls_8;
extern int DebugCallSiteInfo;

namespace DebugInfoClasses {
class DebugSSymbols {
public:
    void db_callsiteinfo(tagSYMBOL *fn, unsigned long type, int off);
    void db_funcwalk(tagFUNC *f);
};
}

void DebugInfoClasses::DebugSSymbols::db_funcwalk(tagFUNC *f)
{
    tagSYMBOL *fn;
    Tuple *t;
    int off = 0;
    if (tls_8.wvmFlag != 0 || DebugCallSiteInfo == 0)
        return;
    fn = f->entry;
    t = ((tagBLOCK *)f->fg->first)->first;
    for (; t != 0; t = t->next) {
        if (t->opcode == 0x59f) {
            fn = (tagSYMBOL *)Tuple::FindNextLabelOrInstr(t)->field_2c;
            off = 0;
        }
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->src != 0 && t->src->kind != 4) {
            unsigned long ty = 0;
            int kind = t->kind;
            if (kind == 0x11 && Tuple::HasBranchLabel(t) == 0)
                ty = t->field_40;
            else if (kind == 0xe)
                ty = t->field_44;
            if (ty != 0)
                this->db_callsiteinfo(fn, ty, off);
        }
        off += (unsigned char)t->field_24;
    }
}
