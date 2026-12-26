// `return e;` by value of an lvalue with a copy constructor of its own, in a member of a class template: an element, a
// member of a member, what a call returns by reference, `*p`, a base's member, one of two.
extern "C" int printf(const char *, ...);

int copies = 0;
struct Own {
    int x;
    Own() : x(0) {}
    Own(const Own &o) : x(o.x) { copies++; }
    ~Own() { x = -1; }
};
template <class T> struct Inner { T t; const T &get() const { return t; } T *at() { return &t; } };
template <class T> struct Base { T b; T &ref() { return b; } };
template <class T> struct Store : Base<T> {
    T e[3], m, *p;
    Inner<T> in;
    void fill() { for (int i = 0; i < 3; i++) e[i].x = i + 1; m.x = 4, in.t.x = 5, this->b.x = 6, p = e; }
    T element(int n) { return e[n]; }
    T nested(Store &o) { return o.in.t; }
    T called() { return in.get(); }
    T reached() { return *in.at(); }
    T pointed() { return p[1]; }
    T based() { return this->ref(); }
    T either(int n) { return n ? m : e[0]; }
};

int main() {
    Store<Own> s;
    s.fill();
    const Own a = s.element(2), b = s.nested(s), c = s.called(), d = s.reached();
    const Own e = s.pointed(), f = s.based(), g = s.either(0), h = s.either(1);
    printf("%d %d %d %d %d %d %d %d\n", a.x, b.x, c.x, d.x, e.x, f.x, g.x, h.x);
    printf("%d\n", copies);
    return 0;
}
