// R6: a class template's constexpr members made from their reads and run on them: a constructor's members, a body over its
// parameters, `this` and other objects, recursion, floating values - the constants of the default mode's evaluator.
extern "C" int printf(const char *, ...);

struct Plain {
    int q;
    constexpr Plain(int a) : q(a) {}
};

template <class T> struct Cell {
    T v;
    short k;
    constexpr Cell(T a) : v(a), k(a + 1) {}
    constexpr Cell(T a, int b) : v(a), k(b) {}
    constexpr T get() const { return this->v; }
    constexpr T add(const Cell &o) const { return o.v + (*this).v + o.get() + get(); }
    constexpr Cell plus(const Cell &o) const { return Cell(v + o.v, k); }
    constexpr const Cell &self() const { return *this; }
    constexpr Cell same() const { return *this; }
    constexpr T with(Plain p) const { return p.q + v; }
    constexpr double half() const { return v / 2.0; }
    constexpr float down() const { return -half() * 3; }
    constexpr bool big() const { return (half() > 1.25 && !(k == 2)) || v < 0; }
    constexpr unsigned long long shift(int n) const { return n == 0 ? 1ull : shift(n - 1) << 1; }
    constexpr T product(T n) const { return n <= 1 ? T(1) : T(n * product(n - 1)); }
    constexpr int mixed() const { return sizeof(T) + (int)half() - 'a' % 7 + ~k; }
    static constexpr T scaled(Plain p, T u) { return p.q * u; }
};

template <class T> struct Three {
    Cell<T> a;
    T z;
    Cell<T> b;
    constexpr Three(T x) : a(x), z(x * 3), b(x, 9) {}
    constexpr T sum() const { return a.get() + b.k + z + a.plus(b).get(); }
    constexpr Cell<T> first() const { return a; }
};

constexpr Cell<int> w(6);
constexpr Cell<double> x(1.5);
constexpr Three<long> d(5);
static_assert(w.add(w) == 24 && w.plus(w).get() == 12 && w.same().k == 7, "objects");
static_assert(w.with(4) == 10 && Cell<int>::scaled(Plain(3), 5) == 15, "a class by value");
static_assert(w.half() == 3.0 && w.big() && w.shift(5) == 32 && w.product(5) == 120, "numbers");
static_assert(x.down() == -2.25f && x.half() == 0.75 && !x.big(), "floating");
static_assert(d.sum() == 39 && d.first().get() == 5, "members");
constexpr int mixed = w.mixed();

int main() {
    int bound[w.product(3)];
    constexpr Cell<char> c('a');
    constexpr Three<short> l(7);
    static_assert(c.plus(1).get() == 'b', "local");
    printf("%d %d %d %ld %d %g %d\n", (int)sizeof bound, mixed, c.plus(2).get(), d.sum(), l.sum(), x.down(), w.self().get());
    switch (6) {
    case w.get(): printf("six\n");
    }
    return 0;
}
