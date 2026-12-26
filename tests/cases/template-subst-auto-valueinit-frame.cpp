// `auto t = T();` of a class its default constructor builds: the reading the type is deduced
// over lays the replay a temporary too, and the read's frame holds it ahead of the declarator's.
#include <cstdio>

struct Count { int n; Count() : n(7) {} };
struct Wide { long a[3]; int n; Wide() : n(2) { a[0] = a[1] = a[2] = 5; } };

template <class T> int fresh(int add) { auto t = T(); return t.n + add; }
template <class T> int held(int add) { const auto t = T(); int k = add; return t.n + k; }

template <class T> struct Box {
    int own(int add) const { auto t = T(); int k = add * 2; return t.n + k; }
    template <class X> long other(X) const { auto x = X(); auto t = T(); return x.n + t.n; }
};

int main() {
    Box<Count> b; Box<Wide> w;
    std::printf("%d %d %d %d\n", fresh<Count>(1), fresh<Wide>(1), held<Count>(2), held<Wide>(2));
    std::printf("%d %d %ld %ld\n", b.own(1), w.own(1), b.other(Wide()), w.other(Count()));
    return 0;
}
