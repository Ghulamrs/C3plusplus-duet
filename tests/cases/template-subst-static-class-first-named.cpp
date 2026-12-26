#include <cstdio>
int ended = 0;
template <class U> struct Sum {
    U a;
    Sum(int x, int y) : a(x + y) {}
    ~Sum() { ended++; }
};
template <class T> int once(T n) {
    static Sum<int> s(3, 4);
    return s.a + n;
}
template <class T> int first(T n, int k) {
    static Sum<long> s(k, k * 2);
    static const Sum<short> t(k, 1);
    return static_cast<int>(s.a) * 100 + t.a + n;
}
int main() {
    printf("%d %d\n", once(1), once(2));
    int a = first(1, 5);
    int b = first('\2', 9);
    int c = first(3, 7);
    printf("%d %d %d %d\n", a, b, c, ended);
    return 0;
}
