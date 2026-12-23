// build: /EHs-c-
// @ 0x100ffe40 open 51%
// Installing the object-file writer: the COFF entry points, or the no-op stubs when no object is written (emit.obj).
#include "pool.h"
#include <map>

struct _GUID { unsigned long Data1; unsigned short Data2; unsigned short Data3; unsigned char Data4[8]; };
struct tagMOD;
class IdScopeManager {
public:
    struct LessGuid { bool operator()(const _GUID &, const _GUID &) const; };
    void PopulateIdScope(std::map<_GUID, tagMOD *, LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > > *);
};
typedef std::map<_GUID, tagMOD *, IdScopeManager::LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > > IdScopeMap;

typedef void (__fastcall *EmitCallback)();
typedef void (__fastcall *EmitSymCallback)(void *);
typedef void (__fastcall *EmitFixupCallback)(unsigned, void *, int);

struct tagMOD {
    tagMOD *next;                   // 0x00
    void *context;                  // 0x04
    unsigned char field_8[0x2c8 - 0x8];
    IdScopeManager *scope;          // 0x2c8
    unsigned char field_2cc[0x388 - 0x2cc];
    unsigned char flags_388;        // 0x388
    unsigned char field_389[0x394 - 0x389];
    unsigned flags_394;             // 0x394
    unsigned flags_398;             // 0x398
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass;
extern AccessControlled<EmitCallback, ValidateNoWorkerWrite> pdb_end, pob_end;

extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) void *tls_854;

extern char *DGroupName;
extern int Msdos;
extern char *Obj_name;
extern int P2IsCOM;
extern int Ltcg;

extern EmitSymCallback obj_entry, obj_entryend, dbg_entry;
extern EmitCallback obj_initfunc, obj_mbyte, obj_setcurrent, obj_startcode, obj_stopcode;
extern EmitFixupCallback obj_fixup, obj_fixfaroffset48, obj_fix2faroffsets48, obj_fixTokenOffset;
extern EmitCallback pob_initrec, pob_comment, pob_outputsymbol, pob_funcptrreloc, pob_tokenfuncptrreloc;
extern EmitSymCallback obj_fixoffset32nb;

extern void enop_v();
extern void enop_ul_psym_us();
extern void enop_psym_psym_i_u();
extern void enop_pinitil_psym_psym_i();
extern void enop_pcomment();
extern void ob_nopsymbol();
extern void Commit();

extern void coff_initfunc();
extern void CoffWriteMbyte();
extern void coff_setsection();
extern void CoffStartChecksum();
extern void CoffStopChecksum();
extern void coff_fixup();
extern void coff_fixfaroffset48();
extern void coff_fix2faroffsets48();
extern void coff_fixTokenOffset();
extern void coff_end();
extern void coff_initrec();
extern void coff_comment();
extern void coff_symbol();
extern void coff_funcptrreloc();
extern void coff_tokenfuncptrreloc();
extern void coff_start();
extern void obj_add_comments();
extern void DbgInitModuleDebugInfo();
extern void DbgInitIdScopeManager(tagMOD *);
extern void *ModGetILMap(void *, void *, void *, int);
extern void process_initil(void *);
extern void IlOpen(void *, void *);
extern void IlClose(void *);
extern void sub_1011d7e0();
extern void sub_100fdf80();

void __fastcall obj_start(void)
{
    DGroupName = "FLAT";
    if (Msdos == 0)
        DGroupName = "DGROUP";
    if (Obj_name == 0) {
        obj_entryend = (EmitSymCallback)enop_v;
        obj_setcurrent = enop_v;
        obj_fixoffset32nb = (EmitSymCallback)enop_v;
        obj_fixfaroffset48 = (EmitFixupCallback)enop_v;
        dbg_entry = (EmitSymCallback)enop_v;
        pdb_end.value = enop_v;
        obj_entry = (EmitSymCallback)enop_v;
        obj_initfunc = enop_v;
        obj_mbyte = enop_v;
        obj_fixup = (EmitFixupCallback)enop_ul_psym_us;
        obj_fix2faroffsets48 = (EmitFixupCallback)enop_psym_psym_i_u;
        obj_fixTokenOffset = (EmitFixupCallback)enop_ul_psym_us;
        obj_startcode = enop_v;
        obj_stopcode = enop_v;
        pob_end.value = enop_v;
        pob_initrec = (EmitCallback)Commit;
        pob_funcptrreloc = (EmitCallback)enop_psym_psym_i_u;
        pob_tokenfuncptrreloc = (EmitCallback)enop_psym_psym_i_u;
        pob_comment = (EmitCallback)enop_v;
        pob_outputsymbol = (EmitCallback)ob_nopsymbol;
        return;
    }
    dbg_entry = (EmitSymCallback)sub_1011d7e0;
    pdb_end.value = (EmitCallback)sub_100fdf80;
    obj_entry = (EmitSymCallback)enop_v;
    obj_entryend = (EmitSymCallback)enop_v;
    obj_initfunc = coff_initfunc;
    obj_mbyte = CoffWriteMbyte;
    obj_setcurrent = coff_setsection;
    obj_startcode = CoffStartChecksum;
    obj_stopcode = CoffStopChecksum;
    obj_fixup = (EmitFixupCallback)coff_fixup;
    obj_fixfaroffset48 = (EmitFixupCallback)coff_fixfaroffset48;
    obj_fix2faroffsets48 = (EmitFixupCallback)coff_fix2faroffsets48;
    obj_fixTokenOffset = (EmitFixupCallback)coff_fixTokenOffset;
    pob_end.value = coff_end;
    pob_initrec = coff_initrec;
    pob_comment = coff_comment;
    pob_outputsymbol = coff_symbol;
    pob_funcptrreloc = coff_funcptrreloc;
    pob_tokenfuncptrreloc = coff_tokenfuncptrreloc;
    if (P2IsCOM == 0) {
        for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
            tls_854 = tls_850->context;
            if (tls_850->flags_388 & 2)
                obj_add_comments();
        }
    }
    coff_start();
    for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
        tls_854 = tls_850->context;
        if ((tls_850->flags_388 & 2) && !CilToObjPass.value) {
            DbgInitModuleDebugInfo();
            if (tls_850->flags_394 & 0x1000) {
                if (Ltcg) {
                    if (!(tls_850->flags_388 & 4))
                        process_initil(ModGetILMap(&tls_850->field_2cc[4], *(void **)&tls_850->field_2cc[0], tls_850->context, 4));
                } else {
                    IlOpen(ModGetILMap(&tls_850->field_2cc[4], *(void **)&tls_850->field_2cc[0], tls_850->context, 4), (void *)0x10016770);
                    if (*(int *)ModGetILMap(&tls_850->field_2cc[4], *(void **)&tls_850->field_2cc[0], tls_850->context, 4) != 0)
                        process_initil(ModGetILMap(&tls_850->field_2cc[4], *(void **)&tls_850->field_2cc[0], tls_850->context, 4));
                    IlClose(ModGetILMap(&tls_850->field_2cc[4], *(void **)&tls_850->field_2cc[0], tls_850->context, 4));
                }
            } else {
                DbgInitIdScopeManager(tls_850);
            }
        }
    }
    {
        IdScopeMap tree;
        for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
            tls_854 = tls_850->context;
            if ((tls_850->flags_388 & 2) && !CilToObjPass.value)
                tls_850->scope->PopulateIdScope(&tree);
        }
    }
}


