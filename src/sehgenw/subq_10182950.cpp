// WvmEhStateChange(Tuple *t, int to, int from): move from state `from` to
// state `to` at tuple t - close the fault tries that are left open, open the
// ones that are entered. Returns the innermost open try tuple, or 0.
// Adapted from the 2005 compiler's sehgenw.c:1483.
#include "tuple.h"

struct _eh_info {
    char field_0[0x10];
    unsigned flags;                 // 0x10
    int state;                      // 0x14
    int previousState;              // 0x18
    char field_1c[0x18];
    int tryDtor;                    // 0x34
};

struct TryNest {
    TryNest *previous;              // 0x00
    Tuple *start;                   // 0x04
};

extern __declspec(thread) TryNest *tls_1299c;
extern __declspec(thread) int *tls_12994;
extern TupleType g_103fa154;

_eh_info *get_ehinfo(int state);
int __fastcall WvmEhCloseState(int state, Tuple *where);
int WvmEhReachable(int state, int target);
Tuple *WvmEhMakeTryForFault(Tuple *label);
void WvmNewTryNest(Tuple *start);
void __fastcall WvmEhSetDtorFlag(_eh_info *e, int flag,
                                void (__fastcall *ins)(Tuple *, Tuple *), Tuple *t);

// @ 0x10182950 open 82% other: all blocks of the 2012 body are reconstructed from the 2005 source and the listing; the remaining differences are register homes, TLS operand encodings and the profile-split cold blocks
Tuple *__fastcall WvmEhStateChange(Tuple *t, int to, int from)
{
    int s;

    if (WvmEhReachable(from, to)) {
        for (s = from; s != to; )
            s = WvmEhCloseState(s, t);
    } else {
        Tuple *anchor = t;
        for (s = from; s != to; ) {
            if (WvmEhReachable(to, s))
                break;
            s = WvmEhCloseState(s, t);
        }
        if (s != to) {
            if (t->kind == 0x1a) {
                Tuple *p = Tuple::FindNextInstr(t);
                if (!p) {
                    p = Tuple::MakeExcept(0x4f6, g_103fa154);
                    Tuple::InsertAfter(t, p);
                }
                anchor = p;
            }
            _eh_info *e = get_ehinfo(to);
            int c = e->state;
            while (c != s) {
                if (e->tryDtor != 0 && tls_12994[e->state] == 0 && !(e->flags & 0x400)) {
                    Tuple *label = 0;
                    if (tls_1299c)
                        label = tls_1299c->start;
                    Tuple *nt = WvmEhMakeTryForFault(label);
                    Tuple::InsertBefore(anchor, nt);
                    if (e->flags & 0x2000)
                        WvmEhSetDtorFlag(e, 0, Tuple::InsertBefore, nt);
                    tls_12994[e->state] = 1;
                    WvmNewTryNest(nt);
                }
                c = e->previousState;
                if (c == -1)
                    break;
                e = get_ehinfo(c);
                c = e->state;
            }
            if (anchor->opcode == 0x4f6)
                Tuple::Remove(anchor, 0);
        }
    }
    return tls_1299c ? tls_1299c->start : 0;
}
