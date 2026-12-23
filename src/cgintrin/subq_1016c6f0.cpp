// Lowers the string intrinsics: turns a call tuple into the equivalent tmp/sym operations.

class Tuple;
struct tagFUNC;
struct tagSYMBOL;

class Tuple {
public:
    Tuple *prev;               // 0x00
    Tuple *next;               // 0x04
    int opcode;                // 0x08
    unsigned char kind;        // 0x0c
    unsigned char iflags;      // 0x0d
    char field_0e[2];
    int field_10;              // 0x10
    char field_14[0x10];
    tagSYMBOL *sym;            // 0x24
    char field_28[0xc];
    Tuple *src;                // 0x30
    Tuple *field_34;           // 0x34
    char field_38[0x10];
    unsigned short intrinsic;  // 0x48
};

struct tagSymExt {
    char field_0[0x10];
    int field_10;             // 0x10
};

struct tagSYMBOL {
    char field_0[0xc];
    tagSymExt *field_c;       // 0x0c
    char field_10[8];
    Tuple *def;               // 0x18
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_0[];
extern void *g_103fa5bc;
extern void *g_103fa5cc;

void __fastcall SymSetSyDef(tagSYMBOL *sym, Tuple *def);
void __fastcall ChangeToSym(Tuple *t);
void __fastcall MscStringCopy(tagFUNC *f, Tuple *t, int flag);
void __fastcall MscStringSet(tagFUNC *f, Tuple *t, int flag);
void __fastcall MscStringLen(tagFUNC *f, Tuple *t);
void __fastcall MscStringCat(tagFUNC *f, Tuple *t);
void __fastcall MscCompare(tagFUNC *f, Tuple *t);
void __fastcall SzoRetypeLeaf(void *sym, int type);
void __fastcall ReplaceSrc(Tuple *t, Tuple *src, Tuple *newSrc);
void __fastcall AppendSrc(Tuple *t, Tuple *src);
void __fastcall Remove(Tuple *t);
Tuple *__fastcall MakeDataAddr(int opcode, Tuple *t, int addr);
Tuple *__fastcall MakeTmpUnary(int opcode, Tuple *t, int *type);
void __fastcall error(int, const char *, int);
void __fastcall fatal(int, const char *, int);
Tuple *__fastcall InsertBefore(Tuple *t);

// The common front of every case: the operand must be a symbol with a definition,
// which is turned into a plain symbol tuple.
static __forceinline int CgiOperandSym(Tuple *call, Tuple **out)
{
    Tuple *t = call->field_34;
    int bit = 1 << t->kind;
    *out = t;
    if ((bit & 6) == 0)
        return 0;
    if (t->sym->def == 0)
        return 0;
    if (t->sym->field_c->field_10 == 0) {
        t->sym->def = 0;
        return 0;
    }
    SymSetSyDef(t->sym, 0);
    ChangeToSym(t);
    return 1;
}

// @ 0x1016c6f0 open 56% layout: 13-case switch over the intrinsic id; the case bodies are reconstructed from the cold blocks (operand must be a sym with a def, then SymSetSyDef/ChangeToSym and a MscString* helper), but the exact case grouping and the profile-moved block order differ 56%
Tuple *__fastcall CgiIntrin(tagFUNC *func, Tuple *call)
{
    switch (call->intrinsic) {
    case 0xaa:
    case 0xa5:
    case 0x34d:
        if (*(int *)(tls_0 + 0x123ec) != 0) {
            Tuple *t;
            if (CgiOperandSym(call, &t))
                MscStringCopy(func, call, 0);
        }
        break;
    case 0xa4:
        if (*(int *)(tls_0 + 0x123ec) != 0) {
            Tuple *t;
            if (CgiOperandSym(call, &t))
                MscStringCopy(func, call, 1);
        }
        break;
    case 0xa6:
    case 0x34e:
        if (*(int *)(tls_0 + 0x123ec) != 0) {
            Tuple *t;
            if (CgiOperandSym(call, &t))
                MscStringSet(func, call, 1);
        }
        break;
    case 0xa7:
    case 0x34f:
        if (*(int *)(tls_0 + 0x123ec) != 0) {
            Tuple *t;
            if (CgiOperandSym(call, &t))
                MscStringLen(func, call);
        }
        break;
    case 0xa8:
        SzoRetypeLeaf((void *)call->field_34, (int)g_103fa5cc);
        call->field_10 = (int)g_103fa5cc;
        break;
    case 0xdd:
        if (call->src->next != 0) {
            Tuple *t = call->src->next->sym->def;
            if (t->src->kind == 7) {
                error(0x294, (const char *)g_103fa5bc, 1);
                fatal(0x17f5, (const char *)g_103fa5bc, 1);
            }
            t = t->src;
            if ((1 << t->kind) & 6) {
                if (t->sym->def != 0) {
                    Tuple *sym = t->sym->def;
                    if (sym->kind == 6)
                        break;
                    if (sym->kind == 3) {
                        Tuple *d = MakeDataAddr(0x4fc, (Tuple *)call->field_34->sym, (int)InsertBefore);
                        Tuple *u = MakeTmpUnary(0x50d, d, (int *)g_103fa5bc);
                        Remove(t);
                        ReplaceSrc(call, call->src->next, u->field_34);
                        break;
                    }
                    if (sym->kind != 2)
                        break;
                    Tuple *d = MakeDataAddr(0x4fc, (Tuple *)call->field_34->sym, (int)InsertBefore);
                    Tuple *u = MakeTmpUnary(0x50d, d, (int *)g_103fa5bc);
                    AppendSrc(call, u->field_34);
                }
            }
        }
        break;
    case 0x34c:
        if (call->src->next != 0) {
            Tuple *t = call->src->next->sym->def;
            Tuple *d = MakeDataAddr(0x4fc, (Tuple *)call->field_34->sym, (int)InsertBefore);
            Tuple *u = MakeTmpUnary(0x50d, d, (int *)g_103fa5bc);
            ReplaceSrc(call, call->src->next, u->field_34);
        }
        break;
    default:
        break;
    }
    return call;
}
