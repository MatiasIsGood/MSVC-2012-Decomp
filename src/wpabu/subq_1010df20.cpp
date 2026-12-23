// Bottom-up walk of a definition for the restrict analysis (wpabu.obj).

struct tagSYM;
enum WPA_PHASE { WPA_PHASE_0 = 0 };

class Tuple {
public:
    void *vtable;           // 0x00
    Tuple *next;            // 0x04
    int opcode;             // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    unsigned char field_e;  // 0x0e
    unsigned char condition;// 0x0f
    unsigned type;          // 0x10
    int field_14;           // 0x14
    Tuple *prev;            // 0x18
    unsigned field_1c;      // 0x1c
    int field_20;           // 0x20
    tagSYM *sym;            // 0x24
    int field_28;           // 0x28
    int field_2c;           // 0x2c
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
};

int WpaSymCanBeRestrict(tagSYM *);
void WpaBottomUpSetSymNoRestrict(tagSYM *, WPA_PHASE);
int WpaTupCanConsiderRestrictSym(Tuple *);
Tuple *WpaBUFindDef(Tuple *);
int WpaSymIsRestrict(tagSYM *, int);
int WpaSymIsGlobal(tagSYM *);
int WpaCallIsUnvisited(Tuple *);
int WpaTupIsRestrictCall(Tuple *);
Tuple *EhFuncletTuples(Tuple *);
void WpaBUProcessDefinitions(Tuple *, WPA_PHASE, int);

// @ 0x1010df20 open 49% layout: the opcode switch and the restrict-symbol walks are only partly reconstructed
void __fastcall WpaBUProcessDefinitions(Tuple *t, WPA_PHASE phase, int first)
{
    if (first != 0) {
        for (; t; t = t->next) {
            if (WpaTupCanConsiderRestrictSym(t)) {
                WpaBottomUpSetSymNoRestrict(t->sym, phase);
                break;
            }
        }
        return;
    }
    if (t->opcode == 0x510) {
        for (t = t->dst; t; t = t->next) {
            if (t->field_1c & 0x20000)
                continue;
            if (t->kind == 2) {
                if (!WpaSymCanBeRestrict(t->sym))
                    continue;
                WpaBottomUpSetSymNoRestrict(t->sym, phase);
                continue;
            }
        }
    } else if (t->opcode == 0x555) {
        Tuple *dst = t->dst;
        if (dst->kind == 2 && WpaSymCanBeRestrict(dst->sym)) {
            if (dst->field_1c & 0x100)
                return;
            if (t->src->kind == 7 || !WpaBUFindDef(t))
                WpaBottomUpSetSymNoRestrict(t->dst->sym, phase);
        }
    } else if (t->opcode == 0x579) {
        Tuple *root = EhFuncletTuples(t);
        for (; root; root = root->next) {
            if (root->flags & 1) {
                WpaBUProcessDefinitions(root, phase, 1);
                break;
            }
        }
    }
}

