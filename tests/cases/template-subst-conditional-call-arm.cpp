// `?:` with an arm that calls a function template, its own or another, or is a string beside a string of another length.
extern "C" int printf(const char *, ...);
template <class T> T factorial(T n) { return n <= 1 ? 1 : n * factorial<T>(n - 1); }
template <class T> T depth(T n) { return n <= 0 ? 0 : 1 + depth(n - 1); }
template <class T> T next(T n) { return n + 1; }
template <class T> T clamp(T n, T low) { return n < low ? next(low) : n > 10 ? next<T>(n) - next(low) : n; }
template <class T> int joined(const T *p, int n) {
    int written = 0;
    for (T i = 0; i < n; i++) written += printf(i == 0 ? "%d" : ", %d", p[i]);
    return written;
}
template <class T> struct Walk {
    T at;
    T down(T n) { return n == 0 ? at : down(n - 1); }
    T both(T n) { return n > 1 ? depth(n) + down(n) : next(at); }
};
int main() {
    const int a[3] = { 4, 5, 6 };
    const int w = joined(a, 3);
    Walk<int> k = { 7 };
    printf(" %d\n%d %ld %d\n", w, factorial(5), factorial(6L), depth(4));
    printf("%d %d %d %d %d %d\n", clamp(1, 3), clamp(5, 3), clamp(20, 3), k.down(3), k.both(4), k.both(1));
}
