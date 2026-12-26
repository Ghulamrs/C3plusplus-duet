// R6: a signature's `decltype` typed under the deduced binding over classes and pointers: a constructor's prvalue, a call of the
// function the operands rank best, [expr.add] and [expr.rel] over pointers - and what the binding makes ill-formed
// ([temp.deduct]/8) drops the template for the function beside it.
extern "C" int printf(const char *, ...);

struct Point {
    int x, y;
    Point(int a, int b) : x(a), y(b) {}
    int sum() const { return x + y; }
    int move() { return ++x; }
};
struct Unit { Unit() {} int sum() const { return 1; } };

int kind(const Point &p) { return p.sum(); }
long kind(const Unit &) { return 100; }
char kind(const int *p) { return static_cast<char>('a' + *p); }
double kind(double d) { return d / 2; }

template <class T> decltype(T(1, 2).sum()) pair(const T &t) { return t.sum(); }
int pair(...) { return -1; }
template <class T> decltype(T(-1)) minus(T) { return T(-1); }
int minus(const Point &) { return -2; }
template <class T> auto kindOf(const T &t) -> decltype(kind(t)) { return kind(t); }
template <class T> auto total(const T &t) -> decltype(t.sum()) { return t.sum(); }
int total(...) { return -3; }
template <class T> auto step(const T &t, int) -> decltype(t.move()) { return 0; }
int step(const Point &, long) { return -4; }
template <class T> decltype(T() + T()) add(T a, T b) { return a + b; }
int add(...) { return -5; }
template <class T> auto apart(T a, T b) -> decltype(a - b) { return a - b; }
template <class T> auto next(T a, int n) -> decltype(a + n) { return a + n; }
template <class T> auto less(T a, T b) -> decltype(a < b) { return a < b; }
template <class T> auto scaled(T a, int n) -> decltype(a * n) { return a * n; }
int scaled(const void *, long) { return -6; }

int main() {
    Point p(3, 4);
    Unit u;
    int v[3] = {5, 6, 7};
    printf("%d %d\n", pair(p), pair(1));
    printf("%d %g %d\n", minus(2), minus(2.5), minus(p));
    printf("%d %ld %c %g\n", kindOf(p), kindOf(u), kindOf(&v[0]), kindOf(3.0));
    printf("%d %d %d %d\n", total(p), total(u), total(1), step(p, 0));
    printf("%d %g %d\n", add(1, 2), add(1.5, 2.0), add(&v[0], &v[1]));
    *next(&v[0], 1) = 9;
    printf("%d %d %d %d %d\n", static_cast<int>(apart(&v[2], &v[0])), v[1], less(&v[0], &v[1]), scaled(3, 4), scaled(&v[0], 4));
    return 0;
}
