// A call of an ordinary function over the parameter's value, which returns a class or a reference to one, in every place it may stand.
extern "C" int printf(const char *, ...);
struct Point { int a, b; };
struct Own {
    int v;
    Own(int k = 0) : v(k) { printf("c%d ", v); }
    Own(const Own &o) : v(o.v + 100) { printf("k%d ", v); }
    ~Own() { printf("d%d ", v); }
    Own &operator=(const Own &o) { v = o.v; printf("=%d ", v); return *this; }
    int get() const { return v; }
};
Point global;
Point point(int k) { Point p = { k, k + 1 }; return p; }
Point &shared(int k) { global.a = k; return global; }
Own own(int k) { return Own(k); }
const Own &kept(int k) { static Own o(7); o.v = k; return o; }
template <class T> int points(T k) {
    Point p = point(k), q;
    q = point(p.a);
    p = q = point(k);
    point(k);
    const Point &r = point(k);
    Point s(point(k)), t = shared(k);
    Point c = k > 1 ? point(k) : global;
    shared(k).b = 4;
    Point &u = shared(k);
    u.a++;
    int n = 0;
    n = point(k).b;
    return p.a + q.b + r.a + s.b + t.a + c.a + global.b + shared(k).a + n;
}
template <class T> int owned(T k) {
    Own a = own(k), b;
    b = own(k);
    own(k);
    const Own &r = own(k);
    Own c(own(k)), d = kept(k);
    for (int i = 0; i < 2; i++) {
        Own e = own(k);
        if (e.get() > 60) break;
    }
    if (own(k).v > 1) printf("| ");
    return a.v + b.v + r.v + c.v + d.v + own(k).get() + kept(k).get() + kept(k).v;
}
int main() {
    printf("%d %d\n", points(2), points('a'));
    printf("%d\n", owned(2));
    printf("%d\n", owned((char)65));
}
