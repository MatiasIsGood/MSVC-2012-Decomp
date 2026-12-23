// Builds the call graph nodes and edges for the functions of the module.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char storage;      // 0x34
    char field_35[6];
    unsigned bits;              // 0x3b
};
#pragma pack(pop)
char *getmem(unsigned pool, unsigned size);
struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;   // 0x00
    char field_4[8];
    unsigned short depth;         // 0x0c
};
struct tagCALLGRAPHEDGE {
    char field_0[0x10];
    tagCALLGRAPHCALLSITE *sites;   // 0x10
};
struct tagCFGNODE {
    tagCFGNODE *next;             // 0x00
    tagSYMBOL *sym;               // 0x04
    unsigned short field_8;       // 0x08
    unsigned char field_a;        // 0x0a
    char field_b[0x14];
    void *field_14;               // hmm
    char field_18[0x7e];
    void *field_96;               // 0x96
};
extern tagCFGNODE *CGnodes;
extern __declspec(thread) char tls_0[];
extern int Ltcg;
extern int OptRef;
extern int PogoMasterFlag;
tagSYMBOL *__fastcall symlook(unsigned name);
tagCALLGRAPHEDGE *__fastcall CgAddCallEdgeInteral(tagCFGNODE *node, tagSYMBOL *sym, int a);
tagCALLGRAPHCALLSITE *__fastcall MscListNewCallsite(void *pool);
void __fastcall CgRemoveUnreachable();
void __fastcall CgIdentifyRecursion();
void __fastcall CgPropagateInstantiate();
void __fastcall PogoCgInitCallGraph();
void CgBottomUpOrder(int a);
template<int N, class T> T *Allocate(unsigned *state);
extern tagCFGNODE *CallGraphInstance;

// @ 0x10115bb0 open 44% partial: only the head is reconstructed (CGnodes walk, TLS 0x850/0x854 setup, the per-node symlook/0x8000/storage-4 filter, CgAddCallEdgeInteral with a MscListNew callsite, depth words at 0xf4/0xf6, then OptRef/PogoMasterFlag/Ltcg tails); the pool allocator inline and the cold blocks are not
void __fastcall CgBuildCallGraph()
{
    tagCFGNODE *node = CGnodes;
    unsigned depth = 0;
    if (node) {
        char *tls = tls_0;
        depth = 1;
        if (Ltcg) {
            node->field_96 = getmem(0x12, 0x20);
            *(void **)(tls + 0x850) = *(void **)((char *)node->sym + 8);
            *(void **)(tls + 0x854) = *(void **)(*(char **)(tls + 0x850) + 4);
            for (tagCFGNODE *n = (tagCFGNODE *)node->field_14; n; n = n->next) {
                tagSYMBOL *s = n->sym;
                if (!s || (unsigned)s < 0x20)
                    continue;
                if (!(n->field_a & 1)) {
                    s = symlook((unsigned)s);
                    n->sym = s;
                    if (!s)
                        continue;
                    n->field_a |= 1;
                }
                if (s->storage != 4 || !(s->bits & 0x8000))
                    continue;
                unsigned count = n->field_8;
                if (count) {
                    unsigned left = count - 1;
                    depth++;
                    tagCALLGRAPHEDGE *edge = CgAddCallEdgeInteral(node, s, 0);
                    if (edge) {
                        tagCALLGRAPHCALLSITE *site = MscListNewCallsite(0);
                        site->next = edge->sites;
                        edge->sites = site;
                        site->depth = depth;
                    }
                    while (left)
                        left--;
                }
            }
        }
        *(unsigned short *)((char *)CGnodes + 0xf4) = depth + 1;
        *(unsigned short *)((char *)CGnodes + 0xf6) = depth + 1;
        node = CGnodes->next;
    }
    if (OptRef)
        CgRemoveUnreachable();
    if (!PogoMasterFlag)
        CgIdentifyRecursion();
    if (Ltcg) {
        CallGraphInstance = Allocate<0xbc, tagCFGNODE>(&depth);
        CgBottomUpOrder(PogoMasterFlag == 0);
    }
    (void)PogoCgInitCallGraph;
    (void)CgPropagateInstantiate;
}
