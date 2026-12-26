// A base built from the derived object a constructor is given: the copy of its base part, among the base's other constructors.
extern "C" int printf(const char *, ...);
struct B { int b; B(int x) : b(x) {} B(const B &o) : b(o.b + 1) {} B(const char *, int) : b(0) {} };
struct W { int w; W() : w(1) {} W(W &o) : w(o.w + 10) { o.w = 2; } W(const W &o) : w(o.w + 20) {} };
struct Tag {}; struct Tagged : Tag { int t; Tagged() : t(4) {} };
struct S { int s; S(const Tag &) : s(1) {} S(const Tagged &t) : s(t.t) {} S(long) : s(3) {} };
template <class T> struct D : B { T n; D(T x) : B(int(x)), n(x) {} D(const D &o) : B(o), n(o.n) {} };
template <class T> struct E : D<T>, W { E(T x) : D<T>(x) {} E(E &o) : D<T>(o), W(o) {} E(const E &o, int) : D<T>(o), W(o) {} };
template <class T> struct G : S { Tagged m; G(const T &x) : S(x) {} };
template <class T> struct M { D<T> d; W w; M(const E<T> &e, E<T> &f) : d(e), w(f) {} };
int main() {
    D<int> d(3), e(d);
    E<long> f(5), g(f), h(f, 0);
   
    G<Tagged> m = Tagged();
    M<long> n(f, g);
    printf("%d %d %d %d %d %d %d %d %d %d\n", e.b, e.n, g.b, g.w, h.b, h.w, f.w, m.s, n.d.b, n.w.w);
    return 0;
}
