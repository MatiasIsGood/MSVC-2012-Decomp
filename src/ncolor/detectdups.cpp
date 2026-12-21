// Clear duplicate-spill state on every applicable symbol in each allocation block.
struct tagFUNC;
struct Symbol {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0x2f];
    unsigned field_38, field_3c, field_40, field_44;
    char pad_48[0x1c];
};
struct SymbolBlock {
    SymbolBlock *next;
    Symbol *end;
    int field_8;
    Symbol entries[1];
};
struct SymbolTable {
    char pad_0[0x10];
    SymbolBlock *blocks;
};
struct Pair {
    Pair *next;
    int field_4, field_8;
};
struct State {
    char pad_0[0xdcf4];
    int enabled;
    char pad_dcf8[0xf6bc - 0xdcf8];
    Pair head;
    unsigned count;
    Pair *tail;
    char pad_f6d0[0x11534 - 0xf6d0];
    SymbolTable *symbols;
};
extern __declspec(thread) State tls_0;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

void NColDdsDetermineCandidatePairs(tagFUNC *);
void NColDdsCalcGenKill(tagFUNC *);
void NColDdsPropagateLiveness(tagFUNC *);
void NColDdsVerifyLegalRenames(tagFUNC *);
int NColDdsRemaining();
void NColDdsRenameCandidates(tagFUNC *);

// @ 0x1017a7c0 forced 0,13,1,2,8,9,10,11,12,3,7,4,6,5; shrinkwrap off
void NColDetectDuplicateSpills(tagFUNC *func)
{
    if (!tls_0.enabled || FWvmSafe.value)
        return;
    for (SymbolBlock *b = tls_0.symbols->blocks; b; b = b->next) {
        for (Symbol *s = b->entries; s < b->end; ++s) {
            if (s->kind == 0x10)
                continue;
            s->field_38 = 0;
            s->field_3c = 0;
            s->field_40 = 1;
            s->field_44 = 0;
        }
    }
    tls_0.head.next = 0;
    tls_0.count = 0;
    tls_0.tail = &tls_0.head;
    NColDdsDetermineCandidatePairs(func);
    if (tls_0.tail != &tls_0.head) {
        NColDdsCalcGenKill(func);
        NColDdsPropagateLiveness(func);
        NColDdsVerifyLegalRenames(func);
        if (NColDdsRemaining())
            NColDdsRenameCandidates(func);
    }
}
