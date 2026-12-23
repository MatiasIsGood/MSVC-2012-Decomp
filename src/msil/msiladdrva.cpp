// Records a data RVA in the sorted list of RVAs the method refers to, once.
struct RVAMapStruct;
struct RvaNode;
struct RvaLink {
    RvaNode *next;
};
struct RvaNode : RvaLink {
    unsigned long rva;
    RVAMapStruct *map;
    int field_c;
    int token;
};
struct RvaList : RvaLink {
    RvaNode *tail;
};
extern RvaList g_103fa174;
char *getmem(unsigned, unsigned);
RVAMapStruct *MSILGetRvaMapElem(unsigned long);
// @ 0x101f9f20 forced frame align pad; copyprop L11#1 off
void MSILAddRVA(unsigned long rva, int token)
{
    RvaLink *prev = g_103fa174.tail;
    if (!prev || rva < g_103fa174.tail->rva) {
        prev = &g_103fa174;
        if (g_103fa174.next) {
            RvaNode *n = g_103fa174.next;
            do {
                if (rva <= n->rva)
                    break;
                prev = n;
                n = prev->next;
            } while (n);
        }
    }
    if (prev->next && rva == prev->next->rva)
        return;
    RvaNode *node = (RvaNode *)getmem(0, sizeof(RvaNode));
    node->rva = rva;
    node->map = MSILGetRvaMapElem(rva);
    node->token = token;
    node->next = prev->next;
    prev->next = node;
    if (!node->next)
        g_103fa174.tail = node;
}
