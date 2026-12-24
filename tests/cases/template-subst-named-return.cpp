// A local returned by name, built in the caller's object, and one the function may not build there.
extern "C" int printf(const char *, ...);
struct Told {
    int v;
    explicit Told(int a) : v(a) { printf("+%d ", v); }
    Told(const Told &o) : v(o.v + 100) { printf("copy "); }
    ~Told() { printf("~%d ", v); }
};
template <class T> T made(int a) { T t(a); t.v += 1; return t; }
template <class T> T either(int a) { T t(a); if (a > 5) { t.v = 5; return t; } t.v *= 2; return t; }
template <class T> T loop(int n) { T t(0); for (int i = 0; i < n; i++) { T u(i); t.v += u.v; } return t; }
template <class T> struct Box {
    T held;
    explicit Box(int a) : held(a) {}
    Box(const Box &o) : held(o.held) { printf("box "); }
    Box plus(int k) const { Box b(held.v); b.held.v += k; return b; }
};
int main() {
    { Told a = made<Told>(3); printf("%d\n", a.v); }
    { Told a = either<Told>(4), b = either<Told>(9); printf("%d %d\n", a.v, b.v); }
    { Told a = loop<Told>(3); printf("%d\n", a.v); }
    { Box<Told> x(1), y = x.plus(6); printf("%d\n", y.held.v); }
    printf("\n");
    return 0;
}
