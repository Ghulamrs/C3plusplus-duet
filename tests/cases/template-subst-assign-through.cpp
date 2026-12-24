// `*out = v` where a class's operator* gives the object itself, its class's operator= by value and by reference to const.
extern "C" int printf(const char *, ...);
struct Total {
    int *sum;
    Total &operator=(const int &k) { *sum = *sum * 10 + k; return *this; }
    Total &operator*() { return *this; }
    Total &operator++() { return *this; }
};
struct Count {
    double *all;
    Count &operator=(double k) { *all += k; return *this; }
    Count &operator*() { return *this; }
    Count &operator++() { return *this; }
};
template <class I, class O> O copy(I first, I last, O out) { for (; first != last; ++first, ++out) *out = *first; return out; }
int main() {
    const int k[3] = { 4, 5, 6 };
    int sum = 0;
    const Total t = { &sum };
    copy(k, k + 3, t);
    const double d[2] = { 1.5, 2.25 };
    double all = 1;
    const Count c = { &all };
    const Count last = copy(d, d + 2, c);
    printf("%d %g %d\n", sum, all, last.all == &all);
    return 0;
}
