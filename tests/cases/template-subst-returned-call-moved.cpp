#include <cstdio>
struct Point {
    int x;
    Point(int k) : x(k) {}
    Point(const Point &o) : x(o.x) {}
    Point &operator=(const Point &o) {
        x = o.x;
        return *this;
    }
};
Point doubled(Point p) { return Point(p.x * 2); }
template <class T> T same(const T &a) { return a; }
template <class T> T given(const T &a) { return same(a); }
template <class T> T twice(T a) { return doubled(a); }
template <class T> struct Box {
    T m;
    Box(const T &a) : m(a) {}
    T held(int k) const { return T(m.x + k); }
    T next() { return held(1); }
    T later() { return this->held(2); }
};
int main() {
    Point a(3);
    Box<Point> b(a);
    printf("%d %d\n", given(a).x, twice(a).x);
    printf("%d %d\n", b.next().x, b.later().x);
    return 0;
}
