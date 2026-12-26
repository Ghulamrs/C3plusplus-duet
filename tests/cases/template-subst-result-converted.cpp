// `return t.next(at);` in a class template, the call's class made the function's own by a converting constructor template.
extern "C" int printf(const char *, ...);
template <class V, class R> struct Cursor {
    V *at;
    int step;
    Cursor(V *p, int s) : at(p), step(s) {}
    template <class Q> Cursor(const Cursor<V, Q> &o) : at(o.at), step(o.step + 10) {}
    R operator*() const { return *at; }
};
template <class V> struct Table {
    typedef Cursor<V, V &> iterator;
    typedef Cursor<V, const V &> const_iterator;
    V cells[4];
    iterator next(const_iterator i) { return iterator(i.at + 1, i.step); }
};
template <class V> struct Set {
    typedef typename Table<V>::const_iterator iterator;
    Table<V> t;
    iterator next(iterator i) { return t.next(i); }
    iterator second() { iterator i(t.cells, 1); return t.next(i); }
};
template <class V> void run() {
    Set<V> s;
    for (int i = 0; i < 4; i++) s.t.cells[i] = V(i * 2);
    typename Set<V>::iterator a = s.second(), b = s.next(a);
    printf("%d %d %d %d\n", (int)*a, a.step, (int)*b, b.step);
}
int main() {
    run<int>();
    run<double>();
}
