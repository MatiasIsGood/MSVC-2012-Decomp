// build: /EHs-c-
#include <string.h>

class SimpleString {
public:
    char field_0[0xc];
    char *text;
};
namespace objf {
class Section {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void GetName(SimpleString **);
    virtual void slot4();
    virtual unsigned GetSize();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual unsigned char *GetData();
};
}
template<class T> class RefPtr {
    T *p;
    void Release();
public:
    RefPtr() : p(0) {}
    ~RefPtr() { Release(); }
    T *operator->() const { return p; }
    T **operator&() { return &p; }
};
struct tagOBJMAPLIST {
    char field_0[0x4c];
    unsigned sizes[8], offsets[8];
};
void LtcgProcessSection(char *, unsigned char *, unsigned);

// @ 0x100ff240 forced 0,2,3,6,7,8,10,13,15,12,5,16,9,11,4,1,14
int IltcgGetIndexFromSectionName(char *name)
{
    if (strncmp(".cil$", name, 5))
        return -1;
    int suffix = name[5];
    if (suffix <= 'i') {
        if (suffix == 'i')
            return 3;
        switch (suffix) {
        case 'd': return 4;
        case 'e': return 2;
        case 'f': return 6;
        default: return 0;
        }
    }
    if (suffix == 'm')
        return 5;
    return suffix != 'p' ? 1 : 7;
}

// @ 0x100ff1d0 exact
void IltcgProcessSection(RefPtr<objf::Section> &section, tagOBJMAPLIST *obj, unsigned char *base)
{
    RefPtr<SimpleString> name;
    section->GetName(&name);
    unsigned size = section->GetSize();
    unsigned char *data = section->GetData();
    char *text = name->text;
    int index = IltcgGetIndexFromSectionName(text);
    if (index >= 0) {
        obj->sizes[index] = size;
        obj->offsets[index] = data - base;
    }
    LtcgProcessSection(text, data, size);
}
