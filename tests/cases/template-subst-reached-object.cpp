// A member function of a class over the parameters, its object reached by a pointer or in an array of them.
extern "C" int printf(const char *, ...);
template <class T> struct Cell {
    T v;
    T get() const { return v; }
    void set(const T &x) { v = x; }
    Cell &add(T x) { v += x; return *this; }
    T twice() const { return v + v; }
};
template <class T> T through(Cell<T> *p, const Cell<T> *q) {
    p->set(4);
    (*p).add(1).add(2);
    p[1].set(p->get());
    p[1].add(q->get());
    return p->twice() + (*q).get() + p[1].twice() + q[1].get();
}
template <class T> T inArray(T k) {
    Cell<T> b[3], *e = b + 3;
    T sum = 0;
    for (int i = 0; i < 3; i++) b[i].set(k + i);
    for (Cell<T> *p = b; p != e; ++p) sum += p->get();
    return sum + b[2].get();
}
int main() {
    Cell<int> a[2] = { { 1 }, { 1 } };
    Cell<double> d[2] = { { 1 }, { 1 } };
    printf("%d %g %d %g\n", through(a, a), through(d, d), inArray(5), inArray(1.5));
    return 0;
}
