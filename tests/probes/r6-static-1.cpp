extern "C" int printf(const char *, ...);

int g = 3;
enum Color { Red = 2, Blue = 9 };
struct Point { int x, y; };
struct Line { Point a; Point b[2]; double w; };

template <class T, int N> struct S {
    static T zero;
    static T value;
    static const T fixed;
    static double real;
    static const double ratio;
    static unsigned long long big;
    static unsigned long long bigs[2];
    static bool flag;
    static Color color;
    static char chars[4];
    static T grid[2][3];
    static Line line;
    static T braced;
    static T empty;
    static T *none;
    static int sized;
    static int fromParam;
    static const int K = N * 2;
    static int viaK;
    static const int L = 4;
    static float single;
    enum { Count = 2, Dep = N + 5 };
    static int counts[Count];
    static int dep;
    struct In { static int deep; static const int Own = 6; static int own; static int outer; };
};
template <class T, int N> T S<T, N>::zero;
template <class T, int N> T S<T, N>::value = 7;
template <class T, int N> const T S<T, N>::fixed = 5;
template <class T, int N> double S<T, N>::real = 2.5 * N;
template <class T, int N> const double S<T, N>::ratio = 1.0 / 4;
template <class T, int N> unsigned long long S<T, N>::big = ~0ULL;
template <class T, int N> unsigned long long S<T, N>::bigs[2] = { ~0ULL, 1ULL << 63 };
template <class T, int N> bool S<T, N>::flag = sizeof(T) > 4;
template <class T, int N> Color S<T, N>::color = Blue;
template <class T, int N> char S<T, N>::chars[4] = { 'a', 'b', 98 };
template <class T, int N> T S<T, N>::grid[2][3] = { { 1, 2, 3 }, { 4 } };
template <class T, int N> Line S<T, N>::line = { { 1, 2 }, { { 3, 4 }, { 5 } }, 6.5 };
template <class T, int N> T S<T, N>::braced = { 11 };
template <class T, int N> T S<T, N>::empty = {};
template <class T, int N> T *S<T, N>::none = 0;
template <class T, int N> int S<T, N>::sized = sizeof(T) * N + sizeof(S<T, N>);
template <class T, int N> int S<T, N>::fromParam = N ? N * 10 : -1;
template <class T, int N> int S<T, N>::viaK = K + L;
template <class T, int N> const int S<T, N>::L;
template <class T, int N> float S<T, N>::single = -0.1f;
template <class T, int N> int S<T, N>::counts[Count] = { Count, L };
template <class T, int N> int S<T, N>::dep = Dep;
template <class T, int N> int S<T, N>::In::deep = N + 1;
template <class T, int N> int S<T, N>::In::own = Own;
template <class T, int N> int S<T, N>::In::outer = K;

template <class T, int N> void show() {
    typedef S<T, N> X;
    printf("%g %g %g %g %g\n", (double)X::zero, (double)X::value, (double)X::fixed, X::real, X::ratio);
    printf("%llu %llu %llu %d %d %s\n", X::big, X::bigs[0], X::bigs[1], X::flag ? 1 : 0, (int)X::color, X::chars);
    printf("%g %g %g\n", (double)X::grid[0][2], (double)X::grid[1][0], (double)X::grid[1][2]);
    printf("%d %d %d %d %g %g %g %d\n", X::line.a.y, X::line.b[0].x, X::line.b[1].x, X::line.b[1].y, X::line.w, (double)X::braced, (double)X::empty, X::none == 0);
    const int *l = &X::L;
    printf("%d %d %d %d %g %d %d %d\n", X::sized > 0, X::fromParam, X::viaK, *l, (double)X::single, X::counts[0], X::counts[1], X::dep);
    typedef typename X::In I;
    printf("%d %d %d\n", I::deep, I::own, I::outer);
}

int main() {
    show<int, 3>();
    show<double, 2>();
    show<char, 5>();
    show<unsigned short, 1>();
    return g - 3;
}
