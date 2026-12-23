// @ 0x10123a30 open 0%
// Gives data and functions that have no segment yet their default one (_DATA, _CONST, EH data...)
// and, under -Gy, a private COMDAT segment (p2symtab.obj).
struct tagSSR;
struct tagSYMBOL;

void __fastcall SsrBasemap(tagSSR *);
void __fastcall SsrSetAlignment(tagSSR *);

void __fastcall SsrSegmap(tagSYMBOL *s, int flag)
{
    SsrBasemap((tagSSR *)s);
    SsrSetAlignment((tagSSR *)s);
}
