// Works out which scope each local of a function belongs to, after scopes were moved or copied (interf.obj).

class Tuple;

struct tagSYMBOL {
    unsigned char field_0[0x28];
    unsigned long key;              // 0x28
};

struct SymBase {
    unsigned char field_0[4];
    tagSYMBOL *symbol;              // 0x04
    unsigned char field_8[0x38 - 8];
    Tuple *scope;                   // 0x38: the marker that begins the symbol's scope
};

struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08: 4 a local
    unsigned char field_9[3];
    SymBase *base;                  // 0x0c
};

struct ScopeLocal {
    ScopeLocal *next;               // 0x00
    tagSYMBOL *symbol;              // 0x04
};

struct tagTUPLIST {
    tagTUPLIST *next;               // 0x00
    Tuple *tuple;                   // 0x04
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08: 0x598 a scope begins, 0x599 it ends
    unsigned char kind;             // 0x0c: 2 a symbol, 3 a symbol's address
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[0x24 - 0xe];
    tagSYM *sym;                    // 0x24
    ScopeLocal *locals;             // 0x28: a marker's
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

// The map from the front end's symbols to ours.
struct SymMapEntry {
    SymMapEntry *next;              // 0x00
    tagSYMBOL *symbol;              // 0x04
    tagSYM *sym;                    // 0x08
};

char *getmem(unsigned pool, unsigned size);
int ItfBlockHasBeenClosed(Tuple *scope, tagTUPLIST *closed);

extern __declspec(thread) SymMapEntry *tls_858[0x400];
extern __declspec(thread) tagTUPLIST *tls_ece8;     // the scopes that have ended

static __forceinline tagSYM *Lookup(tagSYMBOL *symbol)
{
    SymMapEntry **map = tls_858;
    __assume(map != 0);
    SymMapEntry *entry = map[symbol->key & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    return entry ? entry->sym : 0;
}

static __forceinline void SetScope(tagSYM *sym, Tuple *scope)
{
    SymBase *base = sym->base;
    if (base->symbol && sym->kind == 4 && !base->scope)
        base->scope = scope;
}

// @ 0x1017a100 open 85% regalloc: one reload is all that is left when frame align on, the block order, cse L6#4 and L6#5 off (both together, one alone does nothing), prev and op#1 in ecx, scope in ebx and the slots of outer and the thread base exchanged are forced: the original reloads edi (the thread base) at the end of both arms that used it for owner, this build once where they join
Tuple *ItfRepairOneScope(Tuple *scope, Tuple *outer)
{
    ScopeLocal *prev = 0;
    for (ScopeLocal *local = scope->locals; local; local = local->next) {
        tagSYMBOL *symbol = local->symbol;
        if (Lookup(symbol)) {
            SymBase *base = Lookup(symbol)->base;
            Tuple *owner = base->scope;
            if (!owner) {
                base->scope = scope;
            } else {
                // Another scope has it already: it moves there, or out of all of them when that one has ended.
                if (ItfBlockHasBeenClosed(owner, tls_ece8)) {
                    base->scope = outer;
                    owner = outer;
                }
                ScopeLocal *moved = (ScopeLocal *)getmem(0, sizeof(ScopeLocal));
                moved->symbol = symbol;
                moved->next = owner->locals;
                owner->locals = moved;
                ScopeLocal *next = local->next;
                if (prev)
                    prev->next = next;
                else
                    scope->locals = next;
                continue;
            }
        }
        prev = local;
    }
    Tuple *t = scope->next;
    while (t) {
        if (t->opcode == 0x598) {
            t = ItfRepairOneScope(t, outer);
            continue;
        }
        if (t->opcode == 0x599) {
            t->locals = scope->locals;
            t = t->next;
            tagTUPLIST *closed = (tagTUPLIST *)getmem(8, sizeof(tagTUPLIST));
            closed->tuple = scope;
            closed->next = tls_ece8;
            tls_ece8 = closed;
            break;
        }
        if (t->flags & 1) {
            for (Tuple *op = t->dst; op; op = op->next)
                if (op->kind == 2)
                    SetScope(op->sym, scope);
            for (Tuple *op = t->src; op; op = op->next)
                if (op->kind == 2 || op->kind == 3)
                    SetScope(op->sym, scope);
        }
        t = t->next;
    }
    return t;
}
