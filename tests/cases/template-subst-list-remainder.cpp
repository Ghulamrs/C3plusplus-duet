// Braced lists shorter than the local they fill, its type over the parameters: the rest is zeroed at the instance.
extern "C" int printf(const char *, ...);
struct A { int x; char c; };
template <class T> T two(int k) { T b[2] = {2}; return b[k]; }
template <class T> int many(T v) { T z[90] = {0}; T e[90] = {}; T few[90] = {v, 6}; T g[3][4] = {{1}, {2, 3}}; int s = 0; for (int i = 0; i < 90; i++) s += (int)(z[i] + e[i] + few[i]); return s + (int)(g[1][1] + g[0][2] + g[2][3]); }
template <class T> struct P { T a; T r[30]; int n; };
template <class T> int cls(T v) { P<T> p = {v}; P<T> q[2] = {{v, {v}}}; return (int)(p.a + p.r[29] + p.n + q[0].r[0] + q[0].r[1] + q[1].a + q[1].n); }
template <class T> int agg(T v) { A a[3] = {{(int)v}}; T *p[20] = {&v}; return a[0].x + a[0].c + a[2].x + (p[0] == &v) + (p[19] == 0); }
int main() { printf("%d %d %d\n", two<int>(1), two<char>(0), (int)two<double>(1)); printf("%d %d %d\n", many(3), many('a'), many(2.5)); printf("%d %d\n", cls(4), cls(1.5f)); printf("%d %d\n", agg(7), agg('a')); }
