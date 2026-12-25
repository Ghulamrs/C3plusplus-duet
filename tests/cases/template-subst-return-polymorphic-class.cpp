// A class with a virtual function returned by value from a class template's member: the named local built in the caller's
// object, `*this`, a parameter and `*p` copied by the class's copy constructor, which sets the copy's own vptr.
extern "C" int printf(const char *, ...);
template <int N> struct Vec {
    double v[N];
    Vec scaled(double s) const { Vec r; for (int i = 0; i < N; i++) r.v[i] = v[i] * s; return r; }
    Vec self() const { return *this; }
    Vec pick(const Vec &o, bool mine) const { if (mine) return *this; return o; }
    Vec from(const Vec *p) const { return *p; }
    virtual double first() const { return v[0]; }
    double sum() const { double t = 0; for (int i = 0; i < N; i++) t += v[i]; return t; }
};
template <class T> struct Cell {
    T held;
    int tag;
    Cell bumped() const { Cell c; c.held = held; c.tag = tag + 1; return c; }
    Cell same() const { return *this; }
    virtual int kind() const { return tag * 10; }
    virtual ~Cell() {}
};
struct Loud : Cell<int> {
    int kind() const { return 7; }
};
int main() {
    Vec<3> a;
    a.v[0] = 1; a.v[1] = 2; a.v[2] = 3;
    Vec<3> b = a.scaled(2.0), c = a.self(), d = a.pick(b, false), e = a.pick(b, true), f = a.from(&b);
    Vec<2> g;
    g.v[0] = 4; g.v[1] = 5;
    Vec<2> h = g.scaled(0.5);
    printf("%g %g %g %g %g %g\n", b.sum(), c.first(), d.sum(), e.sum(), f.first(), h.sum());
    Cell<int> x;
    x.held = 3; x.tag = 1;
    Cell<int> y = x.bumped(), z = y.same();
    Loud l;
    l.held = 9; l.tag = 4;
    Cell<int> s = l.same(), t = l.bumped();
    printf("%d %d %d %d %d %d\n", y.tag, z.kind(), s.kind(), t.kind(), s.held, t.tag);
    return 0;
}
