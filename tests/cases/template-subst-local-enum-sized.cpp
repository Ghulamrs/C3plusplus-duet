// A function template's local enumerations whose values are over a type parameter alone, and those that count on from them.
extern "C" int printf(const char *, ...);
template <class T> int sized(T k) { enum { A = 3, B = sizeof(T), C, D = B * 2 + 1 }; return A * 1000 + B * 100 + C * 10 + D + (int)k; }
template <class T> int bound(T k) {
    enum { Room = sizeof(T) + 2 };
    char text[Room] = { 0 };
    text[Room - 1] = 'x';
    return (int)sizeof(text) * 10 + (text[Room - 1] == 'x') + (k == Room);
}
template <class T, int N> int both(T k) { enum { A = N, B = N * (int)sizeof(T), C }; return A + B + C + (int)k; }

int main() {
    printf("%d %d %d\n", sized('a'), sized((short)1), sized(2));
    printf("%d %d\n", bound('b'), bound(6));
    printf("%d %d\n", both<int, 3>(1), both<char, 5>(1));
    return 0;
}
