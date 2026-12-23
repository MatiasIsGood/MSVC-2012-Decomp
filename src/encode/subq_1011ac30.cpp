// @ 0x1011ac30 open 71% layout: profile block order; funclet walk / section-loop shape guessed, the original splits the emit loop from the walk and merges blocks differently, plus regalloc
// EncEmitFuncDelayedEmit: emits the delayed debug sections of a function and of
// its funclets, promotes the symbols whose emission was deferred, and rebuilds
// the EH tables (encode.obj).
struct tagFUNC;
struct tagEHLIST;
struct tagEHSTATE;
struct tagSYMLIST;
struct tagSYMBOL;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };

struct tagEHSTATE {
    int field_0;
    int kind;              // 0x04
    char field_8[0x40];
    tagFUNC *funclet;      // 0x48
};
struct tagEHLIST {
    tagEHSTATE *state;
    tagEHLIST *next;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};

// The thread state; only the fields this function touches.
struct ThreadState {
    char field_0[0xdbd8];
    tagSYMLIST *deferredHead;   // 0xdbd8
    tagSYMLIST *deferredTail;   // 0xdbdc
    char field_dbe0[0xdccc - 0xdbe0];
    tagFUNC *func;             // 0xdccc
    char field_dcd0[0x123f4 - 0xdcd0];
    int field_123f4;           // 0x123f4
};
extern __declspec(thread) ThreadState tls_8;

struct tagFUNC {
    char field_0[0x30];
    tagEHLIST *states;         // 0x30
    char field_34[0x104 - 0x34];
    void *dbgHead;             // 0x104
};

// Pool block header: the payload starts at +0x10 and `used` is its last header byte.
struct PoolBlockHeader {
    void *field_0;
    void *next;
    unsigned char used;        // 0x08
};
template<int Bytes> struct PooledBuffer {
    void *data;                // 0x00
    unsigned length;           // 0x04
    unsigned size;             // 0x08
    unsigned char ownsBuffer;  // 0x0c
    char storage[Bytes];
};
struct DebugSSectionWriter {
    tagSYMBOL *section;                       // 0x0000
    PooledBuffer<0x1018 - 4 - 0x10> data;      // 0x0004
    PooledBuffer<0x1430 - 0x1018 - 0x10> rel;  // 0x1018
    DebugSSectionWriter *next;                // 0x1430

    void PadLastSubsection();
    unsigned long EmitSection();
};

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void SaveEmittedSymbols(tagFUNC *);
};

tagSYMBOL *__fastcall SsrPromote(tagSYMBOL *, tagFUNC *);
void __fastcall CreateEHTables(tagFUNC *);
void __fastcall CoffAttachDataBuffersToSegments();

// The next funclet of the function after f, walking the function's list of
// exception states (same walk as EncMarkFuncsFirstInSegment).
static __forceinline tagFUNC *NextFunclet(tagFUNC *root, tagFUNC *f, tagEHLIST *&list)
{
    for (;;) {
        if (f == root)
            f = 0;
        else
            list = list->next;
        if (tls_8.field_123f4 || !list)
            break;
        int kind = list->state->kind;
        if (kind == 7 || kind == 8 || kind == 6)
            break;
        if (kind == 5)
            return list->state->funclet;
    }
    return list && !tls_8.field_123f4 ? list->state->funclet : 0;
}

void __fastcall EncEmitFuncDelayedEmit(tagFUNC *func)
{
    tagFUNC *saved = tls_8.func;
    tagEHLIST *list = func->states;
    tagFUNC *f = func;

    tls_8.func = f;
    for (;;) {
        for (DebugSSectionWriter *w = (DebugSSectionWriter *)f->dbgHead; w != 0; w = w->next) {
            w->PadLastSubsection();
            w->EmitSection();
            if (w->rel.ownsBuffer && w->rel.data)
                ((unsigned char *)w->rel.data)[-8] = 0;
            if (w->data.ownsBuffer && w->data.data)
                ((unsigned char *)w->data.data)[-8] = 0;
        }
        f->dbgHead = 0;
        f = NextFunclet(func, f, list);
        if (f == 0)
            break;
        tls_8.func = f;
        for (tagSYMLIST *p = tls_8.deferredHead; p != 0; p = p->next)
            SsrPromote(p->sym, func);
        tls_8.deferredHead = 0;
        tls_8.deferredTail = 0;
        CreateEHTables(func);
        tls_8.func = func;
        SymbolEmission::SaveEmittedSymbols(func);
    }
    tls_8.func = saved;
    CoffAttachDataBuffersToSegments();
}
