// Vectoriser: decide whether a loop is a good vectorisation candidate.
#include "vect.h"
#include "accessors.h"

CHECKED_READ(field_c)

extern "C" {
    bool __fastcall EquivType(TupleType *a, TupleType *b);
    int __fastcall FixIval(int, int, int, int);
    void __fastcall QueueVectorizationDiagnostic(void *diag, Tuple *loop, unsigned code);
    bool __fastcall VECT_IsMemoryOperation(Tuple *t);
    bool __fastcall VECT_KilledInLoop(Tuple *t, Tuple *iv);
    bool __fastcall VECT_VectorizeMemoryAccess(Tuple *t, Tuple *loop, void *flag);
    bool __fastcall VNF_IsAllowableStmtFormIntrinsic(Tuple *t);
}

extern TupleType g_103f38ac, g_103f38b0, g_103f38b4;

struct CandidateFlags {
    char pad0[0x398];
    unsigned flags_398;
};

struct CandidateTls {
    char pad0[0x850];
    CandidateFlags *field_850;
    char pad854[0xf5b0 - 0x854];
    void *diag;
    char pad5b4[0xf5c4 - 0xf5b4];
    void *accessMap;
};
extern __declspec(thread) CandidateTls tls_0;

#pragma pack(1)
struct Vt {
    int field_0, field_4, field_8;
    unsigned char field_c, field_d, field_e, field_f;
    int field_10, field_14, field_18, field_1c, field_20;
    int field_24, field_28, field_2c, field_30, field_34;
    int field_38, field_3c, field_40, field_44, field_48, field_4c, field_50, field_54;
};
struct Vi {
    int field_0, field_4, field_8, field_c, field_10, field_14, field_18, field_1c;
    int field_20, field_24, field_28, field_2c, field_30, field_34;
    char field_38[0x30];
    int field_68, field_6c, field_70;
    char field_74[0x2c];
    unsigned field_a0, field_a4;
    void *field_a8, *field_ac;
    char field_b0[3];
    bool badDependence;
};
#pragma pack()

static inline Vt *V(void *p) { return (Vt *)p; }
static inline Vt *P(int p) { return (Vt *)(unsigned long)p; }
static inline int I(void *p) { return (int)(unsigned long)p; }

static inline bool Report(Tuple *loop, unsigned code) {
    QueueVectorizationDiagnostic(tls_0.diag, loop, code);
    return false;
}

// @ 0x10163320 open 61% other: the many profile-split diagnostic returns and the STL set lookup keep this from being byte-exact
bool __fastcall VECT_LoopIsGoodCandidate(Tuple *t, int trip)
{
    Vt *a = V(t);
    int badCount = 0;
    int killCount = 0;
    bool found = false;

    if (!t)
        return false;

    Vi *vi = (Vi *)a->field_3c;
    unsigned char *raw = (unsigned char *)vi;
    if (raw[0x4e] != 0)
        return false;
    if (raw[0x38] == 0)
        return false;

    CandidateFlags *flags = tls_0.field_850;
    if ((flags->flags_398 & 0x8000) != 0) {
        TupleType ty;
        ty.bits = vi->field_a0;
        if (EquivType(&ty, &g_103f38ac) || EquivType(&ty, &g_103f38b0) ||
            EquivType(&ty, &g_103f38b4))
            return false;

        unsigned base = vi->field_a0 & 0x1f000;
        if (base != 0xc000 && base != 0xd000 && base != 0xe000 &&
            base != 0x6000 && base != 0x7000) {
            Vt *m = P(vi->field_1c);
            if (Read_field_c(m) != 7 || m->field_28 != 1 || m->field_2c != 0)
                return false;
            if ((flags->flags_398 & 0x40) != 0)
                return false;
        }
    }

    Vt *b0 = P(vi->field_0);
    Vt *b1 = P(vi->field_4);
    if (!b0 || !b1 || Read_field_c(b0) != 7 || Read_field_c(b1) != 7)
        return false;

    int start = FixIval(b0->field_28, b0->field_2c, b0->field_24, b0->field_20);
    int end = FixIval(b1->field_28, b1->field_2c, b1->field_24, b1->field_20);
    if (end < start)
        return false;
    int delta = b1->field_28 - b0->field_28;
    int count = delta;

    if (raw[0x39] == 5 || raw[0x39] == 6) {
        trip = 8;
        count = trip;
    } else {
        trip = trip / 8;
        int elem = vi->field_a0 & 0xfff;
        trip = trip / elem;
        if (trip <= 0)
            return false;
        if (count % trip != 0) {
            if (delta > 0 || delta >= 0x10) {
                if (count <= 0 || count > 0xc)
                    return Report(t, 0x4e);
            }
        }
    }

    raw[0xe4] = 1;

    Vt *hdr = P(vi->field_1c);
    Tuple *endInstr = P(hdr->field_2c) ? (Tuple *)P(hdr->field_2c) : (Tuple *)hdr;
    Tuple *stop = P(P(hdr->field_24)->field_28) ?
                  (Tuple *)P(P(hdr->field_24)->field_28) : endInstr;
    Tuple *p = endInstr;

    while (p && p != stop) {
        Vt *q = V(p);
        if ((q->field_d & 1) == 0)
            break;
        unsigned char k = Read_field_c(q);
        if (k == 0xe || k == 0x12) {
            if (VECT_IsMemoryOperation(p)) {
                if (VECT_VectorizeMemoryAccess(p, t, &found)) {
                    if (q->field_8 != 0x510)
                        p = (Tuple *)P(q->field_34);
                    else
                        p = (Tuple *)P(q->field_4);
                } else {
                    return Report(t, 0x44);
                }
            } else if (q->field_14 != 0) {
                p = (Tuple *)P(q->field_4);
            } else {
                p = (Tuple *)P(q->field_34);
            }
            continue;
        }

        if (q->field_8 == 0x52e) {
            unsigned ty = (unsigned short)q->field_28;
            if ((ty >> 12 & 0x1f) == 5)
                badCount++;
            else if ((1u << (ty >> 12 & 0x1f)) & 0x1e)
                badCount++;
        } else if (q->field_8 == 0x512) {
            Vt *d = P(q->field_34);
            if (d && Read_field_c(d) == 7 && d->field_28) {
                if (VECT_KilledInLoop(p, (Tuple *)P(vi->field_20)))
                    return Report(t, 0x45);
                killCount++;
            }
        }

        if (VECT_IsMemoryOperation(p)) {
            if (VECT_VectorizeMemoryAccess(p, t, &found)) {
                if (q->field_8 != 0x510)
                    p = (Tuple *)P(q->field_34);
            } else {
                return Report(t, 0x48);
            }
        } else if (VNF_IsAllowableStmtFormIntrinsic(p)) {
            p = (Tuple *)P(q->field_34);
        } else {
            return Report(t, 0x4d);
        }
    }

    if (badCount == 1 && killCount == 0) {
        if (!found)
            return Report(t, 0x4b);
    }
    return true;
    (void)I;
}
