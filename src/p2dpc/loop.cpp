struct LoopState {
    char field_0[0x18];
    int annotated;
    char field_1c[0x14];
};
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template<class T> void Append(T);
    };
    virtual void GenLoopAnnotation(int) = 0;
    char field_4[0x14];
    TextBuffer text;
    char field_19[0xc3];
    LoopState *loopState;
};

class HLSLEmitter : public DPCCodeEmitter {
    virtual void GenLoopAnnotation(int index);
};

// @ 0x10230cd0 forced frame align on
void HLSLEmitter::GenLoopAnnotation(int index)
{
    if (loopState[index].annotated)
        text.Append("[fastopt] ");
    text.Append("[allow_uav_condition] ");
}
