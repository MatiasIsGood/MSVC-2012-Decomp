enum CV_call_e { NearC = 0, NearFast = 4, NearStd = 7, ThisCall = 11, ClrCall = 17 };
struct FunctionType { unsigned char callingConvention; };
struct tagRICHTYPE {
    char field_0[0x10];
    FunctionType *function;
};
namespace TypeSystem {
class LookupContext {
    void SetCallingConvention(tagRICHTYPE *, CV_call_e);
};

// @ 0x10133cf0 forced 0,10,11/1,2,3,4,5,6,7,8,9
void LookupContext::SetCallingConvention(tagRICHTYPE *type, CV_call_e call)
{
    switch (call) {
    case NearC:    type->function->callingConvention = 0; break;
    case NearFast: type->function->callingConvention = 4; break;
    case NearStd:  type->function->callingConvention = 0x10; break;
    case ThisCall: type->function->callingConvention = 0x14; break;
    case ClrCall:  type->function->callingConvention = 0x18; break;
    default:       type->function->callingConvention = 0xc; break;
    }
}
}
