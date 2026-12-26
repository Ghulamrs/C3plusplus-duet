// <stdarg.h> in a template: `va_arg(ap, T)`, `T *` and a fixed type, added up, compared, under `?:` and a loop, from a
// list of its own and one it is handed.
#include <stdarg.h>
extern "C" int printf(const char *, ...);

template <class T> T from(va_list ap) { return va_arg(ap, T); }
template <class T> long total(int n, ...) {
    va_list ap, again;
    va_start(ap, n);
    va_copy(again, ap);
    long sum = 0;
    for (int i = 0; i < n; i++) sum += (long)va_arg(ap, T);
    va_end(ap);
    sum = sum * 10 + (long)from<T>(again);
    va_end(again);
    return sum;
}
template <class T> int picked(int n, ...) {
    va_list ap;
    va_start(ap, n);
    T high = n ? va_arg(ap, T) : T(1);
    if (va_arg(ap, T) > high) high = 0;
    high += *va_arg(ap, T *);
    const char *text = va_arg(ap, const char *);
    va_end(ap);
    return (int)high + text[0];
}
template <class T> struct Sum {
    T all;
    Sum() : all(0) {}
    void add(int n, ...) {
        va_list ap;
        va_start(ap, n);
        while (n-- > 0) all += va_arg(ap, T);
        va_end(ap);
    }
};

int main() {
    int i = 20;
    double d = 2.5;
    printf("%ld %ld %ld\n", total<int>(3, 1, 2, 3), total<double>(2, 1.5, 2.5), total<long long>(1, 9LL));
    printf("%d %d\n", picked<int>(1, 5, 4, &i, "a"), picked<double>(1, 5.0, 4.0, &d, "b"));
    Sum<long> s;
    s.add(3, 1L, 2L, 3L);
    printf("%ld\n", s.all);
    return 0;
}
