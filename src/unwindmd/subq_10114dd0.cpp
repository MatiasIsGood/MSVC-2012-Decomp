// @ 0x10114dd0 open 100% regalloc: whole-program dead argument and callee-preserved registers; block order

struct tagFUNC;

struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;                 // 0x0c
};

struct tagWRAPRGN {
    char field_0[0x10];
    tagWRAPRGN *parent;              // 0x10
    char field_14[0x18];
    unsigned char field_2c;         // 0x2c
    unsigned char prologSize;       // 0x2d
    unsigned char slots;            // 0x2e
    unsigned char frameRegister : 4;
    unsigned char frameOffset : 4;
    int field_30;
    tagUWLIST *codes;               // 0x34
    char field_38[0x20];
    unsigned char flags;            // 0x58
};

int UWShouldEmitEpilogUnwind();
tagWRAPRGN *__fastcall UWFindEmittedParent(tagWRAPRGN *r);
tagUWLIST *__fastcall UWBuildEpilogUnwindOpList(tagFUNC *f, tagWRAPRGN *w,
                                                unsigned int &a, int &b, int &c);
tagUWLIST *__fastcall UWMakeEpilogUnwindOp(tagUWLIST *prev, unsigned char b, unsigned char a);
template <class T> T *__fastcall MscRevList(T *list);
extern template tagUWLIST *__fastcall MscRevList<tagUWLIST>(tagUWLIST *);

int __fastcall UWBuildEpilogUnwindCodes(tagFUNC *f, tagWRAPRGN *w)
{
    if (!UWShouldEmitEpilogUnwind())
        return 0;
    if ((!w->parent || !UWFindEmittedParent(w)) && !w->codes)
        return 0;
    if (w->flags & 8)
        return 0;
    unsigned int a = 0;
    int b;
    int c;
    tagUWLIST *list = UWBuildEpilogUnwindOpList(f, w, a, b, c);
    if (!c)
        return c;
    int nonEmpty = list != 0;
    int total = 0;
    int odd = 0;
    for (tagUWLIST *p = list; p; p = p->next)
        total += p->slots;
    if (!nonEmpty && !b) {
        w->field_2c = (unsigned char)((w->field_2c & 0xfa) | 2);
        return 0;
    }
    total++;
    if (total & 1) {
        odd = 1;
        total++;
    }
    if (w->slots + total > 0x100)
        return 0;
    w->field_2c = (unsigned char)((w->field_2c & 0xfa) | 2);
    list = MscRevList(list);
    if (odd)
        list = UWMakeEpilogUnwindOp(list, 0, 0);
    while (list) {
        tagUWLIST *next = list->next;
        list->next = w->codes;
        w->slots++;
        w->codes = list;
        list = next;
    }
    tagUWLIST *op = UWMakeEpilogUnwindOp(w->codes, (unsigned char)a, b == 1);
    op->slots = 1;
    w->slots++;
    w->codes = op;
    return c;
}
