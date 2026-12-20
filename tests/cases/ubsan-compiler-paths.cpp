// The four places 0dfddec4 took undefined behaviour out of, each reached by this program: a virtual base's negative
// offset in the Itanium type_info (Classes.cpp), an immediate of LLONG_MIN (Mir.cpp), a function with more than 64
// values at -O2 (OptEffects.cpp) and a call inlined for less code than it costs (Inliner.cpp).
#include <climits>
#include <cstdio>
#include <typeinfo>
struct A { int a = 1; };
struct B : virtual A { int b = 2; };
struct C : virtual A { int c = 3; };
struct D : B, C { int d = 4; };
static inline long long same(long long x) { return x; }
int edge(long long x) { return (x == LLONG_MIN) + (x > LLONG_MIN) + ((x & LLONG_MIN) != 0) + (same(x + LLONG_MIN) < 0) + ((x | LLONG_MIN) < 0); }
int many(int n) {
    int v[70];
    for (int i = 0; i < 70; i++) v[i] = n * i + (i ^ n);
    int s0 = v[0] + v[1], s1 = v[2] * v[3], s2 = v[4] - v[5], s3 = v[6] ^ v[7], s4 = v[8] | v[9], s5 = v[10] & v[11];
    int s6 = v[12] + v[13] * v[14], s7 = v[15] - v[16] + v[17], s8 = v[18] * v[19] - v[20], s9 = v[21] + v[22] + v[23];
    int t0 = s0 + s1 * s2, t1 = s3 - s4 + s5, t2 = s6 * s7 - s8, t3 = s9 + s0 - s1, t4 = s2 * s3 + s4, t5 = s5 - s6 * s7;
    int t6 = s8 + s9 * s0, t7 = s1 - s2 + s3, t8 = s4 * s5 - s6, t9 = s7 + s8 + s9;
    int u = t0 + t1 + t2 + t3 + t4 + t5 + t6 + t7 + t8 + t9;
    for (int i = 24; i < 70; i++) u += v[i] * (i & 3) - same(v[i] >> 1);
    return u;
}
int main() {
    D d;
    const std::type_info &t = typeid(d);
    std::printf("%d %d %d %d\n", t == typeid(D), d.a + d.b + d.c + d.d, edge(5), many(3) != 0);
    return 0;
}
