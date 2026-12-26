#include <cstdio>
struct Left { int a; };
struct Right { int b; };
struct Both : Left, Right { int c; };
Both both;
int word = 42;
template <class T> int fail(T k) {
    if (k == 1) throw (const Right *)&both;
    if (k == 2) throw (Both *)0;
    if (k == 3) throw (void *)&word;
    return 0;
}
template <class T> int caught(T k) {
    try { return fail(k); }
    catch (const Right *r) { return r == nullptr ? 10 : r->b; }
    catch (void *p) { return *(int *)p; }
}
template <class T> int steps(T n) {
    Right *r = (Right *)&both;
    Both *back = (Both *)r, *from = static_cast<Both *>(r);
    const T *none = (const T *)0, *null = (T *)nullptr, *zero = static_cast<T *>(0);
    char *at = (char *)n;
    const T *there = reinterpret_cast<const T *>(n + 8);
    return (back == &both) + (from == &both) * 2 + (none == null && null == zero) * 4 + (at != 0) * 8 + (there != none) * 16;
}
int main() {
    both.a = 1, both.b = 5, both.c = 9;
    printf("%d %d %d %d\n", caught<int>(1), caught<int>(2), caught<int>(3), caught<long>(4));
    printf("%d\n", steps<long long>(64));
    return 0;
}
