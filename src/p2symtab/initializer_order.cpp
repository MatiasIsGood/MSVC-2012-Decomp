struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagILMAP { char *cursor; };
struct tagMOD {
    tagMOD *next;
    void *context;
    char field_8[0x1c];
    void *field_24;
    char field_28[0x22c];
    tagFILEMAPLIST *files;
    tagOBJMAPLIST *objects;
    char field_25c[0x24];
    tagILMAP map;
    char field_284[0x104];
    unsigned flags;
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x5c];
    tagSYMBOL *next;
    tagSYMBOL **prevLink;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) void *tls_854;
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void process_initil(tagILMAP *);
void SsrSortInitializerEvalOrder(tagSYMBOL *, tagSYMBOL *);

// @ 0x100fbc30 forced 0,6,1,3,4,5,7/2; speed off
void read_initil()
{
    for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
        tls_854 = tls_850->context;
        if (Fcvtcil.value && !(tls_850->flags & 2))
            continue;
        if (!(tls_850->flags & 4))
            process_initil(ModGetILMap(&tls_850->map, tls_850->files, tls_850->objects, 3));
    }
}

// @ 0x100f27e0 forced 0,1,2,15,3,4,11,12,13,14,5,6,7,8,10,9; reg link edx; copyprop L3#15 off; reg last ebx; reg tail edi; speed off
void SsrOrderInitializer()
{
    tagSYMBOL *first = 0, *tail = 0, *last = 0;
    if (!Eentry_list.value || (ModListHead.value->flags & 4) || ModListHead.value->field_24 == last) // last supplies zero in EBX.
        return;
    tagSYMBOL **link = &Eentry_list.value;
    while (tagSYMBOL *sym = *link) {
        if (sym->flags & 0x400000) {
            *link = sym->next;
            if (*link)
                (*link)->prevLink = link;
            if (tail) {
                tail->next = sym;
                sym->prevLink = &tail->next;
            } else {
                first = sym;
                sym->prevLink = &first;
            }
            tail = sym;
            tail->next = 0;
        } else {
            link = &sym->next;
            last = sym;
        }
    }
    SsrSortInitializerEvalOrder(first, last);
}
