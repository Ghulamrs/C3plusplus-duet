// Calls to the functions of a second, a virtual, a private and a far base: through this, named alone, through an object, a pointer and a call.
extern "C" int printf(const char *, ...);
struct F { int f; F() : f(1) {} int one() const { return f; } static int s() { return 8; } virtual int vf() { return f; } void set(int x) { f = x; } int &ref() { return f; } };
struct G { int g; G() : g(2) {} int two() const { return g; } int two(long) { return g * 2; } int vg() { return g; } G &self() { return *this; } };
struct K { int k; K() : k(6) {} int kk() const { return k; } int kk(const char *) { return k * 100; } void add(int x) { k += x; } static int ks() { return 30; } };
struct M : F, G { int m; M() : m(3) {} int three() { return m + two(); } int vg() { return m; } };
template <class T> struct D : F, G { T d; D() : d(4) {} int r() { return one() + two() + this->two(1L) + s() + vf() + vg(); } void w(int x) { set(x); this->set(x + 1); ref()++; self().g = 9; } };
template <class T> struct E : D<T> { T e; E() : e(5) {} int q() { return this->one() + this->two() + this->two(4L) + this->vg() + this->d; } };
template <class T> struct P : public F, private G { int r() { return two() + this->two(3L) + self().g + vg(); } };
template <class T> struct V : virtual K { T v; V() : v(7) {} int r() { add(1); this->add(2); return kk() + this->kk("") + ks() + this->ks(); } V &me() { return *this; } };
template <class T> struct W : V<T> { int s() { return this->kk() + this->r(); } };
template <class T> int all(T &t) { return t.one() + t.two() + t.two(1L) + t.vg() + t.vf() + t.s(); }
template <class T> int held(const T *t) { return t->one() + t->two(); }
template <class T> int copied(T t) { t.set(7); t.self().g = 4; return t.one() + t.two(); }
template <class T> int shared(T &t) { t.add(4); return t.kk() + t.kk("") + t.ks() + t.me().kk() + (&t)->me().kk(); }
template <class T> struct Q { D<T> d; E<T> *p; int r() { return d.two() + p->two() + d.vg() + p->one(); } };
int main() {
    D<long> d;
    E<int> e;
    M m;
    e.w(3);
    P<int> p;
    V<int> v;
    W<char> w;
    Q<int> q;
    q.p = &e;
    int r[] = { d.r(), e.r(), e.q(), all(e), all(d), all(m), held(&e), held(&m), copied(d), copied(e), p.r(), v.r(), w.s(), shared(v), shared(w), q.r() };
    for (unsigned i = 0; i < sizeof r / sizeof r[0]; i++) printf("%d ", r[i]);
    printf("\n");
    return 0;
}
