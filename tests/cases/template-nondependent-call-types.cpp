// R6: calls bound at the definition ([temp.nondep]) in a template's bodies, over types no parameter names: references to
// scalars and arrays, a class by reference, by value, by a temporary its constructor makes, and what returns one.
extern "C" int printf(const char *, ...);

struct Pair {
    int x, y;
    int sum() const { return x + y; }
};
struct Loud {
    int v;
    Loud(int a) : v(a) { printf("+%d ", a); }
    Loud(const Loud &o) : v(o.v + 100) { printf("copy%d ", v); }
    ~Loud() { printf("-%d ", v); }
};

struct Held {
    int v;
    Held() : v(2) {}
    Held(const Held &o) : v(o.v) {}
    ~Held() { v = 0; }
};
struct Copied { Held h; };      // copies and destructors no one wrote, defined because a made body calls them
struct Passed { Held h; };
struct Returned { Held h; };
struct Defaulted { Held h; };

int store = 5;
short small = 3;
int row[3] = {1, 2, 3};
Pair pair = {1, 2};
Loud loud(5);

int &cell() { return store; }
const int &constant() { return store; }
int &&expiring() { return static_cast<int &&>(store); }
int (&cells())[3] { return row; }
Pair &pairs() { return pair; }
Pair made() { Pair p = {7, 8}; return p; }
Loud fresh(int k) { return Loud(k); }

void bump(int &r) { r += 2; }
int twice(const int &r) { return r * 2; }
int taken(int &&r) { return r + 1; }
double half(const double &d) { return d / 2; }
int second(const int (&a)[3]) { return a[1]; }
void shift(Pair &p) { p.x++; }
int total(const Pair &p) { return p.sum(); }
int first(Pair p) { return p.x; }
int value(const Loud &l) { return l.v; }
int given(Loud l) { return l.v; }
Copied copied;
int copy(Copied c) { return c.h.v; }
int passed(Passed p, int b) { return p.h.v + b; }
Returned returned() { return Returned(); }
int defaulted(int k, Defaulted d = Defaulted()) { return k + d.h.v; }

template <class T> struct Calls {
    int n;
    T scalars(T t) {
        cell() = 9;
        bump(n);
        bump(cell());
        t += twice(n) + twice(7) + twice(small);
        t += taken(4) + taken(expiring()) + static_cast<T>(half(3));
        return t + cell() + constant() + second(cells());
    }
    T classes(T t) {
        Pair q = {3, 4};
        shift(q);
        shift(pairs());
        t += total(q) + total(pairs()) + total(made());
        return t + first(q) + first(made()) + value(loud);
    }
    T temporaries(T t) {
        t += value(6);
        t += value(fresh(7));
        t += given(loud);
        for (int i = 0; i < 2 && value(fresh(i)) == i; i++) t += 1;
        return t;
    }
    T unwritten(T t) {
        returned();
        return t + copy(copied) + passed(Passed(), 3) + defaulted(4);
    }
};
template <class T> T calls(T t) {
    bump(cell());
    int k = 2;
    t += twice(k) + total(pairs());
    return t + value(k) + constant();
}

int main() {
    Calls<int> a = {2};
    Calls<double> d = {2};
    const int s = a.scalars(1), c = a.classes(1), t = a.temporaries(1), f = calls(2);
    printf("%d %d %d %d\n", s, c, t, f);
    const double ds = d.scalars(1.5), dc = d.classes(1.5), dt = d.temporaries(1.5), df = calls(2.5);
    printf("%g %g %g %g %d\n", ds, dc, dt, df, store);
    printf("%d %g\n", a.unwritten(1), d.unwritten(1.5));
    return 0;
}
