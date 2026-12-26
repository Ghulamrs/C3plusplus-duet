extern "C" int printf(const char *, ...);
struct Plain { static const int P = 77; enum { Q = 5 }; };
template <class T, int N> struct Ring {
    static const int K = sizeof(T) * 2;
    enum { Dep = sizeof(T) + 5, Fix = 3 };
    static int byName, byInjected, byId, plain;
    struct In {
        static const int J = sizeof(T) * 3;
        static int k, injected, id, dep, fix, own, sized, plain;
        struct Deep { static int k, j; };
    };
};
template <class T, int N> int Ring<T, N>::byName = K;
template <class T, int N> int Ring<T, N>::byInjected = Ring::K;
template <class T, int N> int Ring<T, N>::byId = Ring<T, N>::K;
template <class T, int N> int Ring<T, N>::plain = Plain::P + Plain::Q;
template <class T, int N> int Ring<T, N>::In::k = K;
template <class T, int N> int Ring<T, N>::In::injected = Ring::K + Ring::Dep;
template <class T, int N> int Ring<T, N>::In::id = Ring<T, N>::K;
template <class T, int N> int Ring<T, N>::In::dep = Dep;
template <class T, int N> int Ring<T, N>::In::fix = Fix;
template <class T, int N> int Ring<T, N>::In::own = J + In::J;
template <class T, int N> int Ring<T, N>::In::sized = sizeof(In) + sizeof(T);
template <class T, int N> int Ring<T, N>::In::plain = Plain::P;
template <class T, int N> int Ring<T, N>::In::Deep::k = K;
template <class T, int N> int Ring<T, N>::In::Deep::j = J;
template <class T, int N> void show() {
    typedef Ring<T, N> R; typedef typename R::In I; typedef typename I::Deep D;
    printf("%d %d %d %d | %d %d %d %d %d %d %d %d | %d %d\n", R::byName, R::byInjected, R::byId, R::plain,
           I::k, I::injected, I::id, I::dep, I::fix, I::own, I::sized, I::plain, D::k, D::j);
}
int main() { show<int, 3>(); show<char, 7>(); return 0; }
