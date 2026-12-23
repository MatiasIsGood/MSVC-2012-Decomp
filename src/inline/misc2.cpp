// Warning emission, temporary-copy avoidance, LTCG settings and formal rewriting.
#include "fleet/tuple_s012.h"

struct tagSYMBOL;

extern int __fastcall FindUseSym(Tuple *a, unsigned *out, Tuple *b);
extern int __fastcall KilledBetween(Tuple *a, Tuple *b, Tuple *use);
extern int __fastcall TreeKilledBetween(Tuple *a, Tuple *b, Tuple *use);
extern int __stdcall warning(int level, const char *file, const char *text, ...);
extern void *__fastcall get_nonimport(tagSYMBOL *s);
extern const char *__fastcall und_namew(void *p, int n);
extern int WillEmitWarning(tagSYMBOL *s, int a, int b, int c);
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern int g_10304e94;
extern int g_10304e98;
struct tagINLINECONSTS { int values[0x2f]; };
extern tagINLINECONSTS InlNativeConsts, InlNativeByteConsts;
extern __declspec(thread) tagINLINECONSTS tls_eae4;

struct CallTls2 {
    char pad[0x123f4];
    int flag;
};
extern __declspec(thread) CallTls2 tls_123f4;

struct WarnNode {
    WarnNode *next;
    int field_4;
    int field_8;
    tagSYMBOL *sym;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
};

struct WarnTls {
    char pad_0[0x850];
    int save_850;
    int save_854;
    char pad_858[0xdcb0 - 0x858];
    int save_dcb0;
    int save_dcb8;
    char pad_dcbc[0xeba8 - 0xdcbc];
    WarnNode *head;
    void *tail;
    char pad_ebac[0xebac - 0xeba8];
};
extern __declspec(thread) WarnTls tls_850;

// @ 0x10193b00 open layout: whole body present; the TLS-dependent compare and the tree-walk fallback live in cold blocks
int __fastcall CanAvoidTempCopy(Tuple *a, Tuple *b)
{
    unsigned use = 0;
    Tuple *u = (Tuple *)(a->dst ? (long)a->field_24 : 0);
    FindUseSym(a, &use, u);
    unsigned char k = b->kind;
    unsigned one = 1;
    if (((one << k) & 0x18) != 0)
        return 0;
    if (((one << k) & 0x180) != 0)
        return 1;
    if (k == 2)
        return !KilledBetween(a, b, (Tuple *)use);
    if (((one << k) & 6) && *(void **)((char *)((Tuple *)b->field_24) + 0x18))
        return TreeKilledBetween(a, *(Tuple **)((char *)((Tuple *)b->field_24) + 0x18), (Tuple *)use);
    if (!(&tls_123f4)->flag) {
        if ((((unsigned short)a->type.bits ^ (unsigned short)b->type.bits) & 0xfff) == 0)
            return 1;
        return 0;
    }
    if (k == 4 && (*(unsigned *)((char *)((Tuple *)b->field_24) + 0x20) & 0x440))
        return 0;
    return 0;
}

void __fastcall RewriteFormals(Tuple *t);
