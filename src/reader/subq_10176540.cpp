// @ 0x10176540 open 65%
// RdrTopStackMerge from reader.obj: merges the top stack entry. The 2005 compiler has the same
// function by name (MSVC-2005-Decomp/c2/modules.h line 3567); its body is not transcribed there,
// so this follows the 17.00 listing.
class Tuple;

struct tagTUPSTACK {
    tagTUPSTACK *field_0;
    Tuple *field_4;
    tagTUPSTACK *field_8;
    int field_c;
    Tuple *field_10;
    Tuple *field_14;
    Tuple *field_18;
};

class Tuple {
public:
    Tuple *field_0;
    Tuple *next;
    int field_8;
    int field_c;
    Tuple *field_10;
    Tuple *field_14;
    Tuple *field_18;
};

extern int g_103ea4cc;
extern __declspec(thread) char tls_0[];

Tuple *RdrTopStackDst(tagTUPSTACK *, int, int);
void InsertListAfter(Tuple *, Tuple *, int);

void __fastcall RdrTopStackMerge(tagTUPSTACK **pstk, Tuple **a, Tuple **b, int keepList)
{
    tagTUPSTACK *p;
    tagTUPSTACK *q;
    Tuple *n;
    Tuple *x14;
    Tuple *x18;

    if (keepList == 0)
        *b = RdrTopStackDst(*pstk, g_103ea4cc, 0);

    p = *pstk;
    x14 = p->field_14;
    p->field_14 = 0;
    x18 = p->field_18;
    p->field_18 = 0;

    q = *pstk;
    n = q->field_4->next;
    if (n == 0) {
        *pstk = q->field_0;
        if (q->field_10 == 0) {
            q->field_4->next = 0;
            q->field_8 = (tagTUPSTACK *)q->field_4;
            q->field_0 = *(tagTUPSTACK **)(tls_0 + 0x108e8);
            *(tagTUPSTACK **)(tls_0 + 0x108e8) = q;
        } else {
            InsertListAfter(q->field_4, q->field_10, 0);
            (*pstk)->field_8 = (tagTUPSTACK *)x14;
        }
    } else {
        tagTUPSTACK *r = (tagTUPSTACK *)n;
        while (r->field_0 != 0)
            r = r->field_0;
        r->field_0 = *(tagTUPSTACK **)(tls_0 + 0x108e8);
        *(tagTUPSTACK **)(tls_0 + 0x108e8) = (tagTUPSTACK *)n;
    }

    if (keepList != 0)
        *a = RdrTopStackDst(*pstk, g_103ea4cc, 0);

    q = *pstk;
    if (q->field_14 == 0) {
        q->field_14 = x14;
        if (x18 != 0)
            q->field_18 = x18;
    }
}
