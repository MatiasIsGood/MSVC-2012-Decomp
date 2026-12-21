class Tuple {
public:
    char pad[0xc];
    unsigned char kind;
};
extern char g_1002bb2c[];
extern char g_1002853c[];

struct DPCCodeEmitter {
    struct TextBuffer {
        template <class T> void __thiscall Append(T v);
    };
    char pad[0x18];
    TextBuffer buf;
protected:
    void __thiscall GenVar(Tuple *, int, int, int, int);
    int __thiscall GenSrcOprReinterpreter(Tuple *);
    void __thiscall GenVarUse(Tuple *, int, int, int);
};

// @ 0x102337f0 forced frame align pad; conv ?GenVar@DPCCodeEmitter@@IAEXPAVTuple@@HHHH@Z dead=3
void __thiscall DPCCodeEmitter::GenVarUse(Tuple *t, int a, int b, int c)
{
    int flag;
    if (b == 0 && a != 0 && t->kind != 3 && GenSrcOprReinterpreter(t)) {
        flag = 1;
        buf.Append<char *>(g_1002bb2c);
    } else
        flag = 0;
    GenVar(t, 0, a, b, c);
    if (flag)
        buf.Append<char *>(g_1002853c);
}
