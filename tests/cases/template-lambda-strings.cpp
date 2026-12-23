// The strings of a made body and of the lambdas and local classes in it: one order, the text's.
extern "C" int printf(const char *, ...);
template <class T> struct Box {
    T v;
    T run(int n) {
        printf("before %d, ", n);
        auto in = [this](int k) -> int { printf("in %d, ", k + static_cast<int>(v)); return k; };
        const int got = in(n);
        printf("after\n");
        return v + got;
    }
};
template <class T> T both(T v) {
    struct Local { int n; void say() { printf("local %d, ", n); } };
    Local l = { 4 };
    printf("one, ");
    l.say();
    auto cap = [v](int n) -> int { printf("two %d, ", n + static_cast<int>(v)); return 1; };
    cap(2);
    printf("three\n");
    return v;
}
int main() {
    Box<int> a = { 1 };
    Box<long> b = { 2 };
    a.run(3);
    b.run(4);
    return both(5) + both(6L) == 11 ? 0 : 1;
}
