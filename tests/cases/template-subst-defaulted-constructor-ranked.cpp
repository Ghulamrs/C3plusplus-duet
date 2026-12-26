#include <cstdio>
struct Over {
    int w;
    long v;
    Over(int a, long b = 7) : w(1), v(a + b) {}
    Over(double a) : w(2), v(static_cast<long>(a)) {}
};
int seen(const Over &o) { return o.w * 100 + static_cast<int>(o.v); }
template <class T, class A> int heap(A a) {
    T *p = new T(a);
    int r = seen(*p);
    delete p;
    return r;
}
template <class T, class A> struct Holder {
    T m;
    Holder(A a) : m(a) {}
};
int main() {
    printf("%d %d\n", heap<Over>(3), heap<Over>(2.5));
    printf("%d %d\n", seen(Holder<Over, int>(4).m), seen(Holder<Over, float>(4).m));
    return 0;
}
