// Volatile dependence edges in the scheduler's DAG.
struct tagDAGNODE;

struct tagDAGEDGE;
extern __declspec(thread) tagDAGNODE *tls_da40;
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

void __fastcall DagMakeVolatileDep(tagDAGNODE *node);

// @ 0x100e5400 forced 0,2,1; frame align pad
void __fastcall DagMakeVolatileDep(tagDAGNODE *node)
{
    tagDAGNODE *last = tls_da40;
    if (last)
        DagMakeOrUpdateDep(last, node, 0x2000);
    tls_da40 = node;
}
