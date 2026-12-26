// The same without virtual functions in the virtual base, which Microsoft's layout takes too.
extern "C" int printf(const char *, ...);
struct L { const char *n; L(const char *s) : n(s) { printf("+%s ", n); } ~L() { printf("-%s ", n); } };
struct U { int u; U(int a, int b) : u(a * b) { printf("U%d ", u); } ~U() { printf("~U%d ", u); } };
struct V { int v; V(int a) : v(a) { printf("V%d ", v); } V(const V &o) : v(o.v + 1) {} ~V() { printf("~V%d ", v); } };
template <class T> struct A : virtual V { T a; A(T x) : V(int(x) + 1), a(x) { printf("A "); } ~A() { printf("~A "); } };
template <class T> struct B : virtual V, virtual U { T b; B(T x) : V(7), U(x, 2), b(x) { printf("B "); } T get() const { return b + v + u; } };
template <class T> struct D : A<T>, B<T> { L l; T d; D(T x, T y) : V(x * 10), U(1, x), A<T>(x), B<T>(y), l("l"), d(x + y) { printf("D "); if (y == 99) throw 1; } ~D() { printf("~D "); } int id(); };
template <class T> int D<T>::id() { return this->d + this->a + this->b + this->v; }
template <class T> struct E : D<T> { E(); ~E(); int e; };
template <class T> E<T>::E() : V(3), U(2, 2), D<T>(1, 2), e(5) { printf("E "); }
template <class T> E<T>::~E() { printf("~E "); }
template <class T> struct Q : virtual A<T> { L m; Q(const V &o) : V(o), A<T>(4), m("m") {} };
template <class T> struct R : E<T>, virtual L { R() : L("r"), V(8), U(1, 1) {} };
template <class T> struct S : virtual V { T s; S(T *p) : V(*p), s(*p) { if (*p == 13) throw 2; } };
int main() {
    { D<int> d(1, 2); V &v = d; printf("[%d %d %d] ", v.v, d.id(), d.get()); }
    { E<long> e; V *v = &e; printf("[%d %d] ", v->v, e.id()); }
    { V v(20); Q<int> q(v); printf("[%d %d] ", q.v, q.a); }
    { R<int> r; printf("[%d] ", r.id()); }
    try { D<int> d(1, 99); } catch (int k) { printf("caught%d ", k); }
    try { int n = 13; S<int> s(&n); } catch (int k) { printf("caught%d ", k); }
    D<short> *h = new D<short>(4, 5); delete h;
    printf("\n");
    return 0;
}
