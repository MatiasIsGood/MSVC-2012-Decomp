// Whole-program alias analysis: intrinsic recognition, cookie inits and restrict dependencies.
#include "accessors.h"

CHECKED_READ(word_48)

class Tuple {
public:
    unsigned char pad_8[8];
    unsigned long opcode;
    unsigned char pad_48[0x48 - 0xc];
    unsigned short word_48;
};

extern int NoCodeGenPass;

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
struct tagSYMBOL;
void __fastcall PogoInlineUndoPartialInlinee(tagSYMBOL *);

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    void *field_4;
    unsigned char pad_8[4];
    tagCALLGRAPHNODE *field_c;
    unsigned char pad_14[0xb2 - 0x10];
    unsigned char flags_b2;
    unsigned char pad_fc[0xfc - 0xb3];
    unsigned long flags_fc;
};
#pragma pack(pop)
void __fastcall WpaBUSetCallerInitsCookie(tagCALLGRAPHNODE *);

#pragma pack(push, 1)
struct SymForCg {
    unsigned char pad_3b[0x3b];
    unsigned int field_3b;
};
#pragma pack(pop)
int __fastcall MscCorManagedMemAccessIntrin(unsigned short);
int __fastcall WpaBUTupUsedInRestrictSafeContextOnly(Tuple *, int, int, int);

// @ 0x101ecf00 open
// other: 221-byte assembly-conservativeness walker with two nested opcode/argument loops; not attempted.
enum WPA_PHASE { WPAP_BEGIN };
void __fastcall WpaBUMakeAsmConserv(Tuple *t, WPA_PHASE phase) {}

// @ 0x101ed050 open 66%
// regalloc: the original caches kind in esi and keeps word_48 in cx; cl 17 uses edx and reloads the word.
int __fastcall WpaTupIsWvmNoAliasIntrinsicCall(Tuple *t, int kind)
{
    if (!MscCorManagedMemAccessIntrin(Read_word_48(t)))
        return 0;
    if (Read_word_48(t) == 0xba5)
        return kind == 1;
    if (kind != 1)
        return 0;
    int conservative = -(unsigned)NoCodeGenPass;
    conservative = (conservative & 0xfffffffe) + 2;
    return WpaBUTupUsedInRestrictSafeContextOnly(t, 0, conservative, 1) != 0;
}

// @ 0x101ecce0 open
// other: 535-byte restrict-parameter collector; needs the full call/restrict graph and SBV machinery.
void __fastcall WpaBUCollectRestrictParams(Tuple *t) {}

// @ 0x101ecbf0 open
// other: large restrict-dependency walker over the call graph; not attempted.
struct tagFUNC;
void __fastcall WpaBUAddParameterRestrictnessDependencies(tagFUNC *func) {}

// @ 0x101ecfe0 exact
void __fastcall WpaBUSetCallerInitsCookie(tagCALLGRAPHNODE *node)
{
    node->flags_b2 |= 0x80;
    tagCALLGRAPHNODE *caller = node->field_c;
    while (caller) {
        tagCALLGRAPHNODE *callee = caller->field_c;
        if (callee && !(callee->flags_b2 & 0x80)) {
            SymForCg *sym = (SymForCg *)callee->field_4;
            if (sym->field_3b & 0x8000) {
                if (callee->flags_fc & 0x200) {
                    if (callee->flags_fc & 0x100) {
                        callee->flags_fc &= ~0x100;
                        if (PogoMasterFlag.value == 2)
                            PogoInlineUndoPartialInlinee((tagSYMBOL *)sym);
                    }
                } else {
                    WpaBUSetCallerInitsCookie(callee);
                }
            }
        }
        caller = caller->next;
    }
}
