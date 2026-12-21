#include "decls.h"

// @ 0x10088b20 forced 0,13,1,12,2,3,4,5,6,8,9,10,11,7,14
void __fastcall LurObtainSecondaryIvs(tagLOOP *loop)
{
    tagBLOCK *header = loop->header;
    Tuple *t = header->field_1c->next;
    for (;;) {
        if (t == header->field_20)
            break;
        if (t->opcode == 0x529) {
            tagLUR *lur = loop->lur;
            if (!lur || (lur->field_48 && t->dst->sym != ((Tuple *)lur->field_48)->sym)) {
                for (tagBLOCK *b = loop->header; b != loop->latch->field_0; b = (tagBLOCK *)b->field_0)
                    for (Tuple *x = b->field_1c->next; x != b->field_20; x = x->next)
                        *(unsigned char *)&x->field_24 = 0;
                LurClassifySecondaryLinearCycle(loop, t);
            }
        }
        t = t->next;
    }
}
