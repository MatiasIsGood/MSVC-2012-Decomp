// Emits the initialiser records of a region's GS handler checks: the handler
// symbol, the handler-specific data and the saved frame/cookie values.

struct tagSYMBOL;
struct tagFUNCLOC;
struct tagUWLIST;
struct tagWRAPLST;
struct tagWRAPRGN;
struct tagFUNC;
struct initil;

struct tagSEGDSCR {
    tagSYMBOL **primary;
    tagSYMBOL *symbol;
    tagFUNCLOC *base;
};

struct tagWRAPRGN {
    tagSYMBOL *sym;                 // 0x00
    tagSYMBOL *unwindSym;           // 0x04
    tagSEGDSCR *segment;            // 0x08
    int id;                         // 0x0c
    tagWRAPRGN *parent;             // 0x10
    tagWRAPLST *children;           // 0x14
    tagSYMBOL *field_18;            // 0x18
    tagFUNCLOC *start;              // 0x1c
    tagFUNCLOC *end;                // 0x20
    long saved;                     // 0x24
    long mask;                      // 0x28
    unsigned char version : 3;      // 0x2c
    unsigned char handlerFlags : 5;
    unsigned char prologSize;       // 0x2d
    unsigned char slots;            // 0x2e
    unsigned char frameRegister : 4;
    unsigned char frameOffset : 4;
    int field_30;                   // 0x30
    tagUWLIST *codes;               // 0x34
    unsigned short *flatCodes;      // 0x38
    char field_3c[0x18];            // 0x3c
    int field_54;                   // 0x54
    unsigned char flags;            // 0x58
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[0x17];
    unsigned number;                // 0x20
};

struct tagCOOKIE {
    char field_0[0x18];
    int field_18;                   // 0x18
};

struct tagFRAME {
    char field_0[0x38];
    int field_38;                   // 0x38
};

struct tagFUNC {
    tagSYMBOL *sym;                 // 0x00
    char field_4[0x28];
    tagFRAME *frame;                // 0x2c
    char field_30[0x1c];
    int field_4c;                   // 0x4c
    char field_50[0xc];
    unsigned char flags;            // 0x5c
    char field_5d[0xb];
    tagCOOKIE *cookie;              // 0x68
    char field_6c[8];
    tagSYM *frameRegister;          // 0x74
    int field_78;
    tagSYM *baseRegister;           // 0x7c
    char field_80[0x2c];
    long savedRegs;                 // 0xac
    char field_b0[0xc];
    tagWRAPLST *regions;            // 0xbc
    char field_c0[0x28];
    unsigned field_e8;              // 0xe8
};

extern char *g_1001b468;
extern char *g_1001b480;
extern char *g_1001b494;
// The thread's state pointer lives 8 bytes into the TLS block.
extern __declspec(thread) char tls_8[];

tagSYMBOL *__fastcall libentry(const char *, int);
initil *__fastcall new_init(int);
initil **__fastcall InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, int);
void __fastcall RgnMdEmitCppXdata(tagFUNC *, initil ***);
void __fastcall RgnMdEmitSehXdata(tagFUNC *, int, initil ***, int);

#pragma pack(push, 1)
struct initil {
    int field_0;                    // 0x00
    initil *next;                   // 0x04
    int kind;                       // 0x08
    unsigned short size;            // 0x0c
    __int64 value;                  // 0x0e
    char field_16[4];               // 0x16
    int count;                      // 0x1a
};
#pragma pack(pop)

#define APPEND_INT(where, number) \
    { \
        *where = new_init(1); \
        (*where)->count = 1; \
        (*where)->size = 4; \
        (*where)->kind = 2; \
        (*where)->value = number; \
        where = &(*where)->next; \
    }

// @ 0x1019a440 open 92% regalloc: where (the initil** cursor) stays in its stack slot here while the original keeps it in esi; value gets edi here where the original keeps it in [ebp-4]; the original's push ecx (old tail as the 4th RgnMdEmitSehXdata argument) and add eax,8 TLS offset are not reproduced
void __fastcall UWEmitGSHandlerChecks(tagWRAPRGN *region, initil ***out)
{
    initil **where = *out;
    tagFUNC *func = (tagFUNC *)region->segment->primary;
    unsigned char flags = region->flags;
    int value;

    if (flags & 2) {
        tagSYMBOL *handler = libentry(g_1001b468, 0);
        unsigned old = (unsigned)where;
        where = InitCreateSymbolicSubrec(where, handler, 0, 4, 0x12);
        RgnMdEmitSehXdata(func, region->field_54, &where, old);
    } else if (flags & 4) {
        tagSYMBOL *handler = libentry(g_1001b480, 0);
        where = InitCreateSymbolicSubrec(where, handler, 0, 4, 0x12);
        RgnMdEmitCppXdata(func, &where);
    } else {
        tagSYMBOL *handler = libentry(g_1001b494, 0);
        where = InitCreateSymbolicSubrec(where, handler, 0, 4, 0x12);
    }

    value = func->cookie->field_18;
    if (func->baseRegister->number == 5) {
        value |= region->handlerFlags & 3;
    } else if (func->baseRegister == func->frameRegister) {
        if (func->field_e8 & 0x4000000) {
            char *state = tls_8;
            __assume(state != 0);
            tagSYM *table = *(tagSYM **)(state + 0x113ec);
            if (func->baseRegister != (tagSYM *)((char *)table + 0x258))
                value += func->frame->field_38;
        } else {
            value += func->frame->field_38;
        }
    }

    if (func->flags & 1) {
        APPEND_INT(where, value | 4);
        APPEND_INT(where, func->frame->field_38 + func->field_4c);
        APPEND_INT(where, func->field_4c);
    } else {
        APPEND_INT(where, value);
    }
    *out = where;
}
