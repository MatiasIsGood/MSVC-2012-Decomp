// Testing whether a method's signature says it returns by reference.
struct tagCILMETASCOPE { char pad[1]; };
struct SigInfo {
    char pad_0[8];
    unsigned char *sig;
    unsigned pad_c;
    unsigned token;
};
struct tagSYMBOL {
    char pad_0[0x54];
    SigInfo *info;
};

unsigned long __fastcall IMetaSkipSigModifier(const unsigned char *p, unsigned long len);
int __fastcall IMetaIsConstructor(tagCILMETASCOPE *scope, unsigned token);
extern __declspec(thread) tagCILMETASCOPE *tls_850;

// @ 0x10181a50 open 83% layout: byte-exact with layout 0,1,2,4,3 but for the second xor eax, eax, which c2 drops because the test before it left eax zero
int __fastcall WvmFuncReturnsByRef(tagSYMBOL *sym)
{
    unsigned char *sig = sym->info->sig;
    unsigned skipped = IMetaSkipSigModifier(sig + 4, *(unsigned *)sig);
    unsigned token = sym->info->token;
    if (IMetaIsConstructor((tagCILMETASCOPE *)((char *)tls_850 + 0x2f4), token)
            || sig[4 + skipped] == 0x10)
        return 1;
    return 0;
}
