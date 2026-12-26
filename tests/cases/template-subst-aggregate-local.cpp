// A local of a class over the parameters, or nested in one, from a braced list.
extern "C" int printf(const char *, ...);
struct Flat { int v; short w; };
template <class T> struct Walk {
    T *p;
    T &operator*() const { return *p; }
    Walk &operator++() { ++p; return *this; }
    Walk operator++(int) { Walk q = *this; ++p; return q; }
    bool operator!=(const Walk &o) const { return p != o.p; }
};
template <class T> struct Slot { T held; int at; const char *name; };
template <class T> struct Keep {
    struct In { T a; int b; };
    In i;
    void set(const T &c, int n) { In j = { c, n }; i = j; }
    Walk<T> from(T *p, int n) { Walk<T> w = { p + n }; return w; }
};
template <class T> int count(T *p, int n) { Walk<T> i = { p }, e{ p + n }; int k = 0; for (; i != e; ++i) k++; return k; }
template <class T> T second(T *p) { Walk<T> i = { p }; i++; return *i; }
template <class T> int slots(const T &c) { Slot<T> s = { c, 4 }, z = {}; return s.at * 10 + z.at + (s.name == z.name); }
int main() {
    int a[4] = { 5, 6, 7, 8 };
    Flat f[2] = { { 1, 2 }, { 3, 4 } };
    Keep<int> k;
    k.set(9, 3);
    Keep<Flat> g;
    g.set(f[1], 6);
    printf("%d %d %d %d", count(a, 4), count(f, 2), second(a), (*g.from(f, 1)).w);
    printf(" %d %d %d %d %d", k.i.a, k.i.b, *k.from(a, 2), g.i.a.v, g.i.b);
    printf(" %d %d\n", slots(2.5), slots(f[0]));
    return 0;
}
