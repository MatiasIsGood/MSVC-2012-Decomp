// Checking the references and definitions recorded for a symbol.
struct tagSYM;
struct tagDAGNODE;

struct tagDAGSYMLIST {
    tagSYM *sym;                         // 0
    tagDAGNODE *node;                    // 4
    tagDAGSYMLIST *next;                 // 8
};

class Tuple;

extern __declspec(thread) tagDAGSYMLIST *tls_da58;

int __fastcall ItfSymsPartialInterf(tagSYM *a, tagSYM *b);
struct tagDAGEDGE;
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

void __fastcall DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple);

// Interfere every node that references `sym` with `node`.
// @ 0x100e4e80 forced 0,1,2,4,5,3; frame align pad; counts entry=1000 bi@1.0=0:0:0 fill; speed off
void __fastcall DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple)
{
    tagDAGSYMLIST *e = tls_da58;
    while (e) {
        if (ItfSymsPartialInterf(e->sym, sym))
            DagMakeOrUpdateDep(e->node, node, mode);
        e = e->next;
    }
}
