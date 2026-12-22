// Lowering: removing an argument tuple that is no longer live.
// This file declares its own Tuple to give the static callee its public name.
struct tagSYMInner { int pad; int field_4; };
struct tagSYM { char pad_0[0xc]; tagSYMInner *field_c; };

class Tuple {
public:
    unsigned char pad_0[0xc];
    unsigned char kind;
    unsigned char pad_d[0x17];
    tagSYM *sym;                                // 0x24
    int pad_28[2];
    Tuple *src;                                 // 0x30
    static void __fastcall Remove(Tuple *t, int flag);
};

extern __declspec(thread) int tls_b918;

// @ 0x101a0ad0 forced 0,1,5,2,3,4; cse L7#6 off; reg t141 ecx; reg t142 ecx; reg t143 ecx
bool __fastcall LoRemoveArgIfDead(Tuple *t)
{
    if (tls_b918 == 0)
        return false;
    Tuple *s = t->src;
    if (((1 << s->kind) & 6) == 0)
        return false;
    if (s->sym->field_c->field_4 != tls_b918)
        return false;
    Tuple::Remove(t, (int)s);
    return true;
}
