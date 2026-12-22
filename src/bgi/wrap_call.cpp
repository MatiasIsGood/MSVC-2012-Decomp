// Calling a function through its checking wrapper (bgi.obj).
struct tagSYMBOL;

class Tuple {
public:
    char field_0[0x20];
    unsigned short line;                            // 0x20

    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *sym);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *src);
};

struct tagFUNC {
    char field_0[0x48];
    unsigned firstLine;                             // 0x48
};

extern __declspec(thread) unsigned tls_dcb0;        // the line in the source file
extern __declspec(thread) unsigned tls_dcbc;        // the line in the function

const char *_GetWrapperName(char *name, const char *prefix);
tagSYMBOL *GetWrapper(const char *name);

// Replace the callee of `call` by the wrapper of the function `name`, with the call's line current for the messages.
// @ 0x101c9780 exact
void WrapFunctionCall(tagFUNC *func, Tuple *call, Tuple *callee, char *name)
{
    tls_dcbc = call->line;
    if (call->line)
        tls_dcb0 = call->line + func->firstLine;
    Tuple::ReplaceSrc(call, callee, Tuple::MakeCodeAddr(0x505, GetWrapper(_GetWrapperName(name, "_guard_"))));
}
