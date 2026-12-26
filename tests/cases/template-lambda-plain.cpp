// Lambdas in templates that capture nothing, with the function each converts to, and ones whose return type the parameters decide.
extern "C" int printf(const char *, ...);
int twice(int (*f)(int), int n) { return f(f(n)); }
template <class F, class T> T apply(F f, T t) { return f(t); }
template <class T> T run(T v) {
    auto inc = [](T a) { return a + T(1); };
    auto same = [](int a) { return a * 10; };
    auto put = [](int k) { printf("put %d, ", k); };
    auto kept = [v](T by) { return v * by; };
    put(7);
    return inc(v) + same(2) + kept(v);
}
template <class T> struct Box {
    T own;
    int go(int n) { auto dbl = [](int a) -> int { return a + a; }; return dbl(n) + static_cast<int>(own); }
    int out(int n);
    T *at(int n) { auto next = [this](int k) { return &own + k; }; return next(n); }
};
template <class T> int Box<T>::out(int n) { auto neg = [](T a, T b) -> T { return b - a; }; return static_cast<int>(neg(own, own + static_cast<T>(n))); }
template <class T> int through(T t) { auto third = [](int a) { return a * 3; }; return twice(third, 2) + static_cast<int>(t); }
struct Num { int k; operator int() const { return k + 1; } };
int half(int n) { return n / 2; }
template <class T> int halved(T v) { return half(v); }
int main() {
    Num n = { 41 };
    Box<int> a = { 5 };
    Box<double> b = { 2.5 };
    printf("%d %.1f\n", run(4), run(7.5));
    printf("%d %d %d %d %d\n", a.go(3), b.go(4), a.out(6), b.out(7), *a.at(0) + static_cast<int>(*b.at(0)));
    printf("%d\n", through(2) + halved(n));
    printf("%d\n", apply([](int k) { return k - 1; }, 5));
    return 0;
}
