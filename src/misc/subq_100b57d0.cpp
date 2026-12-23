// @ 0x100b57d0 open 67%
// MscSWRestoreAtEndOfBlock: walks back from the end of a block to the last real
// instruction and restores the switch state there, collecting the generated set
// of the block's instructions.

class Tuple;
struct tagSYM { char field_0[0x18]; Tuple *def; };
class Tuple {
public:
    char field_0[4];
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char field_e[6];
    unsigned long type;         // 0x10
    char field_14[4];
    Tuple *prev;                // 0x18
    unsigned leafFlags;         // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; };
    char field_24[8];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;               // 0x38
    int field_3c;               // 0x3c
};
struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;                // 0x20
};
struct ThreadState {
    char field_0[0x113ec];
    char *field_113ec;          // 0x113ec
};
extern __declspec(thread) char tls_0[];
extern __declspec(thread) ThreadState tls_8;

Tuple *__fastcall FindPrevLabelOrInstrBB(Tuple *t);
void __fastcall MdmAddToGenSet(Tuple *t, void *set);

Tuple *__fastcall MscSWRestoreAtEndOfBlock(unsigned long op, tagBLOCK *block)
{
    Tuple *t = FindPrevLabelOrInstrBB(block->last);
    if (!t)
        return 0;
    int one = 1;
    for (;;) {
        if (t->kind == 0x11) {
            if (t->field_3c != 0)
                break;
            unsigned o = t->opcode;
            if (o == 0x54d)
                break;
            if (o > 0x5bb) {
                if (o >= 0x71d || o == 0x627 || o == 0x63f || o == 0x6ae || o == 0x6af) {
                    t = t->prev;
                    continue;
                }
                break;
            }
            if (t->kind == 0xf)
                return t->prev;
            if (!((one << t->kind) & 0xa0000))
                return 0;
            Tuple *leaf = t->src;
            leaf = leaf->next;
            if (leaf && ((one << leaf->kind) & 6) && leaf->sym->def) {
                char gen[0xec];
                for (unsigned i = 0; i < sizeof(gen); i++)
                    gen[i] = 0;
                for (Tuple *i = leaf->sym->def; i; i = i->next) {
                    if (i->kind == 0x19)
                        break;
                    if (i->flags & 1)
                        MdmAddToGenSet(i, gen);
                }
                unsigned key = op * 0x64;
                char *table = *(char **)(tls_0 + 0x113ec);
                unsigned bit = one << (table[key + 0x2c] + (op < 0x10 ? 0 : 0));
                if (*(unsigned *)gen & bit)
                    return 0;
            }
        }
        if (t->prev == 0)
            break;
        t = t->prev;
    }
    return 0;
}

