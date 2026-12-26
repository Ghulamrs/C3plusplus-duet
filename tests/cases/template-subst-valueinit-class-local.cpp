// `T t = T();` of a class nothing constructs: the local is the zeroed temporary's bytes, made from
// the read with the replay's frame - by a type parameter, by a class's own name over a value, by `auto`.
#include <cstdio>
typedef decltype(sizeof 0) size_t;

struct Pair { double a, b; int n; };
struct Wide { long a[5]; int n; };
struct Mixed { char c; float f; short s; };
struct Derived : Pair { int extra; };
struct Empty {};
template <size_t N> struct Vec { double v[N]; };

template <class T> T plain(int) { T t = T(); return t; }
template <class T> T last(int n) { T sum = T(); for (int i = 0; i < n; i++) { T step = T(); step.n = i; sum = step; } return sum; }
template <class T> int sized(int) { const T t = T(); return static_cast<int>(sizeof t); }
template <class T> double bound(int) { const T &r = T(); T &&m = T(); m.a = 2; return r.a + m.a; }
template <class T> double deduced(int) { auto t = T(); const auto u = T(); return t.a + u.b; }
template <class T> double two(int) { T t = T(), u = T(); u.a = 3; return t.a + u.a; }

template <class T> struct Box {
    T held;
    T fresh() const { T t = T(); return t; }
    void reset() { T t = T(); held = t; }
    long count(int n) const { long s = 0; for (int i = 0; i < n; i++) { T t = T(); t.n = i; s += t.n; } return s; }
    template <class X> X other(X) const { X r = X(); return r; }
    template <size_t K> Vec<K> sized(const Vec<K> &) const { Vec<K> r = Vec<K>(); return r; }
    template <size_t K> Vec<K + 1> wider(const Vec<K> &from) const { Vec<K + 1> r = Vec<K + 1>(); r.v[K] = from.v[0]; return r; }
};

int main() {
    Pair p = plain<Pair>(1); Wide w = plain<Wide>(1); Mixed m = plain<Mixed>(1); Derived d = plain<Derived>(1);
    std::printf("%g %g %ld %d %d %g %d %g %d\n", p.a, p.b, w.a[4], w.n, m.c, static_cast<double>(m.f), m.s, d.b, d.extra);
    std::printf("%d %d %d %d %d\n", last<Pair>(3).n, last<Wide>(2).n, sized<Empty>(1), sized<Wide>(1) == static_cast<int>(sizeof(Wide)), sized<Mixed>(1));
    std::printf("%g %g %g\n", bound<Pair>(1), deduced<Pair>(1), two<Pair>(1));
    Box<Pair> b; b.held.a = 4; b.reset(); Pair f = b.fresh(); Wide o = b.other(w); Mixed o2 = b.other(m);
    Vec<2> v = Vec<2>(); v.v[0] = 6; Vec<2> s = b.sized(v); Vec<3> x = b.wider(v);
    std::printf("%g %g %ld %d %ld %g %g %g\n", b.held.a, f.b, o.a[2], o2.s, b.count(4), s.v[1], x.v[2], x.v[0]);
    Box<Wide> bw; bw.reset();
    std::printf("%ld %ld\n", bw.held.a[3], bw.count(3));
    return 0;
}
