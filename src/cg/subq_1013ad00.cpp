// Recursion inside one strongly connected component of the call graph.
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHCALLSITE;
struct tagSYMBOL;

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };

struct tagCGNLIST {
    tagCALLGRAPHNODE **nodes;
    long top;
    unsigned long capacity;
};

struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;             // 0
    char field_4[4];
    int field_8;                            // 8
    unsigned short field_c;                 // 0xc
    char field_e[2];
};

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;                 // 0
    tagCALLGRAPHEDGE *callerNext;           // 4
    tagCALLGRAPHNODE *caller;               // 8
    tagCALLGRAPHNODE *callee;               // 0xc
    tagCALLGRAPHCALLSITE *callSites;        // 0x10
    unsigned char field_14;                 // 0x14
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;                 // 0
    tagSYMBOL *symbol;                      // 4
    char field_8[4];
    tagCALLGRAPHEDGE *callees;              // 0xc
    tagCALLGRAPHEDGE *callers;              // 0x10
    char field_14[0x7c];
    union {
        unsigned field_90;                  // 0x90
        struct {
            unsigned field_90_0 : 31;
            unsigned down : 1;
        };
    };
    char field_94[0x1e];
    unsigned char flags_b2;                 // 0xb2
    char field_b3[0x49];
    union {
        unsigned flags_fc;                  // 0xfc
        struct {
            unsigned field_fc_0 : 2;
            unsigned sccState : 2;
            unsigned field_fc_4 : 28;
        };
    };
};

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
void CgNodeStackPush(tagCGNLIST *stack, tagCALLGRAPHNODE *node);
tagCALLGRAPHNODE **CgNodeStackTop(tagCGNLIST *stack);
void __fastcall PogoCgMarkRecursiveCallee(tagCALLGRAPHEDGE *edge);
char *__fastcall und_name_aux(tagSYMBOL *sym, int, int);
int __cdecl PogoWriteLog(const char *format, ...);

// @ 0x1013ad00 open 93% layout: every instruction is there; the profile put the Pogo blocks in the cold area, this build keeps them inline; prove_layout refused (not layout) and the forced order needs a cold-target inversion
void CgIdentifyRecursionInSccNode(tagCALLGRAPHNODE *node, tagCGNLIST *stack)
{
    node->flags_fc = (node->flags_fc & ~4u) | 8u;
    CgNodeStackPush(stack, node);
    unsigned char down = (node->field_90 >> 31) & 0x101;
    for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->next) {
        if (edge->field_14 & 1) {
            if (PogoMasterFlag.value) {
                for (tagCALLGRAPHCALLSITE *site = edge->callSites; site; site = site->next)
                    site->field_8 = -1;
            }
            continue;
        }
        if (down && (edge->field_14 & 0x10))
            continue;
        unsigned state = edge->callee->sccState;
        if (state == 1) {
            CgIdentifyRecursionInSccNode(edge->callee, stack);
        } else if (state != 0) {
            edge->field_14 |= 1;
            if (Ltcg.value) {
                if (edge->callee != node) {
                    edge->callee->flags_b2 |= 2;
                    for (tagCALLGRAPHNODE **p = CgNodeStackTop(stack); p && *p != edge->callee; p--) {
                        (*p)->flags_b2 |= 2;
                        if (stack->nodes == p)
                            break;
                    }
                } else {
                    node->flags_b2 |= 1;
                }
            }
            if (PogoMasterFlag.value) {
                PogoCgMarkRecursiveCallee(edge);
                PogoWriteLog("%s -> ", und_name_aux(node->symbol, 0, 1));
                PogoWriteLog("%s is a recursive arc\n", und_name_aux(edge->callee->symbol, 0, 1));
            }
        }
    }
    node->sccState = 0;
    stack->top--;
}
