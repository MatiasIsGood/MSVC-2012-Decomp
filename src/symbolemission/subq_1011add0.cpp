// @ 0x1011add0 open 76%
// SymbolEmission::SaveEmittedSymbols from symbolemission.obj: walk the emitted
// symbols of a function, group them by data-buffer index and append the ones
// that carry a COFF data buffer.

struct tagSYM;

struct EmitNode {
    EmitNode *next;         // 0x00
    int field_4;            // 0x04
    char pad_8[4];
    unsigned char kind;     // 0x0c
    char pad_d[0x1f];
    void *field_2c;         // 0x2c
    void *field_30;
    int field_34;           // 0x34
    unsigned char field_36; // 0x36
    char pad_37[0x13];
    void *field_4a;         // 0x4a
};

struct DataBuf {
    char pad_0[0x20];
    void *field_20;         // 0x20
};

struct tagFUNC {
    char pad_0[8];
    void *field_8;          // 0x08
};

char *__fastcall getmem(int pool, int size);
void *__fastcall CoffGetDataBuffer(unsigned index);
void __fastcall CoffAppendSymbolToDataBuf(DataBuf *buf, void *sym);

class SymbolEmission {
public:
    static void __fastcall SaveEmittedSymbols(tagFUNC *f);
};

void __fastcall SymbolEmission::SaveEmittedSymbols(tagFUNC *f)
{
    EmitNode *saved = *(EmitNode **)(*(char **)f->field_8 + 0x1c);
    EmitNode *p = saved;
    DataBuf *buf = 0;
    int index = 0;

    if (p == 0)
        return;
    for (;;) {
        EmitNode *item;
        if (p->kind == 0x17)
            item = *(EmitNode **)p->field_30;   // *(p->field_28)
        else if (p->kind == 0x1a)
            item = (EmitNode *)p->field_2c;
        else {
            p = p->next;
            continue;
        }
        if (index != item->field_4) {
            index = item->field_4;
            buf = (DataBuf *)CoffGetDataBuffer(index);
        }
        if (item->field_34 == 3) {
            void *sym = item->field_4a;
            if (sym != 0) {
                p->field_2c = sym;
            } else if (item->field_36 & 1) {
                EmitNode *node = (EmitNode *)getmem(4, 8);
                node->field_4 = (int)item;
                if (buf->field_20 != 0) {
                    node->next = (EmitNode *)buf->field_20;
                }
                buf->field_20 = node;
            }
        }
        if (p->kind == 0x1a && p->field_34 != 0) {
            for (EmitNode *c = (EmitNode *)p->field_34; c != 0; c = c->next) {
                EmitNode *d = (EmitNode *)c->field_2c;
                if (d->field_4a != 0 && (d->field_36 & 1))
                    CoffAppendSymbolToDataBuf(buf, d);
            }
            p = saved;
        }
        p = p->next;
    }
}
