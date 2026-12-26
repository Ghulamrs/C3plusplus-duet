// A class template with anonymous unions and structs over ordinary types, their members named as the class's own.
extern "C" int printf(const char *, ...);
template <class T> struct Held {
    T first;
    union { int whole; unsigned char bytes[4]; };
    T last;
    Held(T f, int w) : first(f), last(f + 1) { whole = w; }
    void swapEnds() { unsigned char b = bytes[0]; bytes[0] = bytes[3]; bytes[3] = b; }
    int sum() const { return (int)first + whole + (int)last; }
};
template <class T> union Either {
    T value;
    union { char c; short s; };
};

int main() {
    Held<long long> h(1, 0x01020304);
    Held<char> c(2, 7), d = c;
    h.swapEnds();
    d.swapEnds();
    d.whole++;
    printf("%d %d %d\n", h.sum(), h.bytes[1] + h.bytes[2], (int)sizeof(h));
    printf("%d %d %d\n", c.sum(), d.sum(), (int)sizeof(c));
    Either<int> e;
    e.value = 0;
    e.s = 300;
    printf("%d %d\n", e.s, (int)sizeof(e));
    return 0;
}
