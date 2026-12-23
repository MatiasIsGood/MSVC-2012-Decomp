// @ 0x1018dec0 open 2%
// partial: signature and the DeferSymbolEmission guard only; the body is not reconstructed
// RtcEmitSymb from gz.obj. Stub: the signature and the first guard only; the 383-byte
// body (also present in the 2005 compiler) is not reconstructed in this session.
struct tagSYMBOL;
extern char DeferSymbolEmission;

void __fastcall RtcEmitSymb(const char *name, char *buf, tagSYMBOL *sym)
{
    if (DeferSymbolEmission != 0)
        return;
    buf[0] = name[0];
}
