#include <cstdio>
struct Pair {
    int a, b;
};
struct Whole {
    int a, b;
    Whole(int k) : a(k), b(k + 1) {}
    Whole(const Whole &o) : a(o.a), b(o.b) {}
};
struct Holder {
    Pair p;
    int n;
    Holder(const Pair &q) : p(q), n(1) {}
};
template <class T> Pair make(T k) {
    Pair p;
    p.a = static_cast<int>(k);
    p.b = p.a * 2;
    return p;
}
template <class T> Whole whole(T k) { return Whole(static_cast<int>(k)); }
int taken(Pair p) { return p.a * 10 + p.b; }
template <class T> T copied(T k) {
    Pair p = Pair(make<T>(k));
    Whole w = Whole(whole<T>(k));
    return p.b + w.b + Pair(make<T>(k)).a + taken(Pair(make<T>(1)));
}
template <class T> Pair returned(T k) { return Pair(make<T>(k)); }
template <class T> T either(T k) {
    const Pair x = make<T>(7);
    Pair p = k > 2 ? make<T>(3) : make<T>(5);
    Pair q = k > 2 ? x : make<T>(k);
    p = k > 4 ? q : Pair(make<T>(9));
    return p.a * 100 + q.b;
}
template <class T> T held(T k) {
    Holder h(make<T>(k));
    return h.p.b + h.n;
}
int main() {
    printf("%d %ld\n", copied(3), copied(4L));
    printf("%d %d\n", returned(3).b, returned('a').a);
    printf("%d %d %ld\n", either(1), either(3), either(6L));
    printf("%d %ld\n", held(4), held(5L));
    return 0;
}
