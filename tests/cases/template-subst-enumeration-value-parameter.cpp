// A non-type parameter of an enumeration type named in a body: its value under the binding with the enumeration's own type -
// cast, compared, promoted in arithmetic, an overload's argument, a deduced argument's type, an array bound, a template argument.
extern "C" int printf(const char *, ...);
enum Colour { Red = 3, Blue = 7 };
enum Sign { Neg = -2, Pos = 2 };
enum Wide : unsigned long long { Small = 1, Large = 9 };
enum class Mode : unsigned char { Off = 1, On = 250 };
int kind(int) { return 1; }
int kind(Colour) { return 2; }
int kind(Mode) { return 3; }
int kind(unsigned) { return 4; }
int kind(Sign) { return 5; }
template <int N> struct Tag { enum { v = N * 2 }; };
template <Colour C, Sign S> struct Mix {
    int x;
    int shade() const { return static_cast<int>(C) * 10 + x; }
    int which() const { return kind(C); }
    bool red() const { return C == Red; }
    Colour own() const { Colour c = C; return c; }
    int size() const { return (int)sizeof(C); }
    int sum() const { return C + 1; }
    int neg() const { return -C + S; }
    int bits() const { return C | Blue; }
    int promoted() const { return kind(C + 0) * 10 + kind(S); }
    int less() const { return (C < Blue ? 1 : 0) + (S < 0 ? 10 : 0); }
    int cond() const { return C ? 1 : 2; }
    int nots() const { return !C + !S; }
    int arr() const { int a[C]; a[0] = S; return (int)sizeof(a) + a[0]; }
    int tag() const { return Tag<C>::v; }
    int shift() const { return x << C; }
    Sign flip() const { return S == Neg ? Pos : Neg; }
};
template <Wide W> struct Wid {
    unsigned long long get() const { return W; }
    int k() const { return (int)sizeof(W); }
};
template <Mode M> struct Md {
    int x;
    int which() const { return kind(M); }
    int get() const { return static_cast<int>(M) + x; }
    bool on() const { return M == Mode::On; }
    Mode own() const { return M; }
    unsigned char raw() const { return static_cast<unsigned char>(M); }
};
template <Colour C> int freeKind() { return kind(C) * 10 + (C == Blue ? 1 : 0); }
int main() {
    Mix<Red, Neg> a; a.x = 1; Mix<Blue, Pos> b; b.x = 2;
    printf("%d %d %d %d %d %d %d %d\n", a.shade(), a.which(), (int)a.red(), (int)a.own(), a.size(), a.sum(), a.neg(), a.bits());
    printf("%d %d %d %d %d %d %d %d\n", a.promoted(), a.less(), a.cond(), a.nots(), a.arr(), a.tag(), a.shift(), (int)a.flip());
    printf("%d %d %d %d %d %d %d %d\n", b.shade(), b.which(), (int)b.red(), (int)b.own(), b.size(), b.sum(), b.neg(), b.bits());
    printf("%d %d %d %d %d %d %d %d\n", b.promoted(), b.less(), b.cond(), b.nots(), b.arr(), b.tag(), b.shift(), (int)b.flip());
    Wid<Small> s; Wid<Large> l; Md<Mode::Off> f; f.x = 1; Md<Mode::On> n; n.x = 2;
    printf("%llu %llu %d %d %d %d %d %d\n", s.get(), l.get(), s.k(), l.k(), f.which(), f.get(), (int)f.on(), (int)f.raw());
    printf("%d %d %d %d %d %d %d\n", n.which(), n.get(), (int)n.on(), (int)n.own(), (int)n.raw(), freeKind<Red>(), freeKind<Blue>());
    return 0;
}
