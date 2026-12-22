namespace std {
class _Generic_error_category {
public:
    virtual const char *name() const;
};
class _Iostream_error_category {
public:
    virtual const char *name() const;
};

// @ 0x101c09c0 exact
const char *_Generic_error_category::name() const
{
    return "generic";
}

// @ 0x101c09d0 exact
const char *_Iostream_error_category::name() const
{
    return "iostream";
}
} // namespace std
