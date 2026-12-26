// A class template's bit-fields of its parameter, named, unnamed and of width 0, read, stored, stepped, compared and copied,
// and an alignas on a member of the parameter.
extern "C" int printf(const char *, ...);
template <class T> struct Flags {
    T low : 3;
    T : 2;
    T high : 5;
    char tail;
    T : 0;
    T last : 7;
    void set(int v) { low = v & 3; high = v; last = -v; ++high; }
    int sum() const { return low * 100 + high * 10 + last; }
    bool less(const Flags &o) const { return high < o.high; }
};
struct FlagsInt { int low : 3; int : 2; int high : 5; char tail; int : 0; int last : 7; };
template <class T> struct Wide {
    char c;
    alignas(8) T v;
    char d;
};

int main() {
    Flags<int> f;
    f.set(5);
    Flags<int> g = f;
    g.high = 7;
    Flags<short> s;
    s.set(3);
    printf("%d %d %d %d\n", f.sum(), f.less(g), g.less(f), (int)(sizeof(f) == sizeof(FlagsInt)));
    printf("%d %d %d\n", s.sum(), (int)s.low, (int)sizeof(s));
    Wide<short> w;
    printf("%d %d %d\n", (int)sizeof(w), (int)alignof(Wide<short>), (int)((char *)&w.v - (char *)&w));
    return 0;
}
