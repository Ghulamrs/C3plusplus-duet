// `c ? a : b` over two objects of the class under the binding, used where it stands: returned, copied, assigned both
// ways, its member read and written, its address taken, passed on, nested; one arm const makes it const.
extern "C" int printf(const char *, ...);

struct Own {
    int x;
    Own() : x(0) {}
    Own(const Own &o) : x(o.x + 100) {}
    Own &operator=(const Own &o) { x = o.x + 1000; return *this; }
    ~Own() { x = -1; }
};
struct Agg { int x, y; };

template <class T> int shown(const T &t) { return t.x; }
template <class T> T valued(T &a, const T &b, int n) { return n ? a : b; }
template <class T> const T &referred(T &a, const T &b, int n) { return n ? a : b; }
template <class T> int copied(T &a, const T &b, int n) { T t = n ? a : b, u(n ? b : a); return t.x + u.x; }
template <class T> int written(T &a, T &b, const T &c, int n) {
    T t;
    t = n ? a : c;
    (n ? a : b) = c;
    (n ? b : a).x += 7;
    return t.x + a.x * 3 + b.x * 5;
}
template <class T> int reached(T &a, T &b, const T &c, int n) {
    const T &r = n ? a : c;
    T *p = &(n ? b : a);
    return r.x + p->x + (n > 1 ? n > 5 ? a : b : b).x + shown(n ? a : c);
}

template <class T> void all() {
    T a, b, c;
    a.x = 1, b.x = 2, c.x = 4;
    T kept = valued(a, c, 0);
    const T &same = referred(a, c, 1);
    printf("%d %d %d\n", kept.x, same.x, copied(a, c, 1));
    const int first = written(a, b, c, 1), second = written(a, b, c, 0);
    printf("%d %d %d\n", first, second, reached(a, b, c, 3));
}

int main() {
    all<Own>();
    all<Agg>();
    return 0;
}
