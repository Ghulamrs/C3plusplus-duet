#include <cstdio>
template <class U> struct Pair {
    U a;
    int b;
};
template <class U> Pair<U> paired(const U &a, int n) {
    Pair<U> p = { a, n };
    return p;
}
template <class T> int second(T n) { return paired(3, 4).b + static_cast<int>(n); }
template <class T> T first(T n) { return static_cast<T>(paired(2.5, 1).a * 2) + n; }
int main() {
    printf("%d %d\n", second(1), second('\2'));
    printf("%d %ld\n", first(1), first(5L));
    return 0;
}
