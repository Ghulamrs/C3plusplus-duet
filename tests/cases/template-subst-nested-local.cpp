// Locals of a class nested in a class template that names no parameter itself.
extern "C" int printf(const char *, ...);
template <class T> struct Tally {
    struct Count {
        int n;
        Count() : n(0) {}
        Count(const Count &o) : n(o.n + 100) {}
        ~Count() { printf("end %d\n", n); }
        void add(int k) { n += k; }
    };
    struct Pair { int a, b; };
    T v;
    int run(int k) const {
        Count one;
        one.add(k);
        Count two(one), three = two;
        Pair p = { 1, 2 }, q = p;
        three.add(q.a + p.b);
        return three.n + sizeof(v);
    }
};
int main() {
    Tally<int> t = { 1 };
    Tally<char> c = { 2 };
    int a = t.run(5);
    printf("%d %d\n", a, c.run(6));
    return 0;
}
