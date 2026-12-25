// R6: a parameter whose type the binding does not carry - `typename enable_if<sizeof(T) >= 4, int>::type` - typed as the
// specialization declares it, in its `var`, its frame slot and each use of its name, so the body is made from its read.
#include <cstdio>

template <bool B, class T = void> struct enable_if {};
template <class T> struct enable_if<true, T> { typedef T type; };

template <class T> int scaled(T t, typename enable_if<sizeof(T) >= 4, int>::type k = 3) { return static_cast<int>(t) + k; }
template <class T> int small(T, typename enable_if<sizeof(T) == 1, T>::type c, const typename enable_if<true, T>::type &r) { return c + r; }
template <class T> int first(typename enable_if<sizeof(T) <= 8, T>::type x, T y) { T z = x; z += y; return static_cast<int>(z); }
template <class T> double three(T t, typename enable_if<true, double>::type d, typename enable_if<true, char>::type c) { return t + d + c; }
template <class T> int unused(T, typename enable_if<sizeof(T) == 4>::type * = 0) { return 6; }

int main() {
    char c = 2;
    signed char sc = 3;
    std::printf("%d %d\n", scaled(5), scaled(2.5, 7));
    std::printf("%d %d %d %d\n", small(c, c, c), small(sc, sc, sc), first<int>(3, 4), first<double>(1.5, 2.25));
    std::printf("%g %g %d %d\n", three(1, 2.5, 'a'), three(0.5, 1.0, 'b'), unused(1), unused(1.5f));
    return 0;
}
