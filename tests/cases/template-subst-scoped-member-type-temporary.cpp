// `typename Tag<It>::type(t)`: a member type named through a scope the binding makes, built as a
// temporary by its constructor - made from the read, the replay's slot for it in the read's frame.
#include <cstdio>

template <class T> struct Tag {
    struct type { int k; type() : k(1) {} type(int x) : k(x) {} type(int x, int y) : k(x + y) {} };
    typedef type alias;
    struct held { T v; held(const T &x) : v(x) {} ~held() { std::printf("~held\n"); } };
};

template <class It> int kOf(It t) { return typename Tag<It>::type(t).k; }
template <class It> int kTwo(It t) { return typename Tag<It>::type(t, 2).k; }
template <class It> int kParen(It) { return (typename Tag<It>::type()).k; }
template <class It> int kAlias(It t) { return typename Tag<It>::alias(t).k; }
template <class It> int kLocal(It t) { typename Tag<It>::type x = typename Tag<It>::type(t); return x.k; }
template <class It> It kHeld(It t) { return typename Tag<It>::held(t).v; }

template <class T> struct Box {
    int one(T t) const { return typename Tag<T>::type(t).k; }
    template <class X> int other(X x) const { return typename Tag<X>::type(x).k + typename Tag<T>::type().k; }
};

int main() {
    std::printf("%d %d %d %d %d\n", kOf(9), kTwo(3), kParen(0), kAlias(5), kLocal(4));
    std::printf("%d %ld\n", kOf(7L), kHeld(6L));
    Box<int> b;
    std::printf("%d %d\n", b.one(2), b.other(7L));
    return 0;
}
