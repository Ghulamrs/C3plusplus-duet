// A constructor of a class template whose list leaves out an array of a class a constructor builds: the replay lays a
// counter for the loop over its elements, and the frame laid from the read has it where the binding makes the member one.
extern "C" int printf(const char *, ...);
static int built = 0;
struct C0 { int k; C0() : k(7) { built++; } };
template <class T, int N> struct Arr {
    T m[N];
    int n;
    Arr(int a) : n(a) { n += a; }
};
template <class T> struct Two {
    T a[2];
    T b[3][2];
    int n;
    Two(int x) { n = x; }
};
int main() {
    Arr<C0, 3> a(4); Arr<int, 4> e(5); Two<C0> t(1);
    printf("%d %d %d %d %d\n", a.m[2].k, a.n, e.n, t.b[2][1].k + t.n, built);
    return 0;
}
