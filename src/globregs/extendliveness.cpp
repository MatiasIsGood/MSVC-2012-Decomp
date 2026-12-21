// Extending liveness across blocks in the global-register pass.

enum tagMEMPOOL { tagMEMPOOL_9 = 9 };
struct tagBV;
struct tagSBV;
struct tagBLOCK;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall DoExtendLivenessAux(tagBV *bv, tagBLOCK *a, tagBLOCK *b, tagBV *tmp);
int __fastcall CanExtendLivenessAux(unsigned long bit, tagBLOCK *a, tagBLOCK *b, tagBV *tmp);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit);

extern const unsigned __int64 BIT_masks[];
extern const unsigned int g_100013b4[];

struct tagSBV {
    char pad_0[4];
    unsigned int field_4;
    unsigned int field_8;
};
struct ExtBlock {
    ExtBlock *field_0;
    ExtBlock *field_4;
    ExtBlock *field_8;
    char pad_c[0x28];
    tagBV *field_34;
    char pad_38[0x10];
    tagBV *field_48;
    tagBV *field_4c;
    char pad_50[8];
    tagBV *field_58;
    char pad_5c[0x5c];
    unsigned long field_b8;
};

// @ 0x1016bee0 exact
void DoExtendLiveness(tagBV *bv, tagBLOCK *a, tagBLOCK *b)
{
    tagBV *tmp = BvAllocPbv(tagMEMPOOL_9);
    ((unsigned char *)tmp)[4] = 9;
    DoExtendLivenessAux(bv, a, b, tmp);
    SbvFree(tmp);
}

// @ 0x1016ba50 exact
int CanExtendLiveness(unsigned long bit, tagBLOCK *a, tagBLOCK *b)
{
    tagBV *tmp = BvAllocPbv(tagMEMPOOL_9);
    ((unsigned char *)tmp)[4] = 9;
    unsigned long result = CanExtendLivenessAux(bit, a, b, tmp);
    SbvFree(tmp);
    return result;
}

// @ 0x100d1930 forced 0,1,2,6,7,8,9,10,11,13,14,12,3,4,5; frame align on
int __fastcall CanExtendLivenessAux(unsigned long bit, tagBLOCK *a, tagBLOCK *b, tagBV *tmp)
{
    ExtBlock *p = ((ExtBlock *)a)->field_8;
    while (p) {
        ExtBlock *q = p->field_8;
        if (q == (ExtBlock *)b) {
            tagBV *own = ((ExtBlock *)b)->field_58;
            if (own && SbvTestBit(own, bit))
                return 0;
        } else {
            unsigned long number = q->field_b8;
            if (!SbvTestBit(tmp, number)) {
                if (SbvTestBit(q->field_34, bit))
                    return 0;
                tagSBV *node = SbvGetOrAddNode(tmp, number);
                unsigned int index = number & 0x3f;
                node->field_4 |= (unsigned int)BIT_masks[index];
                node->field_8 |= g_100013b4[index * 2];
                if (!CanExtendLivenessAux(bit, (tagBLOCK *)q, b, tmp))
                    return 0;
            }
        }
        p = p->field_4;
    }
    return 1;
}

// @ 0x1016bf20 forced 0,5,1,2,3,4,6; frame align on
void DoExtendLivenessAux(tagBV *bv, tagBLOCK *a, tagBLOCK *b, tagBV *tmp)
{
    ExtBlock *p = ((ExtBlock *)a)->field_8;
    while (p) {
        ExtBlock *q = p->field_8;
        if (q != (ExtBlock *)b) {
            if (!SbvTestBit(tmp, q->field_b8)) {
                SbvOr(q->field_48, bv);
                SbvOr(q->field_4c, bv);
                unsigned long number = q->field_b8;
                tagSBV *node = SbvGetOrAddNode(tmp, number);
                unsigned int index = number & 0x3f;
                node->field_4 |= (unsigned int)BIT_masks[index];
                node->field_8 |= g_100013b4[index * 2];
                DoExtendLivenessAux(bv, (tagBLOCK *)q, b, tmp);
            }
        }
        p = p->field_4;
    }
}
