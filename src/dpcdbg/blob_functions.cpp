extern "C" __declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *);
char *getmem(unsigned, unsigned);
__declspec(noreturn) void __cdecl fatal(int, ...);
class rwlock;
extern rwlock *global_symtab_lock;
struct D3DCompilerHandle { void *module; };
struct InitD3DCompilerHandle;
template<class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    operator T();
};
extern SingletonPtr<D3DCompilerHandle *, global_symtab_lock, InitD3DCompilerHandle> d3dCompilerHandle;
struct D3DCompilerBlobFuncsHandle {
    void *getBlobPart, *setBlobPart, *stripShader;
};
struct InitD3DCompilerBlobFuncsHandle {
    static D3DCompilerBlobFuncsHandle *create_new_value();
};

// @ 0x10240a00 forced 0,1,2,3,4,5,6,7; conv ??B?$SingletonPtr@PAUD3DCompilerHandle@@$E?global_symtab_lock@@3PAVrwlock@@AUInitD3DCompilerHandle@@@@QAEPAUD3DCompilerHandle@@XZ dead=0
D3DCompilerBlobFuncsHandle *InitD3DCompilerBlobFuncsHandle::create_new_value()
{
    D3DCompilerHandle *compiler = d3dCompilerHandle;
    D3DCompilerBlobFuncsHandle *functions =
        (D3DCompilerBlobFuncsHandle *)getmem(5, sizeof(D3DCompilerBlobFuncsHandle));
    functions->getBlobPart = GetProcAddress(compiler->module, "D3DGetBlobPart");
    if (!functions->getBlobPart)
        fatal(109, L"D3DGetBlobPart", L"D3DCompiler_46.dll");
    functions->setBlobPart = GetProcAddress(compiler->module, "D3DSetBlobPart");
    if (!functions->setBlobPart)
        fatal(109, L"D3DSetBlobPart", L"D3DCompiler_46.dll");
    functions->stripShader = GetProcAddress(compiler->module, "D3DStripShader");
    if (!functions->stripShader)
        fatal(109, L"D3DStripShader", L"D3DCompiler_46.dll");
    return functions;
}
