// A member's own function returning a reference to a class, its result assigned, copied or a member of it used.
extern "C" int printf(const char *, ...);
struct Told {
    int v;
    Told(int a = 0) : v(a) {}
    Told(const Told &o) : v(o.v + 100) {}
    Told &operator=(const Told &o) { v = o.v + 1; return *this; }
    int twice() const { return v * 2; }
};
struct Flat { int v; short w; int twice() const { return v * 2; } };
template <class T> struct Keep {
    struct In { T a; int b; const T &get() const { return a; } };
    T m;
    In i;
    int n;
    T &item() { return m; }
    const In &in() const { return i; }
    Keep &self() { n++; return *this; }
    void set(const T &c) { item() = c; i.a = c; this->self().n += 5; }
    T copy() { return item(); }
    const T &get() const { return in().get(); }
    T inner() const { return in().a; }
    int all() { return item().v + self().n + in().b + this->item().twice(); }
};
template <class T> int all(Keep<T> &k, const T &c) {
    k.n = 1;
    k.i.b = 3;
    k.set(c);
    return k.all();
}
int main() {
    Keep<Told> a;
    Keep<Flat> b;
    Told t(5);
    Flat f = { 7, 8 };
    int x = all(a, t), y = all(b, f);
    printf("%d %d %d %d ", x, a.copy().v, a.get().v, a.inner().v);
    printf("%d %d %d %d\n", y, b.copy().v, b.get().v, b.inner().v);
    return 0;
}
