// R6: a pointer difference inside a conditional's arm, typed under the binding ([expr.add]/5), so the body is made from its read.
#include <cstdio>

template <class T> struct Span {
    T *first_;
    T *last_;
    long length(bool c) const { return c ? last_ - first_ : 0; }
    unsigned count(bool c) const { return c ? static_cast<unsigned>(last_ - first_) : 0u; }
    long from(bool c, const T *q) const { return c ? q - first_ : last_ - q; }
};

int main() {
    int a[5] = { 1, 2, 3, 4, 5 };
    double d[3] = { 1.5, 2.5, 3.5 };
    Span<int> si = { a, a + 5 };
    Span<double> sd = { d, d + 3 };
    std::printf("%ld %ld %u %u\n", si.length(true), sd.length(false), si.count(true), sd.count(true));
    std::printf("%ld %ld %ld %ld\n", si.from(true, a + 2), si.from(false, a + 2), sd.from(true, d + 1), sd.from(false, d));
    return 0;
}
