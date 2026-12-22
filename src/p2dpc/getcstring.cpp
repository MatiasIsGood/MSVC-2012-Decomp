// build: /GS /EHs-c-
#include "pool.h"
#include <sstream>

typedef std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<8, char> > PoolStringStream8;

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        PoolStringStream8 streamObj;
        const char *__thiscall GetCString();
    };
};

// @ 0x10233c70 forced inline ??1?$basic_string@DU?$char_traits@D@std@@V?$UTCPoolAllocator@$07D@@@std@@QAE@XZ#1/?_Tidy@?$basic_string@DU?$char_traits@D@std@@V?$UTCPoolAllocator@$07D@@@std@@QAEX_NI@Z#1 no
const char *__thiscall DPCCodeEmitter::TextBuffer::GetCString()
{
    return streamObj.str().c_str();
}
