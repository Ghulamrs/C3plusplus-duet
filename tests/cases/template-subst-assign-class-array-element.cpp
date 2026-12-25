// `m[i] = a;`, `out = m[i];` and `grid[r][c] = a;` in a class template's member: an element of the class's array of a
// class over the parameters assigned to or from a reference, a local or `*p` - by its bytes, or by its class's operator=.
#include <cstdio>
static int copies = 0;
struct Pt { int x, y; };
struct Op { int k; Op() : k(0) {} Op &operator=(const Op &o) { k = o.k + 100; copies++; return *this; } };
struct Big { long w[7]; };
template <class T, int N> struct Row {
    T m[N];
    T grid[2][N];
    int n;
    void set(int i, const T &a) { m[i] = a; }
    void first(const T &a) { m[0] = a; }
    void get(int i, T &out) const { out = m[i]; }
    void fill(const T &a) { for (int i = 0; i < N; i++) m[i] = a; }
    void cell(int r, int c, const T &a) { grid[r][c] = a; }
    void read(int r, int c, T &out) const { out = grid[r][c]; }
    void swap2(T &a) { T t = a; a = m[1]; m[1] = t; }
    void through(T *p, int i) { m[i] = *p; *p = m[0]; }
};
int main() {
    Row<Pt, 3> a; Pt p = { 3, 4 }, q = { 0, 0 };
    a.first(p); a.set(2, p); a.get(2, q); std::printf("%d %d %d\n", q.x, q.y, a.m[0].y);
    a.fill(q); a.cell(1, 2, p); a.read(1, 2, q); Pt s = { 8, 9 }; a.swap2(s); a.through(&s, 2); std::printf("%d %d %d %d %d\n", q.x, s.x, a.m[1].y, a.m[2].x, a.m[1].x);
    Row<Op, 2> b; Op o; o.k = 5; Op r;
    b.first(o); b.set(1, o); b.get(1, r); b.fill(r); b.cell(0, 1, o); b.read(0, 1, r); b.swap2(r); b.through(&r, 1);
    std::printf("%d %d %d %d %d\n", r.k, b.m[0].k, b.m[1].k, b.grid[0][1].k, copies);
    Row<Big, 4> g; Big big; for (int i = 0; i < 7; i++) big.w[i] = 10 * i; Big out;
    g.fill(big); big.w[6] = 61; g.set(3, big); g.get(3, out); g.cell(1, 3, out); g.read(1, 3, big); g.first(big); g.swap2(out);
    std::printf("%ld %ld %ld\n", out.w[6], g.m[0].w[5], g.m[1].w[4]);
    return 0;
}
