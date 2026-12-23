// misc.obj: MscAllocateSegments - assign addresses to the segments waiting in ToBeAllocatedSegs.
struct tagSYMLIST {
    tagSYMLIST *next;    // 0
    void *sym;           // 4
    char field_8[8];
    int field_10;        // 0x10
    char field_14[0x33];
    unsigned char field_47;  // 0x47
    unsigned char field_48[4];
    unsigned char field_4c;  // 0x4c
};
struct tagMERGE {
    tagSYMLIST *first;   // 0
    tagSYMLIST *last;    // 4
};
extern tagMERGE *ToBeAllocatedSegs;
extern int Ltcg;
extern int OptRef;

tagSYMLIST *__fastcall sub_MscListGetTail(tagSYMLIST *);
int __fastcall MdmDataAlignment(void *);
void *__fastcall allocateSortedSsr(void *, tagSYMLIST *);
int __fastcall MscDeleteUnrefSsr(tagSYMLIST *);
int __fastcall MscShouldFillGapPartially(int, int, int);
int __fastcall MscCompareSymPriority(unsigned, tagSYMLIST *, tagSYMLIST *);

// @ 0x10122980 open 17% partial: only the entry (MscListGetTail), the per-segment alignment/gap test loop skeleton and the ToBeAllocatedSegs drain are sketched; the sorted-SSR bookkeeping, the merge sort and most block conditions are missing
tagSYMLIST *__fastcall MscAllocateSegments(tagSYMLIST *list)
{
    tagSYMLIST *tail = sub_MscListGetTail(list);
    tagSYMLIST *last = tail;
    tagSYMLIST *seg = ToBeAllocatedSegs->first;
    int prevEnd = -1;
    int prevStart = -1;
    while (seg != 0) {
        void *sym = seg->sym;
        int align = MdmDataAlignment(sym);
        int mask = align - 1;
        int size = seg->field_10;
        int ok;
        if (((unsigned long)seg & mask) != 0)
            ok = MscShouldFillGapPartially(size, seg->field_10, align);
        else
            ok = 1;
        if ((seg->field_47 & 0x20) == 0 && MscDeleteUnrefSsr(seg))
            ;
        void *ssr = allocateSortedSsr(sym, seg);
        if (ssr != 0 && (*(unsigned *)((char *)ssr + 0x20) & 0x480) != 0) {
            last->next = seg;
            last = seg;
            seg->next = 0;
            prevEnd = size;
            prevStart = size;
        }
        seg = seg->next;
    }
    ToBeAllocatedSegs->first = 0;
    return list;
}

