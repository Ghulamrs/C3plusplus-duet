// [temp.variadic]/4: a template-id that names a pack's expansion beside other arguments is one class for each
// list of arguments - `Sum<Ns..., 4>` is not `Sum<Ns..., 5>`, nor `Sum<7, Ns...>` - in a class's member bodies,
// in a function template's body and in a base-specifier. The .expected is clang's.
extern "C" int printf(const char *, ...);

template <int... Ns> struct Sum;
template <> struct Sum<> { static const int value = 0; };
template <int N, int... Rest> struct Sum<N, Rest...> { static const int value = N + Sum<Rest...>::value; };
template <int... Ns> struct List { static const int size = sizeof...(Ns); };

template <int... Ns> struct W {
    int f() const { return Sum<Ns..., 4>::value; }
    int g() const { return Sum<Ns..., 5>::value; }
    int h() const { return Sum<7, Ns...>::value; }
};
template <int... Ns> int a() { return Sum<Ns..., 4>::value; }
template <int... Ns> int b() { return Sum<Ns..., 5>::value; }
template <int... Ns> int c() { return Sum<7, Ns...>::value + List<Ns..., 0, 0>::size; }
template <int... Ns> struct Wide : List<Ns..., 0> { int extra; };
template <int... Ns> struct Wider : List<Ns..., 0, 1> { int extra; };

int main() {
    W<1, 2> w;
    W<> e;
    printf("%d %d %d %d %d %d\n", w.f(), w.g(), w.h(), e.f(), e.g(), e.h());
    printf("%d %d %d\n", a<1, 2>(), b<1, 2>(), c<1, 2>());
    printf("%d %d %d\n", Wide<5, 6>::size, Wider<5, 6>::size, Wide<>::size);
    return 0;
}
