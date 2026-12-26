// A local array of a class nothing builds, or of a class template over the parameter.
extern "C" int printf(const char *, ...);
struct Flat { int v; short w; };
template <class T> struct Pair { T a, b; };
template <class T> T last(const T &c) {
    T t[3];
    for (int i = 0; i < 3; i++) t[i] = c;
    t[2].v++;
    return t[2];
}
template <class T> int pairs(const T &c) {
    Pair<T> p[2], q[2][2];
    p[1].a = c, p[0].b = p[1].a, q[1][0].b = p[0].b;
    Pair<T> *at = p;
    at[1].b = q[1][0].b;
    return p[1].b.v * 10 + (p + 1)->a.w;
}
int main() {
    Flat f = { 7, 8 };
    printf("%d %d\n", last(f).v, pairs(f));
    return 0;
}
