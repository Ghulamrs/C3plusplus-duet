// `c ? a : b` of two lvalues of one class, bound to a reference.
extern "C" int printf(const char *, ...);
struct Told {
    int v;
    explicit Told(int a) : v(a) {}
    Told(const Told &o) : v(o.v + 100) {}
    bool operator<(const Told &o) const { return v < o.v; }
};
template <class T> const T &least(const T &a, const T &b) { return b < a ? b : a; }
template <class T> T &pick(bool c, T &a, T &b) { return (c ? a : b); }
template <class T> int bump(bool c, T &a, T &b) { T &r = c ? a : b; r.v += 5; const T &k = c ? b : a; return r.v * 1000 + k.v; }
int main() {
    Told a(3), b(8);
    pick(true, a, b).v++;
    printf("%d %d %d", least(a, b).v, least(b, a).v, bump(false, a, b));
    printf(" %d %d %d\n", a.v, b.v, least(4, 2));
    return 0;
}
