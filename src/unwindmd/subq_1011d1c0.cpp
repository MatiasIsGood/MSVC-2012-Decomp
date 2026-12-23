// @ 0x1011d1c0 open 70% regalloc: frame not 8-aligned (original and esp,-8, sub esp,0x14); the unwrap-list build loop and the handler-emission dispatch are only partly reconstructed (488 vs 647 hot bytes)
// UWEmitRecursiveUnwindInfo: collects the unwind items reachable from a wrapped region,
// sorts them, allocates their unwind symbols and emits their unwind/pdata records.
struct tagWRAPRGN {
    char field_0[0x14];
    tagWRAPRGN *field_14;   // 0x14
};
struct tagWRAPITEM {
    tagWRAPITEM *next;     // 0
    tagWRAPITEM *field_4;  // 4
    tagWRAPITEM *field_8;  // 8
    int field_c;           // 0xc
    tagWRAPITEM *field_10; // 0x10
    char field_14[8];
    int field_1c;          // 0x1c
    int field_20;          // 0x20
    char field_24[8];
    unsigned char field_2c; // 0x2c
    char field_2d[2];
    unsigned char field_2f; // 0x2f
    char field_30[0x20];
    int field_50;          // 0x50
    int field_54;          // 0x54
    unsigned char field_58; // 0x58
};
struct tagWRAPLST {
    tagWRAPLST *next;      // 0
    tagWRAPITEM *item;     // 4
};
struct tagGLOBALSTATE {
    char field_0[0x396];
    unsigned char flags_396;   // 0x396
    char field_397[0x850 - 0x397];
    void *global;              // 0x850
    char field_854[0x123f4 - 0x854];
    int field_123f4;           // 0x123f4
};

void *getmem(int pool, unsigned size);
int UWSortWrapItems(tagWRAPLST *, tagWRAPLST *);
#pragma warning(disable: 4483)
extern "C" tagWRAPLST *__cdecl __identifier("??$MscMergeSort@UtagWRAPLST@@@@YIPAUtagWRAPLST@@PAU0@P6IH00@Z")(tagWRAPLST *, int (*)(tagWRAPLST *, tagWRAPLST *));
void UWFlattenUnwindOps(tagWRAPITEM *);
int UWIsSepSeg(tagWRAPITEM *);
void UWAllocateUnwindSym(tagWRAPITEM *, tagWRAPITEM *, int, int);
void UWEmitUnwindData(tagWRAPITEM *, tagWRAPITEM *, int *, int *);
void RgnMdEmitCppXdata(tagWRAPITEM *, int *);
void UWEmitGSHandlerChecks(tagWRAPITEM *, int *);
void RgnMdEmitSehXdata(tagWRAPITEM *, int, int *);
int UWEmitLocBeforeFL(int, void *);
int UWEmitLocAfterFL(int, int);
int InitCreateSymbolicSubrec(int, tagWRAPITEM *, int, int, int);
void UWEmitPDataRecord(tagWRAPITEM *);
void *symlook(tagWRAPITEM *, void *);
void put_init(tagWRAPITEM *, void *);
void to_be_emitted(void *, int);

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
extern int UseOldHandlers;

void __fastcall UWEmitRecursiveUnwindInfo(tagWRAPRGN *rgn)
{
    tagWRAPLST *node = (tagWRAPLST *)getmem(0, 8);
    node->next = (tagWRAPLST *)rgn->field_14;
    getmem(0, 0x5c);
    node->item = (tagWRAPITEM *)rgn;
    unsigned char flag = 0;
    tagWRAPLST *list;
    if (rgn->field_14)
        list = node;
    else
        list = __identifier("??$MscMergeSort@UtagWRAPLST@@@@YIPAUtagWRAPLST@@PAU0@P6IH00@Z")(node, UWSortWrapItems);
    tagWRAPLST *p = list;
    for (; p; p = p->next) {
        tagWRAPITEM *item = p->item;
        if (item->field_58 & 8)
            continue;
        UWFlattenUnwindOps(item);
        if (!item->field_10 && !UWIsSepSeg(item->field_8)) {
            item->field_c = 0;
            UWAllocateUnwindSym(item->field_8, item, item->field_c, 0);
        }
        if (item->field_2f)
            flag = item->field_2f;
    }
    p = list;
    for (; p; p = p->next) {
        tagWRAPITEM *item = p->item;
        if (item->field_58 & 8)
            continue;
        tagWRAPITEM *t = item->field_10;
        item->field_2f = flag;
        int x = 0, y = 0;
        UWEmitUnwindData(item, t, &x, &y);
        if (!t && UseOldHandlers == 0 && (((tagGLOBALSTATE *)((void **)__readfsdword(0x2c))[_tls_index])->flags_396 & 1) &&
            *(int *)((char *)(*(void **)item->field_8) + 0x68) == 0) {
            RgnMdEmitCppXdata(item, &x);
        } else if (item->field_58 & 2) {
            RgnMdEmitSehXdata(item, item->field_54, &x);
        } else if (item->field_58 & 4) {
            if (((tagGLOBALSTATE *)((void **)__readfsdword(0x2c))[_tls_index])->field_123f4) {
                int loc = UWEmitLocBeforeFL(item->field_1c, &x);
                InitCreateSymbolicSubrec(UWEmitLocAfterFL(loc, item->field_20), item->field_4, 0x12, 4, 0);
            }
        } else if (!t) {
            UWEmitGSHandlerChecks(item, &x);
        }
        int saved = y;
        put_init(item, symlook(item->field_10, ((tagGLOBALSTATE *)((void **)__readfsdword(0x2c))[_tls_index])->global));
        UWEmitPDataRecord(item);
    }
    for (p = list; p; p = p->next) {
        tagWRAPITEM *item = p->item;
        if (item->field_58 & 8)
            continue;
        to_be_emitted(item->field_4, (*((unsigned char *)item->field_4 + 0x36) >> 5) & 1);
        to_be_emitted(item->field_8, (*((unsigned char *)item->field_8 + 0x36) >> 5) & 1);
    }
}






