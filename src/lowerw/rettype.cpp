// Finding the nontrivial return type in a method signature.
struct tagCORSIG;
#pragma pack(1)
struct tagSYMBOL {
    char pad_0[0x3b];
    unsigned int flags;
};
#pragma pack()

extern "C" tagCORSIG * __fastcall ModGetCorSig(tagSYMBOL *, int);
extern "C" unsigned char * __fastcall WvmCorsigSkipCMod(tagCORSIG *);

// @ 0x101b0e90 open 90% regalloc: the original homes ECX (push ecx/pop ecx) and uses a branch chain for the type byte; ours has no home and a branchless mask
tagCORSIG * __fastcall WvmGetNontrivialRetTypeFromSig(tagSYMBOL *sym)
{
    tagCORSIG *sig = ModGetCorSig(sym, 0);
    if ((sym->flags & 0x1f) == 6)
        return sig;
    if (!sig)
        return 0;
    unsigned char c = *WvmCorsigSkipCMod(sig);
    if (!c || c <= 0xd)
        return 0;
    switch (c) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 0xa: case 0xb: case 0xc: case 0xd:
        return 0;
    case 0x0e: case 0x0f: case 0x10: case 0x11: case 0x12:
    case 0x13: case 0x14: case 0x15: case 0x16: case 0x17:
        return sig;
    case 0x18: case 0x19:
        return 0;
    default:
        return sig;
    }
}
