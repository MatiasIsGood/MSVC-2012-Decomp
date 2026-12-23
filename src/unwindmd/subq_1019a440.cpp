// @ 0x1019a440 open 44% partial: only the region-flag dispatch and the first handler-check record are reconstructed; the C++/SEH xdata branches, the GS cookie/TLS cold path and the profile block order are not read yet
// UWEmitGSHandlerChecks: emits the initializer records for a region's GS handler
// checks and handler data (unwindmd.obj).
struct tagWRAPRGN;
struct tagSYMBOL;
struct tagSEGDSCR;
struct initil;

struct initil {
    int field_0;                    // 0x00
    initil *next;                   // 0x04
    int kind;                       // 0x08
    unsigned short size;            // 0x0c
    __int64 value;                  // 0x0e
    char field_16[4];
    int count;                      // 0x1a
};
enum INIT_TYPE { INIT_0 = 0, INIT_1 = 1 };

struct tagSEGDSCR {
    tagSYMBOL **primary;            // 0x00
    tagSYMBOL *symbol;              // 0x04
    void *base;                     // 0x08
};
struct tagWRAPRGN {
    tagSYMBOL *sym;                 // 0x00
    tagSYMBOL *unwindSym;           // 0x04
    tagSEGDSCR *segment;            // 0x08
    char field_c[0x20 - 0xc];
    long mask;                      // 0x20
    unsigned char version : 3;      // 0x2c
    unsigned char handlerFlags : 5;
    char field_2d[0x2b];
    unsigned char flags;            // 0x58
};
struct tagCOOKIE { char field_0[0x18]; int field_18; };
struct tagFRAMEREG { char field_0[0x20]; int field_20; };
struct tagFUNC {
    char field_0[0x5c];
    unsigned char flags;            // 0x5c
    char field_5d[0xb];
    tagCOOKIE *cookie;             // 0x68
    char field_6c[0x10];
    tagFRAMEREG *frameRegister;    // 0x7c
};

initil *__fastcall new_init(INIT_TYPE);
tagSYMBOL *__fastcall libentry(const char *);
initil *__fastcall InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, int, INIT_TYPE);
void __fastcall RgnMdEmitCppXdata(tagFUNC *, initil ***);
void __fastcall RgnMdEmitSehXdata(tagFUNC *, initil ***, int);

extern const char g_1001b494[], g_1001b480[], g_1001b468[];

void __fastcall UWEmitGSHandlerChecks(tagWRAPRGN *region, initil ***out)
{
    tagFUNC *func = (tagFUNC *)region->segment->primary;
    initil *cursor = **out;
    unsigned char flags = region->flags;

    if (flags & 2) {
        // SEH region: handler data through RgnMdEmitSehXdata.
        InitCreateSymbolicSubrec((initil **)out, libentry(g_1001b468), 0, 4, (INIT_TYPE)0x12);
        RgnMdEmitSehXdata(func, out, (int)region->mask);
        return;
    }
    if (flags & 4) {
        // C++ EH region.
        InitCreateSymbolicSubrec((initil **)out, libentry(g_1001b480), 0, 4, (INIT_TYPE)0x12);
        RgnMdEmitCppXdata(func, out);
        return;
    }
    {
        unsigned value = (unsigned)func->cookie->field_18;
        if (func->frameRegister->field_20 == 5)
            value |= (region->handlerFlags >> 1) & 3;   // (byte at 0x2c >> 3) & 3
        if (func->flags & 1)
            value |= 4;                                 // cold path: tls check adds 0x258
        InitCreateSymbolicSubrec((initil **)out, libentry(g_1001b494), 0, 4, (INIT_TYPE)0x12);
        initil *e = new_init(INIT_1);
        **out = e;
        e->count = 1;
        e->size = 4;
        e->kind = 2;
        e->value = value;
        cursor = e + 1;
        **out = cursor;
    }
}

