// Tuple::AppendSrcInstrMemRefRegs: hoists the memory-reference registers of an instruction's operands.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[15];
    unsigned operandFlags;
    char field_20[16];
    Tuple *src, *dst;
    static Tuple *UseLeaf(Tuple *);
    static Tuple *AppendMemRefReg(Tuple *, Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
};

// @ 0x100bcd90 open 72%
void Tuple::AppendSrcInstrMemRefRegs(Tuple *t)
{
    for (Tuple *l = t->src; l; l = l->next) {
        if ((1u << l->kind) & 0x60) {
            if (l->operandFlags & 0x8000)
                continue;
            Tuple *s = l->src;
            if (s && s->kind != 7) {
                s->operandFlags &= ~0x40;
                if ((1u << s->kind) & 0xffe)
                    s = UseLeaf(s);
                Tuple *p = t->src;
                Tuple *last = 0;
                while (p && p != s) {
                    last = p;
                    p = p->next;
                }
                if (last)
                    last->next = s;
                if (((1u << s->kind) & 0x60) && !(s->operandFlags & 0x8000))
                    AppendSrcMemRefRegs(t, s);
            }
            Tuple *d = l->dst;
            if (d) {
                d->operandFlags &= ~0x40;
                AppendMemRefReg(t, d);
            }
        }
    }
    for (Tuple *l = t->dst; l; l = l->next) {
        if ((1u << l->kind) & 0x60) {
            if (!(l->operandFlags & 0x8000))
                AppendSrcMemRefRegs(t, l);
        }
    }
}
