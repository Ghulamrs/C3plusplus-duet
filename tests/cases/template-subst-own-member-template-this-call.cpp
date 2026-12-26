// An ordinary class's member template calling the class's own functions through `this`: overloads, a const and a virtual one, a
// static one, a reference and a class result, and a base's from a derived class's member template.
extern "C" int printf(const char *, ...);
struct Pt { int x, y; };
struct Counter {
    int n;
    Pt at;
    Counter() : n(0) { at.x = 1; at.y = 2; }
    int get() const { return n; }
    void add(int k) { n += k; }
    void add(long k) { n += (int)k * 100; }
    int scaled(int k) const { return n * k; }
    int &ref() { return n; }
    Pt where() const { return at; }
    virtual int tag() const { return 1; }
    static int twice(int x) { return 2 * x; }
    template <class T> int plus(T t) { add(t); return get(); }
    template <class T> int times(T t) const { return scaled((int)t) + tag(); }
    template <class T> int viaStatic(T t) { return twice((int)t) + get(); }
    template <class P> void until(P p) { while (!p(get())) add(1); }
    template <class T> int bump(T t) { ref() += (int)t; return n; }
    template <class T> int corner(T t) const { Pt p = where(); return p.x + p.y + (int)t; }
};
struct Derived : Counter {
    int tag() const { return 2; }
    template <class T> int both(T t) { add(1); return scaled((int)t) + tag(); }
    int own(int k) const { return k + 1000; }
    template <class T> int mine(T t) { return own((int)t) + get(); }
};
struct AtLeast { int k; bool operator()(int n) const { return n >= k; } };
int main() {
    Counter c; Derived d;
    int a = c.plus(3), b = c.plus(2L), e = c.times(2), f = c.times(3.0), g = c.viaStatic((short)4);
    AtLeast al = { 210 }; c.until(al);
    int h = c.n, i = c.bump(5), j = c.corner(7L);
    printf("%d %d %d %d %d %d %d %d\n", a, b, e, f, g, h, i, j);
    Counter *pc = &d;
    int k = d.both(2), l = d.mine(3), m = pc->times(2), o = d.plus(4);
    printf("%d %d %d %d\n", k, l, m, o);
    return 0;
}
