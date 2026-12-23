// Expanding an operator thunk in the reader. The 2005 reference (reader.c:3873)
// is itself approximate (kinds 4/6 and 3/5 condensed) and this 2012 body is
// 945 hot + 1589 cold bytes; only the entry is left as an honest placeholder.

struct tagILMAP;
struct tagTUPSTACK;
struct tagFUNC;

// @ 0x1008bee0 open
void __fastcall RdrOpThunkX(tagILMAP *, tagTUPSTACK **, int, tagFUNC *)
{
}
