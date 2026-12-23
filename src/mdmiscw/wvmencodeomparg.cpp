// The signature of one argument of an OpenMP runtime function.
#include "fleet/mdmiscw_wvm.h"

tagCORSIGBUILDER *IMetaGetNewCorsigBuilder(unsigned long, int);
void IMetaEncodeElementType(tagCORSIGBUILDER *builder, CorElementType type);
tagCORSIG *IMetaGetCorsigFromCorsigBuilder(tagCORSIGBUILDER *builder, int);

// @ 0x101f70d0 forced frame align pad; conv ?IMetaGetNewCorsigBuilder@@YIPAUtagCORSIGBUILDER@@KH@Z dead=0,1
tagCORSIG *WvmEncodeOmpArg(unsigned char type)
{
    tagCORSIGBUILDER *builder = IMetaGetNewCorsigBuilder(0, 0);
    // 1 to 12 are the element types and 13 to 24 pointers to them.
    switch (type) {
    case 13: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 1:  IMetaEncodeElementType(builder, ELEMENT_TYPE_I); break;
    case 14: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 2:  IMetaEncodeElementType(builder, ELEMENT_TYPE_I1); break;
    case 15: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 3:  IMetaEncodeElementType(builder, ELEMENT_TYPE_I2); break;
    case 16: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 4:  IMetaEncodeElementType(builder, ELEMENT_TYPE_I4); break;
    case 17: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 5:  IMetaEncodeElementType(builder, ELEMENT_TYPE_I8); break;
    case 18: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 6:  IMetaEncodeElementType(builder, ELEMENT_TYPE_U); break;
    case 19: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 7:  IMetaEncodeElementType(builder, ELEMENT_TYPE_U1); break;
    case 20: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 8:  IMetaEncodeElementType(builder, ELEMENT_TYPE_U2); break;
    case 21: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 9:  IMetaEncodeElementType(builder, ELEMENT_TYPE_U4); break;
    case 22: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 10: IMetaEncodeElementType(builder, ELEMENT_TYPE_U8); break;
    case 23: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 11: IMetaEncodeElementType(builder, ELEMENT_TYPE_R4); break;
    case 24: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 12: IMetaEncodeElementType(builder, ELEMENT_TYPE_R8); break;
    case 26: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 25: IMetaEncodeElementType(builder, ELEMENT_TYPE_PTR);
    case 28: IMetaEncodeElementType(builder, ELEMENT_TYPE_VOID); break;
    case 27: IMetaEncodeElementType(builder, ELEMENT_TYPE_FNPTR); break;
    default: __assume(0); // The original jumps through the table without a range check.
    }
    return IMetaGetCorsigFromCorsigBuilder(builder, 0);
}
