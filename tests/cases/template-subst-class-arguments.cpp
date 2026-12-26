// Classes passed on by a template: by value from an lvalue, a temporary and a call's result, bound to references, and arrays of them.
extern "C" int printf(const char *, ...);
struct Plain { int x; short y; };
int live = 0;
struct Own {
    int x;
    Own() : x(1) { live++; }
    Own(int k) : x(k) { live++; }
    Own(const Own &o) : x(o.x) { live++; }
    Own &operator=(const Own &o) { x = o.x; return *this; }
    ~Own() { live--; }
};
struct Moving {
    int x;
    Moving() : x(1) { live++; }
    Moving(int k) : x(k) { live++; }
    Moving(const Moving &o) : x(o.x) { live++; }
    Moving(Moving &&o) : x(o.x) { o.x = 0; live++; }
    Moving &operator=(const Moving &o) { x = o.x; return *this; }
    ~Moving() { live--; }
};
Plain make(int k, const Plain *) { Plain p = { k, 3 }; return p; }
Own make(int k, const Own *) { return Own(k); }
Moving make(int k, const Moving *) { return Moving(k); }
int byValue(Plain p) { return p.x; }
int byValue(Own o) { return o.x; }
int byValue(Moving m) { return m.x; }
int byReference(const Plain &p) { return p.x; }
int byReference(const Own &o) { return o.x; }
int byReference(const Moving &m) { return m.x; }
template <class U> int taken(U u) { return u.x; }
template <class U> int bound(const U &u) { return u.x; }
template <class U> int second(const U *p) { return p[1].x; }
template <class U> int last(const U (&a)[2]) { return a[1].x + 2; }
struct Tool { int value(Plain p) const { return p.x; } int value(Own o) const { return o.x; } int value(Moving m) const { return m.x; } };
template <class U> struct Box {
    U u;
    Box(const U &k) : u(k) {}
    U get() const { return u; }
    int use(U k) const { return k.x; }
    int mine(U k) { return k.x; }
    int all() { return use(u) + byValue(get()) + bound(get()) + use(U(u)) + use(get()) + this->mine(u) + this->mine(get()); }
};
template <class T> int plainly(const T &c, int n) {
    const T *w = 0;
    int s = byValue(c) + byValue(T(c));
    s += byValue(make(n, w)) + byReference(T(c));
    return s + byReference(make(n + 1, w));
}
template <class T> int deduced(const T &c, int n) {
    const T *w = 0;
    int s = taken(c) + taken(T(c));
    s += taken(make(n, w)) + bound(T(c));
    return s + bound(make(n + 1, w));
}
template <class T> int members(const T &c, int n) {
    const T *w = 0;
    Tool t;
    Box<T> b(c);
    int s = t.value(c) + t.value(T(c));
    s += t.value(make(n, w)) + T(c).x;
    return s + b.all();
}
template <class T> int arrays(const T &c) {
    T a[2];
    a[1] = c;
    return second(a) + last(a);
}
template <class T> void run(const T &c) {
    printf("%d\n", plainly(c, 2));
    printf("%d\n", deduced(c, 2));
    printf("%d\n", members(c, 2));
    printf("%d\n", arrays(c));
}
int main() {
    Plain p = { 5, 2 };
    run(p);
    run(Own(6));
    run(Moving(7));
    printf("%d\n", live);
}
