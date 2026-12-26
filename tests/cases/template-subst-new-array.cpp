// new T[n] and delete[] of a class: by its default constructor and destructor, one alone, or neither.
extern "C" int printf(const char *, ...);
int live;
struct Told { int v; Told() : v(5) { live++; } ~Told() { live--; } };
struct Built { int v; Built() : v(6) {} };
struct Flat { int v; short w; };
template <class T> struct Box { T v; Box() : v() {} };
template <class T> struct Pair { T a, b; };
template <class T> struct Array {
    T *p;
    int n, cap;
    Array() : p(0), n(0), cap(0) {}
    ~Array() { delete[] p; }
    void grow() {
        T *q = new T[cap = cap * 2 + 1];
        for (int i = 0; i < n; i++) q[i] = p[i];
        delete[] p;
        p = q;
    }
    void push(const T &a) { if (n == cap) grow(); p[n++] = a; }
};
template <class T> int held(int n) {
    Box<T> *b = new Box<T>[n];
    Pair<T> *q = new Pair<T>[2];
    int k = b[n - 1].v.v;
    delete[] q;
    delete[] b;
    return k;
}
int main() {
    Array<int> a;
    a.push(4), a.push(5), a.push(6);
    Array<Built> b;
    b.push(Built()), b.push(Built());
    Flat f = { 7, 8 };
    Array<Flat> c;
    c.push(f), c.push(f);
    {
        Array<Told> t;
        t.push(Told()), t.push(Told()), t.push(Told());
        printf("%d %d ", live, t.p[2].v);
    }
    printf("%d %d %d %d ", live, a.p[2], b.p[1].v, c.p[1].w);
    printf("%d %d %d\n", held<Told>(3), held<Built>(2), live);
    return 0;
}
