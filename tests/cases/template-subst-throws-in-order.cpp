#include <cstdio>
struct Plain { int g; };
struct Own {
    int k;
    Own(int n) : k(n) {}
    Own(const Own &o) : k(o.k) {}
};
Plain plain = { 7 };
Own own(3);
template <class T> int fail(T n) {
    if (n == 0) throw plain;
    if (n == 1) throw &plain;
    if (n == 2) throw &own;
    if (n == 3) throw own;
    if (n == 4) throw n;
    return n;
}
template <class T> int caught(T n) {
    try { return fail(n); }
    catch (T k) { return k + 40; }
    catch (...) { return -n; }
}
int main() {
    for (int i = 0; i < 6; i++) printf("%d ", caught<int>(i));
    printf("%d\n", caught<long>(4));
    return 0;
}
