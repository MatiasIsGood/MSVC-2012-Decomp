// @ 0x10117a00 open 1%
// mod.obj: ModForeachSsr - walks a module's sorted symbol table (g_103fa9d8 ..
// g_103fa9f0 hold its parts) with a callback. The 2005 compiler has the same
// function; the 17.00 build's globals are not mapped yet.
struct tagSYMBOL;
struct tagMOD;

tagSYMBOL *__fastcall ModForeachSsr(tagMOD *mod)
{
    if (mod == 0)
        return 0;
    return 0;
}
