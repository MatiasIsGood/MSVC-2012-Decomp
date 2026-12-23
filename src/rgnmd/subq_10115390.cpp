// Builds the C++ function-info record (state/unwind map, try-block map, IP-to-state map)
// for one function and emits its init symbols.

struct tagREGION;
struct tagSYMBOL;

struct tagREGION {
    void *field_0;            // 0x00
    char field_4[0x28];
    void *field_2c;           // 0x2c
    char field_30[0x4c];
    void *field_7c;           // 0x7c
    char field_80[0x68];
    unsigned field_e8;        // 0xe8
};

struct tagSYMBOL {
    char field_0[0x20];
    tagREGION *region;        // 0x20
};

// The init-node chain the record is built from.
struct initil {
    void *field_0;            // 0x00
    initil *next;             // 0x04
    int field_08;             // 0x08
    unsigned short field_0c;  // 0x0c
    int field_0e;             // 0x0e
    int field_10;             // 0x10
    int field_12;             // 0x12
    char field_16[4];
    int field_1a;             // 0x1a
};

extern unsigned char DeferSymbolEmission;
extern void *Symtab0;
extern char g_1001b41c[];
extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_0[];

void *__fastcall newnametabwithname(int, void *, int, int, int, int, int, int, int, int, int);
void __fastcall AssociateInitSymbol(void *);
void __fastcall RgnMdMakeSymName(void *, const char *, int, int);
initil *__fastcall new_init(int);
initil *__fastcall RgnMdMakeStateUnwindMap(void *, tagREGION *, int, int, int, int);
initil *__fastcall InitCreateSymbolicSubrec(initil *, initil *);
int __fastcall RgnMdCountTries(tagREGION *);
void __fastcall RgnMdEmitIpToStateMap(initil **, tagREGION *);
initil *__fastcall RgnMdMakeTryBlockMap(void *, tagREGION *, int, int, int, int);
void __fastcall put_init(initil *, tagREGION *);
void __fastcall to_be_emitted(tagREGION *, int);
void __fastcall putsym(void *, int, tagREGION *);

// @ 0x10115390 open 43% other: the init-node chain builder is only structurally reconstructed; the exact branch order, node field offsets and the deferred-symbol paths were not recovered from the listing 43%
tagSYMBOL *__fastcall RgnMdEmitCppFuncInfoStruct(tagREGION *region)
{
    tagREGION *rgn = *(tagREGION **)((char *)region + 0x20);
    unsigned char defer = DeferSymbolEmission;
    int flags = defer ? 4 : 0;
    void *nameTab;
    initil *first, *node, *sub, *map, *state;
    initil *ipMap = 0;
    int tries;

    if (!defer)
        (void)*(void **)(tls_0 + 0xf704);

    nameTab = newnametabwithname(0, Symtab0, 6, 0x28, 4, flags, 4, 0x80, 0, 0, 0);
    AssociateInitSymbol(nameTab);
    RgnMdMakeSymName(nameTab, g_1001b41c, *(int *)((char *)*(void **)rgn + 4), 0);
    first = new_init(0);
    first->field_10 = *(int *)((char *)nameTab + 0x28);
    node = new_init(1);
    first->next = node;
    node->field_1a = 1;
    node->field_0c = 4;
    node->field_08 = 2;
    node->field_0e = 0x19930522;
    node->field_12 = 0;
    sub = (initil *)((char *)node + 4);
    map = new_init(1);
    sub->field_0 = map;
    map->field_1a = 1;
    map->field_0c = 4;
    map->field_08 = 2;
    {
        initil **pp = (initil **)((char *)region + 0x28);
        int value = (int)*pp;
        map->field_0e = value;
        map->field_12 = value < 0 ? -1 : 0;
        sub = (initil *)((char *)map + 4);
        if (*pp == 0) {
            state = new_init(1);
            map->next = state;
            state->field_1a = 1;
            state->field_0c = 4;
            state->field_08 = 2;
            state->field_0e = 0;
            state->field_12 = 0;
            sub = (initil *)((char *)state + 4);
        }
        map = RgnMdMakeStateUnwindMap(pp, rgn, 4, 0, 4, 0x12);
    }
    sub = InitCreateSymbolicSubrec(sub, map);
    tries = RgnMdCountTries(region);
    state = new_init(1);
    sub->field_0 = state;
    state->field_1a = 1;
    state->field_0c = 4;
    state->field_08 = 2;
    state->field_0e = tries;
    state->field_12 = tries < 0 ? -1 : 0;
    sub = (initil *)((char *)state + 4);
    if (first != 0) {
        map = RgnMdMakeTryBlockMap(nameTab, rgn, 4, 0, 4, 0x12);
        InitCreateSymbolicSubrec(sub, map);
    } else {
        state = new_init(1);
        sub->field_0 = state;
        state->field_1a = 1;
        state->field_0c = 4;
        state->field_08 = 2;
        state->field_0e = 0;
        state->field_12 = 0;
        sub = (initil *)((char *)state + 4);
        ipMap = sub;
        RgnMdEmitIpToStateMap(&ipMap, rgn);
        if (*(int *)((char *)*(void **)((char *)rgn + 0x7c) + 0x20) != 5) {
            if (rgn->field_e8 & 0x4000000) {
                int extra = *(int *)((char *)rgn + 0x2c);
                extra = *(int *)((char *)extra + 0x38);
                state = new_init(1);
                sub->field_0 = state;
                state->field_1a = 1;
                state->field_0c = 4;
                state->field_08 = 2;
                state->field_0e = *(int *)((char *)region + 0x34) + extra;
                state->field_12 = 0;
            }
        } else {
            state = new_init(1);
            sub->field_0 = state;
            state->field_1a = 1;
            state->field_0c = 4;
            state->field_08 = 2;
            state->field_0e = *(int *)((char *)region + 0x34);
            state->field_0e = *(int *)((char *)*(void **)((char *)rgn + 0x18) + 0x18);
            state->field_12 = 0;
            sub = (initil *)((char *)state + 4);
        }
    }
    {
        void *callState = *(void **)(tls_0 + 0xdccc);
        if ((*(unsigned char *)((char *)callState + 0xe4) & 0x20) != 0)
            put_init(first, rgn);
        else
            (void)*(void **)(tls_0 + 0x113f4);
    }
    to_be_emitted(rgn, (*(unsigned char *)((char *)rgn + 0x36) >> 5) & 1);
    if (DeferSymbolEmission == 0)
        (void)*(void **)((char *)rgn + 0xf704);
    putsym(Symtab0, 2, rgn);
    return (tagSYMBOL *)nameTab;
}
