// @ 0x10047ed0 open 57%
// RtcReallocateLocal(tagSYMBOL *) from gz.obj: locals that can be reached through pointers
// need a frame descriptor entry. Shape per the 2005 reference source (MSVC-2005-Decomp c2/gz.c)
// with this binary's TLS globals; the 2012 body has extra type-class tests not reproduced yet.
struct tagSYM {
    char field_0[4];
    tagSYM *base;
    char field_8[4];
    unsigned ty;                                   // type, class in bits 12..
    char field_10[8];
    unsigned char fl5;                             // flags byte at +9? (see SSGetBESym()->fl5)
};
struct tagSYMBOL {
    char field_0[4];
    void *name;                                    // 0x04
    char field_8[0x2c];
    unsigned char field_34;                        // 0x34
    char field_35[0xd];
    unsigned char field_42;                        // 0x42
};
struct tagFUNC {
    char field_0[0x5c];
    unsigned char flags_5c;                        // 0x5c
};
struct RTCDESC {
    int field_0, field_4, isAlloca;                 // isAlloca at +8
};
extern __declspec(thread) void *tls_e0ec;           // RtcAllocaListHead
extern __declspec(thread) tagFUNC *tls_dccc;        // the function being compiled
tagSYM *__fastcall SSGetBESym(tagSYMBOL *);
RTCDESC *__fastcall RtcFindOrCreateSymDesc(tagSYMBOL *);

void __fastcall RtcReallocateLocal(tagSYMBOL *s)
{
    bool mark = false;
    if (s == tls_e0ec)
        mark = true;
    else if (s->name == 0)                          // no name
        return;
    else if ((tls_dccc->flags_5c & 1) != 0) {
        if (s->field_34 == 1 && (s->field_42 & 0x80) != 0)
            return;
        mark = true;
    } else {
        tagSYM *sym = SSGetBESym(s);
        if (sym == 0 || sym->base == 0 || sym->base->field_0 == 0)
            return;
        if ((SSGetBESym(s)->fl5 & 2) != 0)
            mark = true;
        else {
            unsigned cls = SSGetBESym(s)->ty >> 12;
            if (cls == 6 || cls == 7)
                mark = true;
            else
                return;
        }
    }
    if (mark)
        RtcFindOrCreateSymDesc(s)->isAlloca = 1;
}
