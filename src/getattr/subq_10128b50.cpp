// getattrib: reads one front-end expression node's attributes from the IL stream.
// build: /GS
struct tagFUNC;
enum p1opcodes_e { P1OP_0 };

struct tagNODE {
    int op;                             // 0x00
    int ty;                             // 0x04
    unsigned short fl;                  // 0x06
    int size;                           // 0x08
    int f0c;                            // 0x0c
    union { __int64 ival; unsigned fval[3]; int lo; void *p; };   // 0x10
    int f1c;                            // 0x1c
    void *sym;                          // 0x20
    union { unsigned char b; short s; int i; void *sym2; };      // 0x24
    unsigned char align;                // 0x28
};

struct tagILMAP {
    unsigned char *cur;                 // 0x00
};

extern unsigned char Expdat_ilattrib[];
extern tagILMAP *PIlPtr;
extern int QuestionHasCorsig;

unsigned keyread(void);
unsigned doread(void);
unsigned short shread(void);
unsigned short short_read(void);
long loread(void);
__int64 int64read_return(void);
void *symtablook(void *symtab, unsigned key);
void do_type(tagNODE *);

// @ 0x10128b50 open 7%
tagNODE *__fastcall getattrib(tagILMAP *il, p1opcodes_e op, tagFUNC *f, tagNODE *n)
{
    (void)il;
    n->op = op;
    switch (Expdat_ilattrib[op]) {
    case 0:
        break;
    case 1:
        do_type(n);
        break;
    case 2:
        if (QuestionHasCorsig != 0 || op != 0x42) {
            n->sym = symtablook((void *)f, keyread());
        }
        break;
    case 6:
        do_type(n);
        if ((n->ty & 0xf000) == 0x5000) {
            n->fval[0] = 0;
            n->fval[1] = 0;
            n->fval[2] = 0;
            break;
        }
        if ((n->ty & 0xfff) == 8) {
            n->ival = int64read_return();
            break;
        }
        n->lo = loread();
        n->ival = (__int64)n->lo;
        break;
    case 7:
        do_type(n);
    case 8:
        n->sym = symtablook((void *)f, keyread());
        break;
    case 9:
        do_type(n);
    case 10:
        n->b = *PIlPtr->cur++;
        break;
    case 0xc:
        n->s = shread();
        break;
    case 0xd:
    case 0x11:
        n->lo = loread();
        n->ival = (__int64)(long)n->lo;
        break;
    case 0xe:
        do_type(n);
        n->sym = symtablook((void *)f, keyread());
        n->sym2 = symtablook((void *)f, keyread());
        break;
    case 0xf:
        shread();
        break;
    case 0x12:
        do_type(n);
        n->i = keyread();
        break;
    case 0x13:
        do_type(n);
        n->i = loread();
        break;
    case 0x14:
        n->lo = loread();
        n->i = loread();
        break;
    case 0x15:
        n->p = symtablook((void *)f, keyread());
        n->sym = symtablook((void *)f, keyread());
        n->i = shread();
        break;
    default:
        break;
    }
    return n;
}
