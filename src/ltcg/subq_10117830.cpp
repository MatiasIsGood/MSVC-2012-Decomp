// build: ltcg
// ltcg.obj: LtcgGetNextSym - the next symbol of the whole-program symbol enumeration,
// skipping/freeing the ones this link does not need.

struct tagMOD;
struct tagSYMBOL;

extern unsigned g_103fa9bc;     // enumeration state bits (bit 0: started)
extern tagMOD *g_103fa9c0;      // module being enumerated
extern tagSYMBOL *WvmSsrCallUnwindDtor, *WvmSsrCallUnwindVecDtor, *WvmSsrCallUnwindDelDtor;

tagSYMBOL *ModForeachSsr(tagMOD *);
void SsrFree(tagSYMBOL *);

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x10];
    unsigned field_10;          // 0x10
    int field_14;               // 0x14
    char field_18[8];
    unsigned flags;             // 0x20
    char field_24[0x10];
    unsigned char field_34;     // 0x34
    char field_35;
    unsigned char field_36;     // 0x36
    char field_37[4];
    unsigned long flags_3b;     // 0x3b
    char field_3f[0xd];
    unsigned char field_4c;     // 0x4c
    char field_4d[7];
    tagSYMBOL *field_54;        // 0x54
    char field_58[4];
    unsigned char field_5c;     // 0x5c
};
struct tagMOD {
    char field_0[0x388];
    unsigned char field_388;    // 0x388
};
#pragma pack(pop)

// @ 0x10117830 open 61% other: the 2012 body has more state (g_103fa9bc/g_103fa9c0, field_36/field_4c checks) than the 2005 reference, so several branch bodies are guesses; the original also has an 8-byte ebp frame with two slots this build does not need
tagSYMBOL *__fastcall LtcgGetNextSym(tagMOD *mod)
{
    tagSYMBOL *s;
    if (!(g_103fa9bc & 1)) {
        g_103fa9bc |= 1;
        g_103fa9c0 = 0;
    }
    if (mod != 0) {
        ModForeachSsr(mod);
        g_103fa9c0 = mod;
        return 0;
    }
    s = ModForeachSsr(0);
    for (; s != 0; s = ModForeachSsr(0)) {
        unsigned typ = s->field_34;
        if (typ == 1) {
            unsigned attr = s->flags_3b;
            if (attr & 0x800)
                continue;
            unsigned k = (attr >> 5) & 0xf;
            if (k == 1 || k == 3) {
                unsigned fl = s->flags;
                if ((fl & 0x60) != 0x20) {
                    if ((fl & 0x200000) == 0 || (fl & 0x1000000) == 0) {
                        s->field_14 = 0;
                        return s;
                    }
                    continue;
                }
            } else if (k != 2)
                continue;
            if ((g_103fa9c0->field_388 & 4) == 0) {
                if ((s->field_5c & 0x20) == 0) {
                    if ((s->flags & 0x1000000) == 0 || (s->flags & 0x200000) == 0)
                        SsrFree(s);
                } else {
                    s->field_14 = 0;
                    if (k != 4)
                        return s;
                }
            }
        } else if (typ == 4) {
            unsigned attr = s->flags_3b;
            unsigned k = (attr >> 5) & 0xf;
            switch (k) {
            case 3:
            case 5:
                if (((attr & 0x8000) == 0 || (s->field_5c & 0x20) != 0 ||
                     (g_103fa9c0->field_388 & 4) != 0)) {
                    s->field_14 = 0;
                    if (k == 5)
                        return s;
                } else
                    SsrFree(s);
                break;
            case 2:
            case 4:
                if ((attr & 0x800) == 0 && (g_103fa9c0->field_388 & 4) == 0) {
                    if ((s->field_5c & 0x20) == 0) {
                        if (s != WvmSsrCallUnwindDtor && s != WvmSsrCallUnwindVecDtor &&
                            s != WvmSsrCallUnwindDelDtor)
                            SsrFree(s);
                    } else {
                        tagSYMBOL *r = s->field_54;
                        if (((s->flags & 0x200000) == 0 ||
                             (r != 0 && ((unsigned char *)r)[0x14] == 6 &&
                              (r->field_10 & 0xff000000) != 0x2b000000)) &&
                            (s->field_14 = 0, k == 4))
                            return s;
                    }
                }
                break;
            }
        }
    }
    return 0;
}
