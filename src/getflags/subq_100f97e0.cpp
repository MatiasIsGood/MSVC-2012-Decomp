// getflags: command-line cracking for the back end.
// @ 0x100f97e0 open 93% regalloc: one frame word short (original spills p2wcsdup result and d+1), row/kind registers differ, profile block order not reproducible 93%
typedef unsigned short WChar;

struct cmdtab {
    const WChar *m_name;    // 0
    void *m_target;         // 4
    char m_ret;             // 8
    unsigned char m_kind;   // 9
    unsigned short m_pad;   // a
};

struct letter {
    int ch;                 // 0
    int kind;               // 4
    void *target;           // 8
};

struct subentry {
    const WChar *name;      // 0
    int field_4;            // 4
    int *target;            // 8
    int value;              // c
};

struct s_list {
    int count;              // 0
    void *items[200];       // 4
};

extern WChar *g_103f9894;
extern int g_1003a688;

int __fastcall tailsubstr(const WChar *a, const WChar *b, int);
int __fastcall getnumber(const WChar *text);
WChar *__fastcall p2wcsdup(const WChar *s);
__declspec(noreturn) void __cdecl fatal(int, ...);
void __fastcall assert(int, int);

void __fastcall substr(const cmdtab *e, const WChar *arg, int)
{
    switch (e->m_kind) {
    case 1:
        *(int *)e->m_target = 1;
        break;
    case 5:
        *(int *)e->m_target = 0;
        break;
    case 0x22:
        *(const WChar **)e->m_target = arg;
        break;
    case 0x23: {
        WChar c = *arg;
        while (c != 0) {
            letter *row = (letter *)e->m_target;
            while (row->ch != 0 && (char)row->ch != c)
                row++;
            if (row->ch == 0)
                fatal(0x30, *arg, g_103f9894);
            switch (row->kind) {
            case 1:
                *(int *)row->target = 1;
                break;
            case 5:
                arg--;
                break;
            case 0x24:
                *(int *)row->target = getnumber(arg);
                while (*arg >= '0' && *arg <= '9')
                    arg++;
                arg--;
                break;
            default:
                assert(g_1003a688, 0xf8);
                break;
            }
            arg++;
            c = *arg;
        }
        break;
    }
    case 0x24:
        *(int *)e->m_target = getnumber(arg);
        break;
    case 0x26: {
        s_list *l = (s_list *)e->m_target;
        if (l->count >= 200)
            fatal(0x5e, e->m_name, arg);
        l->items[l->count++] = (void *)arg;
        break;
    }
    case 0x27: {
        int *target = (int *)e->m_target;
        if (*target != 0) {
            WChar *d = p2wcsdup(e->m_name);
            WChar *end = d + 1;
            WChar *p = d;
            while (*p)
                p++;
            d[p - end - 1] = 0;
            fatal(0x5d, d, *target, arg);
        }
        *target = (int)arg;
        break;
    }
    case 8: {
        subentry *p = (subentry *)e->m_target;
        while (p->name) {
            if (tailsubstr(p->name, arg, 0)) {
                if (p->field_4 != 8)
                    assert(g_1003a688, 0x109);
                *p->target = p->value;
                return;
            }
            p++;
        }
        fatal(0x30, *arg, g_103f9894);
    }
    default:
        assert(g_1003a688, 0x111);
        break;
    }
}
