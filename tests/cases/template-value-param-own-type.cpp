// R6: a non-type parameter of another parameter's type, `template <class T, T V>`: V is of the type bound to T
// ([temp.param]/5), in a member, a static one a constant asks for, and a function.
extern "C" int printf(const char *, ...);

template <class T, T V> struct Const {
    static constexpr T get() { return V; }
    T twice() const { return V + V; }
    T neg() const { return -V; }
    bool is(T x) const { return x == V; }
    int size() const { return sizeof(V); }
    long wide() const { return V; }
};

template <class T, T V> T mixed(T a) {
    return V + V * a + (V > a ? 1 : 2);
}

int main() {
    int bound[Const<int, 5>::get()];
    Const<unsigned char, 200> u;
    Const<bool, true> b;
    Const<long, -3> l;
    printf("%d %d\n", (int)sizeof bound, (int)Const<unsigned char, 44>::get());
    printf("%d %d %d %d %ld\n", u.twice(), u.neg(), u.is(200), u.size(), u.wide());
    printf("%d %d %ld %d\n", b.twice(), b.size(), l.neg(), l.is(-3));
    printf("%d %u %ld\n", (int)mixed<short, 7>(2), mixed<unsigned, 7u>(9), mixed<long, -7>(2));
    return 0;
}
