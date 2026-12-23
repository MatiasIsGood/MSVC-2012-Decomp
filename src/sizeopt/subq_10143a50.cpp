// High-garbage analysis of one block: walks the instructions, tracks how the high bits
// of each value are known, and marks/resizes instructions that carry only garbage.

class Tuple;

class Tuple {
public:
    Tuple *prev;              // 0x00
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    unsigned char iflags;     // 0x0d
    char field_0e[2];
    unsigned field_10;        // 0x10 type / flags
    char field_14[8];
    unsigned char field_1c;   // 0x1c
    char field_1d[3];
    unsigned short field_20;  // 0x20
    char field_22[2];
    struct tagSYM *sym;       // 0x24
    char field_28[8];
    Tuple *src;               // 0x30
    Tuple *field_34;          // 0x34
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *end;               // 0x1c
    void *list;               // 0x20
};

struct tagSYM {
    char field_0[0x10];
    unsigned field_10;        // 0x10
    char field_14[4];
    Tuple *def;              // 0x18
    char field_1c[0xc];
    struct tagHSH *field_28;   // 0x28
    char field_2c[0x0d];
    unsigned char field_39;   // 0x39
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_0[];

int __fastcall SmdRemoveHiGarbage(Tuple *t);
int __fastcall SzoInstrChangeable(Tuple *t, int flag);
int __fastcall SmdResizeWorthIt(Tuple *t, int flag);
void __fastcall SzoResizeInstr(Tuple *t, int flag);
void __fastcall SzoRemoveOpImp(Tuple *t, int flag, int op);
Tuple *__fastcall SzoInstrSrc1HiGarb(Tuple *t);
Tuple *__fastcall SzoInstrSrc2HiGarb(Tuple *t);
int __fastcall SzoInstrPropagatesHiGarbage(Tuple *t);
Tuple *__fastcall SmdDeleteHalfInit(Tuple *t);
int __cdecl allshr(int, int);
int __cdecl aullshr(int, int);

// @ 0x10143a50 open 24% partial: skeleton only (outer tuple loop, type-kind dispatch, main Szo*/Smd* calls); the high-garbage propagation logic and the many case bodies are not reconstructed 24%
int __fastcall SzoHiGarbage(tagBLOCK *b)
{
    int changed = 0;
    Tuple *end = *(Tuple **)((char *)b + 0x1c);
    Tuple *t = (Tuple *)((char *)*(void **)((char *)b + 0x20) + 0x18);

    if (t == end)
        return 0;
    for (;;) {
        Tuple *next = *(Tuple **)((char *)t + 0x18);
        unsigned kind = t->kind;
        unsigned ty = t->field_10;
        unsigned tkind = (ty >> 12) & 0x1f;

        if (kind >= 0xd) {
            if (kind == 0x1d || (kind - 0x11) <= 0xa) {
                changed |= 0;
            }
        } else if (tkind == 5 || tkind == 0xf) {
            /* already known */
        } else if (tkind == 0xc) {
            if (t->field_34 != 0 && t->field_34->sym->field_10 != 0 && (t->field_10 & 0xfff) > 0x10) {
                int r = SzoInstrChangeable(t, 1);
                if (r != 0) {
                    SzoResizeInstr(t, 1);
                    changed = 1;
                }
            }
        } else if (tkind == 0xd) {
            if (t->field_34 != 0 && t->field_34->sym->field_10 != 0 && (t->field_10 & 0xfff) > 0x10) {
                int r = SzoInstrChangeable(t, 4);
                if (r != 0 && SmdResizeWorthIt(t, 4)) {
                    SzoRemoveOpImp(t, 1, 0);
                    changed = 1;
                }
            }
        } else if (tkind == 0xe) {
            int r = SzoInstrPropagatesHiGarbage(t);
            changed |= r;
        } else if ((ty & 0xfff) <= 8) {
            Tuple *s = t->src;
            if (s != 0 && ((1 << s->kind) & 6) != 0 && s->sym->def != 0) {
                /* propagate the known high bits down the symbol chain */
                tagSYM *sym = s->sym;
                while (sym != 0) {
                    if (sym->field_28 == 0) {
                        sym->field_39 = 0x20;
                        sym = (tagSYM *)sym->field_10;
                    } else {
                        sym = (tagSYM *)sym->field_28;
                    }
                }
            }
        }
        if (next == end)
            break;
        t = next;
    }
    return changed;
}
