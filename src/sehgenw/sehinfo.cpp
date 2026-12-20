// Push a new SEH scope.
class Tuple;
struct tagSEHINFO {
    tagSEHINFO *field_0;
    int field_4;
    tagSEHINFO *next;         // +8
    char pad[0x34];
    unsigned char flags;      // +0x40
};
extern __declspec(thread) tagSEHINFO *tls_129a4;
void __fastcall TCFnewNode(void);

// @ 0x101f97b0 exact
void __fastcall TCFpushSEH(tagSEHINFO *node)
{
    TCFnewNode();
    tagSEHINFO *p = tls_129a4;
    p->field_4 = 3;
    p = tls_129a4;
    p->field_0 = node;
}

// Find the enclosing SEH try or handler.
// @ 0x101f9750 exact
tagSEHINFO *__fastcall TCFenclosingSEHTryOrHandler(void)
{
    tagSEHINFO *p = tls_129a4;
    while (p) {
        if (p->field_4 == 3)
            return p->field_0;
        p = p->next;
    }
    return 0;
}

// @ 0x101f9720 forced reg _p$1 ecx
tagSEHINFO *__fastcall TCFenclosingSEHTry(void)
{
    tagSEHINFO *p = tls_129a4;
    while (p) {
        if (p->field_4 == 3) {
            tagSEHINFO *q = p->field_0;
            if (!(q->flags & 8))
                return q;
        }
        p = p->next;
    }
    return 0;
}
