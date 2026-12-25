// A class returned from an element, a nested member, an iterator or a conditional: copied once, or its address.
extern "C" int printf(const char *, ...);
struct Told {
    int v;
    Told(int a = 0) : v(a) {}
    Told(const Told &o) : v(o.v + 100) {}
    Told &operator=(const Told &o) { v = o.v; return *this; }
    ~Told() {}
};
struct Flat { int v; short w; };
template <class T> struct Walk { T *p; T &operator*() const { return *p; } };
template <class T> struct Row { T *e; T &operator[](int i) { return e[i]; } };
template <class T> struct Link {
    struct In { T a; int b; };
    T v;
    Link *next;
    In in;
    T last() const { return next->v; }
    T own() const { return this->v; }
    T inner() const { return in.a; }
    const T &seen() const { return next->in.a; }
};
template <class T> T pick(int n, T &a, T &c) { return n ? a : c; }
template <class T> T star(T *p) { Walk<T> i = { p }; return *i; }
template <class T> T at(T &c) { Row<T> r = { &c }; return (r[0]); }
int main() {
    Told a(5);
    Flat f = { 7, 8 };
    Link<Told> k, m;
    k.v = a, m.v = Told(6), k.next = &m, k.in.a = a, m.in.a = Told(7);
    Link<Flat> p, q;
    p.v = f, q.v = f, q.v.v = 9, p.next = &q, p.in.a = f, q.in.a = f;
    printf("%d %d %d %d ", k.last().v, k.own().v, k.inner().v, k.seen().v);
    printf("%d %d %d\n", pick(1, a, a).v, star(&a).v, at(a).v);
    printf("%d %d %d %d ", p.last().v, p.own().v, p.inner().v, p.seen().v);
    printf("%d %d %d\n", pick(0, f, f).v, star(&f).v, at(f).v);
    return 0;
}
