// The class a member call on a class over the parameters gives: a member of it used, assigned, returned, or a local built from it.
extern "C" int printf(const char *, ...);
struct Told {
    int v;
    Told(int a = 0) : v(a) {}
    Told(const Told &o) : v(o.v + 100) {}
    ~Told() { v = -1; }
    Told &operator=(const Told &o) { v = o.v + 10; return *this; }
};
struct Flat { int v; short w; };
template <class T> struct Box {
    T v;
    Box(const T &a) : v(a) {}
    T copy() const { return v; }
    const T &get() const { return v; }
    T &ref() { return v; }
};
template <class T> int used(const T &c) {
    Box<T> b(c);
    b.ref() = c;
    b.copy();
    T x = b.copy(), y(b.get()), z = b.v;
    const T &r = b.get();
    x = b.get();
    y = b.copy();
    b.ref().v++;
    return x.v + y.v * 2 + z.v * 3 + r.v * 5 + b.copy().v + b.get().v;
}
template <class T> T got(const T &c) { Box<T> b(c); return b.get(); }
template <class T> T copied(const T &c) { Box<T> b(c); return b.copy(); }
template <class T> T &through(Box<T> &b) { return b.ref(); }
int main() {
    Told t(1);
    Flat f = { 1, 2 };
    Box<Told> a(t);
    Box<Flat> b(f);
    printf("%d %d %d %d %d", used(t), used(f), got(t).v, copied(t).v, got(f).v);
    printf(" %d %d %d %d\n", copied(f).w, got(5) + copied(6), through(a).v, through(b).v);
    return 0;
}
