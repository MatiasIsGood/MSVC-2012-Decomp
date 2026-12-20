// Copy the state a call saves around an exception handler.
struct _eh_info;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    struct { unsigned bits; } type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line, field_22;
    int field_24, field_28, field_2c;
    Tuple *src, *dst;
    void *field_38;
    struct OPPUSHSTATE *oppushstate;          // 0x3c
};

struct OPPUSHSTATE {
    int field_0, field_4, field_8, field_c, field_10, field_14, field_18;
};

char *__fastcall getmem(unsigned pool, unsigned size);
_eh_info *__fastcall new_copy_ehinfo(_eh_info *);

// @ 0x10224fc0 forced shrinkwrap off; reg t171 ecx
// the spilled destination reload a little differently; same instructions and length otherwise
void __fastcall EhCopyOPPUSHSTATE(Tuple *src, Tuple *dest)
{
    Tuple *s = src;
    Tuple *d = dest;
    OPPUSHSTATE *copy;
    if (s->oppushstate->field_4 == 0)
        return;
    copy = (OPPUSHSTATE *)getmem(0, 0x1c);
    d->oppushstate = copy;
    *copy = *s->oppushstate;
    _eh_info *ehi = (_eh_info *)s->oppushstate->field_4;
    OPPUSHSTATE *target = d->oppushstate;
    target->field_4 = (int)new_copy_ehinfo(ehi);
}
