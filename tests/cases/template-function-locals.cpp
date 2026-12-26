// A function template's own local class of data members, and its lambdas with a value of the parameter captured: each
// instance has its own ([class.local], [expr.prim.lambda]/3), made with the body the read gives it.
extern "C" int printf(const char *, ...);

template <class T> int pair(T v) {
    struct Pair { int first, second; };
    Pair p = { 1, 2 }, *q = &p;
    p.first += static_cast<int>(v);
    return q->first * 10 + q->second;
}

template <class T> T twice(T v) {
    auto add = [v](T w) -> T { return v + w; };
    return add(v);
}

template <int N> int offset(int v) {
    auto add = [v](int w) { return v + w; };
    return add(N);
}

int main() {
    printf("%d %d %d\n", pair(3), pair('\1'), pair(4L));
    printf("%d %g\n", twice(21), twice(1.25));
    printf("%d %d\n", offset<5>(1), offset<7>(2));
    return 0;
}
