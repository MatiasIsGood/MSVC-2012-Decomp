// build: /EHs-c- /GS /Zc:wchar_t-
// IMetaHasSecurityCustomAttribute (imeta.obj).
#include <deque>
#include "metadata.h"

unsigned IMetaGetMethodParentToken(tagCILMETASCOPE *, unsigned method);
extern const unsigned short *const g_1001d4fc[3];       // the names of the security attributes

// @ 0x101f1560 open 77% inline: the original inlines the constructor of the deque and calls pop_back and _Free_proxy, here it is the other way round
int IMetaHasSecurityCustomAttribute(tagCILMETASCOPE *scope, unsigned method, int classesToo)
{
    if (scope->flags & 2)
        return 1;
    for (int i = 0; i < 3; i++) {
        if (scope->import->GetCustomAttributeByName(method, g_1001d4fc[i], 0, 0) == 0)
            return 1;
        if (classesToo) {
            // The class, its base classes, and the classes around them.
            unsigned type = IMetaGetMethodParentToken(scope, method);
            if (TokenIsNil(type))
                return 0;
            std::deque<unsigned> types;
            types.push_back(type);
            while (!types.empty()) {
                type = types.back();
                types.pop_back();
                if (scope->import->GetCustomAttributeByName(type, g_1001d4fc[i], 0, 0) == 0)
                    return 1;
                unsigned long flags = 0;
                unsigned next;
                if (scope->import->GetTypeDefProps(type, 0, 0, 0, &flags, &next) == 0)
                    types.push_back(next);
                if ((flags & 7) >= 2) {
                    scope->import->GetNestedClassProps(type, &next);
                    types.push_back(next);
                }
            }
        }
    }
    return 0;
}
