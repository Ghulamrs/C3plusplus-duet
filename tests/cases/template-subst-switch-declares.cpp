// A switch whose condition declares an object of the parameter's type, and case labels cast to it or to a type of their own.
extern "C" int printf(const char *, ...);
enum Color { Red, Green = 300, Blue };
int calls = 0;
template <class T> T next(T k) { calls++; return k; }
template <class T> int declared(T n) {
    switch (T k = next(n)) {
    case 1: return k * 10;
    case 2: { int twice = k * 2; return twice; }
    default: return k + 100;
    }
}
template <class T, int N> int labels(long long k) {
    switch (k) {
    case (T)4294967294LL: return 1;
    case (unsigned)-1: return 2;
    case (unsigned char)-2: return 3;
    case static_cast<T>(N + 7): return 4;
    case T(Blue) + 1: return 5;
    case (signed char)200: return 6;
    default: return 9;
    }
}
template <class T> struct Machine {
    T state;
    int step() {
        switch (T now = state++) {
        case T(0): return 5;
        case T(1): return now + 6;
        }
        return -1;
    }
};
int main() {
    printf("%d %d %d %d\n", declared(1), declared(2), declared('c'), declared(4L));
    const long long k[] = { -2, 4294967295LL, 254, 10, 302, -56, 65534, 11 };
    for (int i = 0; i < 8; i++) printf("%d %d  ", labels<int, 3>(k[i]), labels<unsigned short, 4>(k[i]));
    Machine<short> m = { 0 };
    const int a = m.step(), b = m.step(), c = m.step();
    printf("\n%d %d %d %d\n", a, b, c, calls);
}
