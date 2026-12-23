// DebugInfoClasses::DebugSSymbols::db_locals (dbg.obj): writes the local symbols of one function.
struct tagLOCSYMNODE;
struct tagLOCBLK;

struct tagLOCSYMNODE {
    tagLOCSYMNODE *next;    // 0
    void *sym;             // 4
};
struct tagLOCBLK {
    short depth;            // 0
    char field_2[2];
    tagLOCSYMNODE *syms;    // 4
    char field_8[4];
    tagLOCBLK *next;        // 0xc
    tagLOCBLK *field_10;    // 0x10
};

struct tagFUNC;
struct tagSYMBOL;

struct DbgTls {
    char pad0[0xdbd4];
    tagLOCBLK *locBlk;      // 0xdbd4
    char pad1[0xf4];
    tagFUNC *function;      // 0xdccc
    char pad2[0x24];
    int globoptFlag;        // 0xdcf4
};
extern __declspec(thread) DbgTls tls_0;
extern int tls_index;
extern int FWvmSafe;

namespace DebugInfoClasses {
class DebugSSymbols {
    int db_locals(tagSYMBOL *sym, int n);
    void db_blockstart(tagSYMBOL *, int, int);
    void db_blockend();
};
}

void db_symbol(DebugInfoClasses::DebugSSymbols *, void *sym, int flag);

struct tagFUNC {
    char field_0[0x2c];
    void *field_2c;         // 0x2c
    char field_30[0xb4];
    unsigned flags_e4;      // 0xe4
};

int LexicalBlockFindBinaryLocationByFunction(void *, tagLOCBLK *, int *, int *);

namespace std {
template <class T> struct less { };
template <class K> class _Tree {
public:
    void *find(const K &key);
};
}

// @ 0x100feab0 open 58% partial: only the 2005-shape skeleton is reconstructed (walk of the lexical blocks, db_symbol loop, recursion); the 2012-only std::set<tagLOCBLK*> traversal and the LexicalBlockFindBinaryLocationByFunction guards are missing, and the frame is 0x18 vs 0x2c 58%
int DebugInfoClasses::DebugSSymbols::db_locals(tagSYMBOL *sym, int n)
{
    if (tls_0.locBlk == 0)
        return n;
    int merged = tls_0.globoptFlag != 0 && FWvmSafe == 0;
    int opened = 0;
    short depth0 = tls_0.locBlk->depth;
    do {
        tagLOCBLK *b = tls_0.locBlk;
        if (b->depth < depth0)
            return n;
        if (b->syms == 0 || b->depth < 3 || merged) {
            opened = 0;
        } else {
            int start, end;
            if (LexicalBlockFindBinaryLocationByFunction(sym, b, &start, &end)) {
                opened = 1;
                db_blockstart(sym, start, end - start);
            } else {
                opened = 0;
            }
        }
        for (tagLOCSYMNODE *node = b->syms; node; node = node->next) {
            if (n >= 500) {
                if (!(tls_0.function->flags_e4 & 0x80000))
                    break;
            }
            n++;
            db_symbol(this, node->sym, b->depth == 1);
        }
        tls_0.locBlk = b->next;
        if (tls_0.locBlk != 0 && depth0 < tls_0.locBlk->depth)
            n = db_locals(sym, n);
        if (opened)
            db_blockend();
    } while (tls_0.locBlk != 0);
    return n;
}
