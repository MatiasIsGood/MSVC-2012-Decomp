struct Import {
    struct Methods {
        void *field_0[9];
        long (__stdcall *FindTypeDefByName)(Import *, const unsigned short *, unsigned, unsigned *);
    } *methods;
};
struct ImportNode {
    Import *reader;
    unsigned field_4, field_8;
    ImportNode *next;
};
struct tagCILMETASCOPE {
    char field_0[0x14];
    ImportNode *readers;
    Import *metadata;
};

// @ 0x1013d2e0 forced 0,1,2,3,9,4,7,8/5,6; speed off
unsigned IMetaFindTypeDefByName(tagCILMETASCOPE *scope, const unsigned short *name,
                               unsigned parent, int *module)
{
    unsigned type = 0;
    unsigned kind = parent & 0xff000000;
    unsigned result = 0x02000000;
    int index = -1;
    if (kind != 0x02000000 && kind != 0x01000000)
        parent = 0;
    Import *reader = scope->metadata;
    if (reader->methods->FindTypeDefByName(reader, name, parent, &type) >= 0)
        result = type;
    else {
        index = 0;
        ImportNode *node = scope->readers;
        for (;;) {
            if (!node) {
                index = -1;
                break;
            }
            reader = node->reader;
            if (reader->methods->FindTypeDefByName(reader, name, parent, &type) >= 0) {
                result = type;
                break;
            }
            node = node->next;
            ++index;
        }
    }
    *module = index;
    return result;
}
