// Returns the Mod (addressing mode) byte of a tuple and the size of its displacement.
class Tuple;
struct tagSYM {
    char field_0[0xc];
    Tuple *field_c;                             // c
    char field_10[0x10];
    unsigned field_20;                          // 20
};
class Tuple {
public:
    void *vtable;                               // 0
    Tuple *next;                                // 4
    int opcode;                                 // 8
    unsigned char kind;                         // c
    unsigned char flags;                        // d
    char field_e[2];
    unsigned type;                              // 10
    char field_14[4];                           // 14
    Tuple *prev;                                // 18
    unsigned field_1c;                          // 1c
    unsigned field_20;                          // 20
    Tuple *field_24;                            // 24
    tagSYM *reg;                                // 28
    Tuple *field_2c;                            // 2c
    Tuple *src;                                 // 30
    Tuple *dst;                                 // 34
    int field_38;                               // 38
};

extern int g_1001b2dc[];                         // Mod_table
struct ThreadState { char pad_0[0x113f4]; void *field_113f4; };
extern __declspec(thread) ThreadState tls_0;
extern int STls;

Tuple *get_local_base_reg(Tuple *t, Tuple **out);

// @ 0x100c3c80 open 76% regalloc: the opcode is reloaded instead of kept in edx, and the base/register chain tests sit in a different order; reconstructed from the disassembly and the 2005 reference (MSVC-2005-Decomp c2/code.c)
int __fastcall get_mod(Tuple *a, Tuple *b, int *sizeout)
{
    int disp;
    int op = b->opcode;
    Tuple *base;
    int len;

    (void)a;
    if (op == 0x4fc)
        base = b->field_24;
    else
        base = b->field_2c;
    if (base == 0) {
        disp = b->field_38;
        if (disp == 0) {
            Tuple *r = b->src->reg->field_c;
            if (r->field_20 != 0xe && r->field_20 != 6) {
                *sizeout = 0;
                return g_1001b2dc[*sizeout];
            }
        }
    } else if (op == 0x4fc) {
        Tuple *local;
        base = get_local_base_reg(b, &local);
        if (local != 0) {
            disp = (int)local;
            *sizeout = ((char)disp != disp) ? 4 : 1;
            return g_1001b2dc[*sizeout];
        }
        // which register file does base live in?
        if (base != (Tuple *)((char *)tls_0.field_113f4 + 0x258) && base != (Tuple *)((char *)tls_0.field_113f4 + 0x578)) {
            *sizeout = 0;
            return g_1001b2dc[*sizeout];
        }
        disp = 0;
    } else {
        if (op != 0x500) {
            tagSYM *s = base->reg;
            if (s != 0 && (s->field_20 & 0x1000) && s->field_c == (Tuple *)STls) {
                *sizeout = 1;
                return g_1001b2dc[*sizeout];
            }
            *sizeout = 4;
            return g_1001b2dc[*sizeout];
        }
    }
    len = ((char)disp != disp) ? 4 : 1;
    *sizeout = len;
    return g_1001b2dc[len];
}


