class ValidateNoWorkerWrite {};
template<class T, class Validator> class AccessControlled {
public:
    T value;
};
struct tagPGD {
    char field_0[0x5c];
    int field_5c;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    tagPGD *pgd;
};
#pragma pack(pop)
struct tagPOGODATASET {
    tagPOGODATASET *next_free;
    char field_4[0x1c];
    int field_20;
    char field_24[0x20];
    tagPOGODATASET *child;
};
extern AccessControlled<tagPOGODATASET *, ValidateNoWorkerWrite> PogoDataSetsFreeList;
void PogoPrepAddDataSet(tagCALLGRAPHNODE *, tagPOGODATASET *, tagPOGODATASET *);

// @ 0x10211fd0 forced frame align pad
void PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds)
{
    if (ds->child) {
        PogoPrepAddDataSet(node, ds, ds->child);
        tagPOGODATASET *child = ds->child;
        child->next_free = PogoDataSetsFreeList.value;
        PogoDataSetsFreeList.value = child;
        ds->child = 0;
    }
    ds->field_20 = node->pgd->field_5c;
}
