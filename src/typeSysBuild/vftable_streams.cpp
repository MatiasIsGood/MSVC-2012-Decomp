struct tagILMAP { unsigned char *cursor; };
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagMOD {
    char field_0[0x254];
    tagFILEMAPLIST *files;
    tagOBJMAPLIST *objects;
    char field_25c[0x30];
    tagILMAP map;
};
extern __declspec(thread) tagMOD *tls_850;
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
tagILMAP *ModGetPchData(tagMOD *);

namespace TypeSystem {
class ILTRP {
    char field_4[0x18];
    tagMOD *module;
    int hasRecords, hasPchRecords;
    tagILMAP *streamA, *streamB;
    unsigned char *startA, *startB;
public:
    virtual void StartReadingVftableRecords();
};

// @ 0x10135d30 forced 0,1,2,4/3; frame align pad
void ILTRP::StartReadingVftableRecords()
{
    tls_850 = module;
    streamA = 0;
    streamB = 0;
    if (hasRecords) {
        streamA = ModGetILMap(&module->map, module->files, module->objects, 4);
        startA = streamA->cursor;
    }
    if (hasPchRecords) {
        streamB = ModGetPchData(module);
        startB = streamB->cursor;
    }
}
}
