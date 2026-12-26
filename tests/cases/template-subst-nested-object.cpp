// A local class left as it is over class members, and a member of a member of it named or assigned.
extern "C" int printf(const char *, ...);
struct Told { int v; Told(int a = 0) : v(a) {} Told &operator=(const Told &o) { v = o.v + 1; return *this; } };
struct Flat { int v; short w; };
template <class T> struct Link {
    struct In { T a; int b; };
    T v;
    Link *next;
    In in;
    T row[2];
};
template <class T> int chain(const T &c) {
    Link<T> k, m;
    k.v = c, k.in.a = c, k.next = &m, m.in.a = k.in.a, m.v = k.next->in.a;
    k.row[1] = m.in.a;
    m.in.a.v += 2;
    k.next->in.b = 4;
    T t = m.v;
    return k.in.a.v + m.in.a.v * 10 + (&k)->next->in.b * 100 + k.row[1].v * 1000 + t.v * 10000;
}
int main() {
    Flat f = { 7, 8 };
    printf("%d %d\n", chain(Told(3)), chain(f));
    return 0;
}
