// @ 0x1013f8b0 open 37% partial: only the entry (tls_123ec/tls_123e8 parent-set checks, the tls_11cd0 type comparison, the tls_123e4 kind-7 walk, the width tests and one FixIval) is reconstructed; the original's 615 bytes continue with a second FixIval, the cold block at 0x102cb617 and more set walks
#include "ssa.h"
#include "accessors.h"

extern __declspec(thread) unsigned *tls_123e4;
extern __declspec(thread) unsigned *tls_11cd0;
extern __declspec(thread) unsigned *tls_123e8;
extern __declspec(thread) unsigned *tls_123ec;
extern unsigned g_103fa2d4;
__int64 __fastcall FixIval(__int64 v, __int64 *t, int ty);
unsigned __fastcall CleanSsaBaseSet(unsigned);
int __fastcall CleanSsaSearchSetForIntConst(unsigned);

// Prove that definition def1 is the same as a leaf reached through the parent
// set of def2, using FixIval to normalise the 64-bit constants.
int __fastcall CleanSsaProveDef1EqLeaf(unsigned def1, unsigned def2, unsigned bits, Tuple *leaf)
{
    unsigned def = tls_123e8[bits];
    if (tls_123ec[def1] != 0)
        return 0;
    if (def1 == 0)
        return 0;
    if (def != 0) {
        if (tls_123ec[def] != 0)
            return 0;
        if (def1 != def)
            return 0;
        Tuple *t = (Tuple *)tls_11cd0[bits];
        if ((t->type & 0x1f000) != 0x5000) {
            if ((leaf->type & 0x1f000) == 0x5000)
                return 0;
            if (leaf->kind != 7)
                return 0;
            Tuple *x = (Tuple *)tls_123e4[def1];
            while (x && x->kind != 7)
                x = x->next;
            if (!x)
                return 0;
            if (x->field_28 == leaf->field_28 && x->field_2c == leaf->field_2c) {
                if ((t->type & 0xfff) < 4 || (x->type & 0xfff) < 4)
                    return 0;
                __int64 *p = (__int64 *)&g_103fa2d4;
                if (FixIval(*(__int64 *)&leaf->field_28, p, 8) != *(__int64 *)&leaf->field_28)
                    return 0;
                return 1;
            }
            if (def2 == 8) {
                if ((t->type & 0xfff) < 8 || (x->type & 0xfff) < 8)
                    return 0;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
