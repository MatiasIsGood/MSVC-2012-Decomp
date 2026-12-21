// Whether a definition of num intervenes between two tups in the same block.
struct tagNCOLBLOCKDATA;

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned num;                                   // 0x4
};

extern __declspec(thread) tagNCOLBLOCKDATA **tls_f650;

// @ 0x100ca070 forced 0,10,11,1,2,9,13,14,3,4,5,6,12,7,8~
int NColInterveningDef(unsigned a, unsigned b, tagNCOLTUPNUMLIST *list)
{
    tagNCOLBLOCKDATA *block = tls_f650[b];
    for (; list; list = list->next) {
        unsigned num = list->num;
        if (num == a || tls_f650[num] != block)
            continue;
        if (num < b ? (a < num || a >= b) : (a >= b && a < num))
            return 1;
    }
    return 0;
}
