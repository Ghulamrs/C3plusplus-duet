// Local classes with member functions of their own, in a function template, a member and an out-of-line member.
extern "C" int printf(const char *, ...);
template <class T> int g(T t) {
    struct L { int n; int twice() const { return n * 2; } void set(int v) { n = v; } int both() { set(n + 1); return twice() + this->n; } };
    L l = { 5 }; l.set(6);
    return l.twice() + static_cast<int>(t) + l.both();
}
template <class T> struct Held {
    T own;
    static const int K = 3;
    int run(T v) {
        struct Local { int k; T get(T w) { return w + k; } long wide(long a, T b) const { return a * k + b; } };
        Local l; l.k = 4;
        return static_cast<int>(l.get(v) + l.wide(2, v)) + own;
    }
    int out(T v);
};
template <class T> int Held<T>::out(T v) {
    struct Local { int k; int size(T *p) { return sizeof(*p) + k; } };
    Local l = { K };
    return l.size(&v);
}
int main() {
    Held<int> h = { 1 }; Held<char> c = { 2 };
    printf("%d %d %d %d %d %d\n", g(1), g('\2'), h.run(5), c.run('\3'), h.out(1), c.out('a'));
    return 0;
}
