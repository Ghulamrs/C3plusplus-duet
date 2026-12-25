// A temporary of a class the template does not name, built from a value of a parameter's type.
extern "C" int printf(const char *, ...);
struct Box {
    int n;
    char how;
    Box(int k) : n(k), how('i') {}
    Box(double k) : n((int)(k * 10)), how('d') {}
    Box(const Box &b) : n(b.n), how(b.how) {}
    Box(int k, int more) : n(k + more), how('s') {}
    ~Box() { n = -1; }
    int get() const { return n; }
};
struct Pod { int a; Pod(int k) : a(k) {} };
int taken(Box b) { return b.n; }
int seen(const Box &b, const Pod &p) { return b.n * 100 + p.a; }
template <class T> Box make(T k) { return Box(k); }
template <class T> int local(T k) {
    Box b = Box(k + 1);
    const Pod &p = Pod((int)k * 2), q = Pod(k);
    return b.n + p.a + q.a + Box(2, k).get();
}
template <class T> struct Uses {
    Box kept;
    Uses(T k) : kept(k) {}
    int pass(T k) const { int sum = taken(Box(k)); sum += seen(Box(k), Pod(k)); return sum + kept.n; }
};
int main() {
    printf("%d\n", make(3).n);
    printf("%d\n", make(2.5).n);
    printf("%d\n", local(4));
    printf("%d\n", local((short)5));
    Uses<int> u(6);
    Uses<double> d(1.5);
    printf("%d\n", u.pass(7));
    printf("%d\n", d.pass(0.5));
    return 0;
}
