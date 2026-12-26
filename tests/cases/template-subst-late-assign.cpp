// `a = b` of a class where either side is reached through a call, a nested member, `this` or an element.
extern "C" int printf(const char *, ...);
struct Told {
    int v;
    Told() : v(0) {}
    Told(int a) : v(a) {}
    Told &operator=(const Told &o) { v = o.v + 1; return *this; }
};
struct Flat { int v; short w; };
template <class T> struct Box { T v; T &ref() { return v; } };
template <class T> struct Row { T e[3]; T &operator[](int i) { return e[i]; } const T &operator[](int i) const { return e[i]; } };
template <class T> struct Pair {
    struct In { T a; int b; };
    T m;
    Box<T> x;
    In i;
    void set(const T &c, Pair &o) {
        this->m = c;
        x.ref() = m;
        i.a = x.v;
        o.i = i;
        i = o.i;
        m = o.i.a;
    }
};
template <class T> void fill(Row<T> &r, const T &c) { r[0] = c; for (int i = 1; i < 3; i++) r[i] = r[i - 1]; }
template <class T> void both(T &a, T *p, const T &c) { a = *p = c; }
int main() {
    Pair<Told> a, b;
    a.set(Told(10), b);
    printf("%d %d %d %d", a.m.v, a.x.v.v, a.i.a.v, b.i.a.v);
    Pair<Flat> f, g;
    Flat k = { 7, 8 };
    f.set(k, g);
    printf(" %d %d", f.m.v, g.i.a.w);
    Row<Told> r;
    fill(r, Told(20));
    printf(" %d %d", r[0].v, r[2].v);
    Row<Flat> q;
    fill(q, k);
    Told s, t;
    both(s, &t, Told(30));
    Flat u, w;
    both(u, &w, k);
    printf(" %d %d %d %d %d\n", q[2].v, s.v, t.v, u.v, w.w);
    return 0;
}
