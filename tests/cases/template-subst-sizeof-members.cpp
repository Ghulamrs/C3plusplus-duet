// sizeof of a data member whose bound is over the parameters and of a conditional, typed under the binding.
extern "C" int printf(const char *, ...);
template <class T, int N> struct Buffer {
    T cell_[N + 1];
    T one_;
    short s_;
    int all() const { return static_cast<int>(sizeof cell_); }
    int count() const { return static_cast<int>(sizeof(cell_) / sizeof(T)); }
    int either(bool c) const { return static_cast<int>(sizeof(c ? one_ : 7) * 100 + sizeof(c ? s_ : one_) * 10 + sizeof(c ? one_ : 'c')); }
    int wide(bool c) const { return static_cast<int>(sizeof(c ? one_ : 7LL)); }
};
int main() {
    Buffer<char, 3> c;
    Buffer<short, 5> s;
    Buffer<double, 2> d;
    printf("%d %d %d %d\n", c.all(), c.count(), c.either(true), c.wide(true));
    printf("%d %d %d %d\n", s.all(), s.count(), s.either(true), s.wide(true));
    printf("%d %d %d %d\n", d.all(), d.count(), d.either(true), d.wide(true));
    return 0;
}
