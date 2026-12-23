extern "C" int printf(const char *, ...);
const int gi = 3; const double gd = 0.75; enum E { Five = 5 };
template <class T, int N> struct S {
    static const int K = N + 1;
    static const double Q;
    static double a, b, c, d, e, f, h, i, j, l;
    static float m; static T t, u; static double arr[3]; static const float cf;
};
template <class T, int N> const double S<T, N>::Q = 1.25;
template <class T, int N> double S<T, N>::a = 2.5 * N;
template <class T, int N> double S<T, N>::b = K * 0.1;
template <class T, int N> double S<T, N>::c = sizeof(T) * 1.5;
template <class T, int N> double S<T, N>::d = (N + 2) * 2 * 0.5;
template <class T, int N> double S<T, N>::e = Five / 2.0;
template <class T, int N> double S<T, N>::f = N;
template <class T, int N> double S<T, N>::h = static_cast<T>(N) / 4.0;
template <class T, int N> double S<T, N>::i = N > 2 ? 1.5 : 2.5;
template <class T, int N> double S<T, N>::j = -(N * 1.5) + 1;
template <class T, int N> double S<T, N>::l = gd * 2;
template <class T, int N> float S<T, N>::m = 0.1 * N;
template <class T, int N> T S<T, N>::t = 2.75;
template <class T, int N> T S<T, N>::u = T(N) + T(1);
template <class T, int N> double S<T, N>::arr[3] = { N, 0.5 * N, K };
template <class T, int N> const float S<T, N>::cf = N / 8.0f;
template <class T, int N> void show() {
    typedef S<T, N> X;
    printf("%.17g %.17g %.17g %.17g %.17g %.17g %.17g %.17g %.17g %.17g\n", X::a, X::b, X::c, X::d, X::e, X::f, X::h, X::i, X::j, X::l);
    printf("%.17g %.17g %.17g %.17g %.17g %.17g %.17g %.17g\n", X::m, (double)X::t, (double)X::u, X::arr[0], X::arr[1], X::arr[2], X::Q, X::cf);
}
int main() { show<int, 3>(); show<double, 7>(); show<char, 1>(); show<float, 2>(); return gi - 3; }
