// @ 0x10106070 open 16%
// RgnMdCloseFunclet: closes the funclet of a managed region (rgnmd.obj).
class Tuple;
struct tagREGION {
    char pad[4];
    int kind;                       // +4
    char pad2[0x54];
    int field_5c;                   // +0x5c
};
void *__fastcall RgnMakeScopedName(void *, void *);
void *__fastcall RgnMakeFuncletEntry(void *, void *);
void *__fastcall EhMakeFunclet(void *, void *);

void __fastcall RgnMdCloseFunclet(Tuple *t, tagREGION *r)
{
    switch (r->kind) {
    case 8:
    case 7:
    case 6:
    case 5:
        break;
    default:
        r->field_5c = 0;
        return;
    }
    void *scoped = RgnMakeScopedName(0, 0);
    void *entry = RgnMakeFuncletEntry(scoped, 0);
    void *funclet = EhMakeFunclet(entry, 0);
    if (funclet)
        *(int *)((char *)funclet + 0xe4) &= ~0x20000;
}
