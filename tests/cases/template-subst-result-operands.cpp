// A scalar's operator over what a class's operator gives.
extern "C" int printf(const char *, ...);
template <class T> struct Ptr {
    T *at;
    T &operator*() const { return *at; }
    T *operator->() const { return at; }
    Ptr &operator++() { ++at; return *this; }
};
struct Pair { int a; double b; };
template <class T> struct Row { T cell[4]; T &operator[](int i) { return cell[i]; } const T &operator[](int i) const { return cell[i]; } };
template <class T> struct View {
    Row<T> *row;
    T at(int i) const { return (*row)[i] + (*row)[0]; }
    void put(int i, T v) { (*row)[i] = v; (*row)[0] = v; }
};
template <class P> int more(P p) { return *p + 1; }
template <class P, class T> bool below(const P *p, T v) { return *(*p) < v && !(*(*p) == v); }
template <class P> double part(P p) { return p->a * 2 + p->b; }
template <class P, class T> T total(P p, int n, T t) { for (; n > 0; --n, ++p) t += *p; return t; }
int main() {
    int a[4] = { 3, 5, 7, 9 };
    double d[2] = { 1.5, 2.25 };
    Pair two = { 4, 0.5 };
    Ptr<int> p = { a };
    Ptr<double> q = { d };
    Ptr<Pair> r = { &two };
    printf("%d %d %d %g", more(p), below(&p, 4), below(&q, 1.0), part(r));
    printf(" %d %g\n", total(p, 4, 0), total(q, 2, 0.0));
    Row<int> x = { { 1, 2, 3, 4 } };
    View<int> v = { &x };
    v.put(2, 10);
    printf("%d %d\n", v.at(2), v.at(3));
    return 0;
}
