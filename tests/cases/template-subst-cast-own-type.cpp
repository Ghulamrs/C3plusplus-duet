// A cast of a scalar or a pointer to the type the binding gives its operand already: `T(c)`, `(const T)c`,
// `static_cast<T *>(p)`, the value promoted, bound, compared and passed on.
extern "C" int printf(const char *, ...);

enum Color { Red, Green = 5 };
int kind(char) { return 1; }
int kind(short) { return 2; }
int kind(int) { return 3; }
int kind(float) { return 4; }
int kind(Color) { return 5; }

template <class T> int values(T c) {
    const T &held = T(c);
    T made[2] = { T(c), (const T)c };
    int sum = (int)(T(c) + static_cast<T>(c)) + (int)held + (int)made[1];
    sum += static_cast<unsigned short>(c) + static_cast<const int>(c) + static_cast<const long>(c);
    if (T(c) == made[0]) sum += 100;
    return sum + 1000 * kind(T(c)) + (T(c) ? 7 : 8);
}
template <class T> int pointers(T *p) {
    T *q = (T *)p;
    const T *r = static_cast<const T *>(p);
    *reinterpret_cast<T *>(q) = T(4);
    return (int)*r + (int)((T *)p)[0] + (static_cast<T *>(q) == p);
}

int main() {
    char c = 0;
    float f = 0;
    printf("%d %d %d\n", values('a'), values((short)3), values(2));
    printf("%d %d\n", values(1.5f), values(Green));
    printf("%d %d\n", pointers(&c), pointers(&f));
    return 0;
}
