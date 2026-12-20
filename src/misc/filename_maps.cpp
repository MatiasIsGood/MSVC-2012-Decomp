struct tagFILENAMEMAP;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled;
typedef AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> FileNameMap;

extern FileNameMap PchMap, PdbMap, WinmdMap;
extern unsigned short *g_103e801c, *g_103e8030, *g_103e8034;

// The parser receives both the option string and the map by address.
extern "C" void __fastcall sub_101d61a0(unsigned short **option, FileNameMap *map, int);

// @ 0x101d62e0 forced frame align pad; conv @sub_101d61a0@12 dead=2
void MscProcessPchMap()
{
    sub_101d61a0(&g_103e801c, &PchMap, 0);
}

// @ 0x101d6300 forced frame align pad; conv @sub_101d61a0@12 dead=2
void MscProcessPdbMap()
{
    sub_101d61a0(&g_103e8030, &PdbMap, 0);
}

// @ 0x101d6320 forced frame align pad; conv @sub_101d61a0@12 dead=2
void MscProcessWinmdMap()
{
    sub_101d61a0(&g_103e8034, &WinmdMap, 0);
}
