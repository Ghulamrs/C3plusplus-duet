extern "C" int printf(const char *, ...);
int next(int n) { static int c = 0; c += n; printf("next %d\n", c); return c; }
struct R { int v; R(); R(int x); };
R::R() : v(7) { printf("R()\n"); }
R::R(int x) : v(x) { printf("R(%d)\n", x); }
struct D { int v; D(int x) : v(x) { printf("D(%d)\n", x); } D(const D &o) : v(o.v + 1) { printf("D copy\n"); } ~D() { printf("~D %d\n", v); } };
struct P { int a; double b; };
P make(int a) { P p; p.a = a; p.b = a * 0.5; return p; }
template <class T> T twice(T x) { return x + x; }
template <class T, int N> struct Box {
    static T zero, called, after, templated;
    static double real;
    static P pod, podZero;
    static R plain, ident, named;
    static D destroyed, sized;
    static T counted;
    static int base;
    static int pick() { return base + N; }
};
template <class T, int N> int Box<T, N>::base = N * 10;
template <class T, int N> T Box<T, N>::zero = T();
template <class T, int N> T Box<T, N>::called = next(N);
template <class T, int N> T Box<T, N>::after = Box<T, N>::called * 10;
template <class T, int N> T Box<T, N>::templated = twice<T>(sizeof(T) + N);
template <class T, int N> double Box<T, N>::real = next(1) * 1.5;
template <class T, int N> P Box<T, N>::pod = make(N);
template <class T, int N> P Box<T, N>::podZero = P();
template <class T, int N> R Box<T, N>::plain;
template <class T, int N> R Box<T, N>::ident = R();
template <class T, int N> R Box<T, N>::named(N + 21);
template <class T, int N> D Box<T, N>::destroyed(sizeof(T));
template <class T, int N> D Box<T, N>::sized(next(5));
template <class T, int N> T Box<T, N>::counted = pick() + 1;
template <class T, int N> void show() {
    typedef Box<T, N> B;
    printf("%d %d %d %d %g\n", (int)B::zero, (int)B::called, (int)B::after, (int)B::templated, B::real);
    printf("%d %g %d %g\n", B::pod.a, B::pod.b, B::podZero.a, B::podZero.b);
    printf("%d %d %d %d %d %d\n", B::plain.v, B::ident.v, B::named.v, B::destroyed.v, B::sized.v, (int)B::counted);
}
int main() { show<int, 3>(); show<char, 7>(); return 0; }
