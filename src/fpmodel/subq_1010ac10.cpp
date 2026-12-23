// @ 0x1010ac10 open 76% regalloc: the original's switch dispatches through one dword jump table and
// shares its case tails (and al,1 / mov al,1 / not al); this build takes the same 37 cases through the
// same single table but merges the tails differently and if-converts the mod-flag tests
// fpmodel.obj: whether a floating-point operation is allowed by the current
// function's floating-point model.

enum FPMOperation {
    FPM_OPERATION_UNKNOWN = 0,
};

struct tagMOD {
    char field_0[0x398];
    unsigned flags;                 // 0x398
};

struct tagSYM {
    char field_0[8];
    tagMOD *mod;                    // +8
};

struct tagFUNC {
    tagSYM *sym;                    // +0
    char field_4[0x1c];
    unsigned bits;                  // +0x20
    char field_24[0xc0];
    unsigned flags;                 // +0xe4
};

extern __declspec(thread) tagFUNC *tls_dcd0;
extern __declspec(thread) int tls_123f4;
extern unsigned short g_10027bb0[];
void __fastcall assert(const unsigned short *msg, int line);

unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation)
{
    tagFUNC *func = tls_dcd0;

    switch (operation) {
    case 0:
        return (func->bits >> 16) & 1;
    case 1:
        if (tls_123f4)
            return !((func->bits >> 12) & 1);
        return 1;
    case 2:
        return !((func->bits >> 7) & 1);
    case 3:
        return !((func->bits >> 12) & 1);
    case 4:
        if (!(func->bits & 0x1000))
            return 1;
        if (func->sym->mod->flags & 0x100)
            return 1;
        return 0;
    case 5:
        return (func->bits >> 12) & 1;
    case 6:
        if (!func)
            return 1;
        return (func->bits >> 12) & 1;
    case 7:
        return tls_123f4 == 0;
    case 8:
        return (func->bits >> 2) & 1;
    case 9:
        return (func->bits >> 7) & 1;
    case 10:
        return !((func->bits >> 16) & 1);
    case 11:
        if (!(func->bits & 0x10000))
            return 0;
        if (func->sym->mod->flags & 0x80)
            return 0;
        return 1;
    case 12:
        if (func->bits & 0x10000)
            return 1;
        if (func->sym->mod->flags & 0x200)
            return 1;
        return 0;
    case 13:
        return (func->bits >> 16) & 1;
    case 14:
        if (tls_123f4)
            return !((func->bits >> 12) & 1);
        return 1;
    case 15:
        return !((func->bits >> 7) & 1);
    case 16:
        return !((func->bits >> 12) & 1);
    case 17:
        if (!(func->bits & 0x1000))
            return 1;
        if (func->sym->mod->flags & 0x100)
            return 1;
        return 0;
    case 18:
        return (func->bits >> 12) & 1;
    case 19:
        if (!func)
            return 1;
        return (func->bits >> 12) & 1;
    case 20:
        return tls_123f4 == 0;
    case 21:
        return (func->bits >> 2) & 1;
    case 22:
        return (func->bits >> 7) & 1;
    case 23:
        return !((func->bits >> 16) & 1);
    case 24:
        if (!(func->bits & 0x10000))
            return 0;
        if (func->sym->mod->flags & 0x80)
            return 0;
        return 1;
    case 25:
        if (func->bits & 0x10000)
            return 1;
        if (func->sym->mod->flags & 0x200)
            return 1;
        return 0;
    case 26:
        return (func->bits >> 16) & 1;
    case 27:
        if (tls_123f4)
            return !((func->bits >> 12) & 1);
        return 1;
    case 28:
        return !((func->bits >> 7) & 1);
    case 29:
        return !((func->bits >> 12) & 1);
    case 30:
        if (!(func->bits & 0x1000))
            return 1;
        if (func->sym->mod->flags & 0x100)
            return 1;
        return 0;
    case 31:
        return (func->bits >> 12) & 1;
    case 32:
        if (!func)
            return 1;
        return (func->bits >> 12) & 1;
    case 33:
        return tls_123f4 == 0;
    case 34:
        return (func->bits >> 2) & 1;
    case 35:
        return (func->bits >> 7) & 1;
    case 36:
        return !((func->bits >> 16) & 1);
    default:
        assert(g_10027bb0, 0x1ed);
        __assume(0);
    }
}
