// Labels and gotos in templates: backward, forward out of blocks, a loop and a `try`, past objects over the parameters.
extern "C" int printf(const char *, ...);
struct Noted { int n; Noted(int k) : n(k) {} Noted(const Noted &o) : n(o.n) {} ~Noted() { printf("end %d\n", n); } };
int number(int v) { return v; }
int number(const Noted &v) { return v.n; }
template <class T> int backward(T v) {
    int turns = 0;
again:
    T kept(v);
    turns += number(kept);
    if (turns < 5) goto again;
    return turns;
}
template <class T> int forward(const T &v) {
    int n = 0;
    for (int i = 0; i < 4; i++) {
        T outer(v);
        for (;;) {
            T inner(v);
            if (++n == 3) goto out;
            if (n % 2) goto next;
            break;
        }
        n += 10;
    next:;
    }
    return -1;
out:
    return n;
}
template <class T> int handled(const T &v, int k) {
    int n = 0;
    try {
        T kept(v);
        if (k == 0) goto after;
        throw v;
    } catch (const T &x) {
        n = number(x);
        if (k == 1) goto after;
        n += 50;
    }
    n++;
after:
    return n;
}
template <class T> struct Scan {
    T v;
    int run() { int n = 0; retry: n += number(v); if (n > 9) goto done; goto retry; done: return n; }
};
int main() {
    const Noted a(2);
    int b3 = backward(3), ba = backward(a);
    printf("%d %d\n", b3, ba);
    printf("%d %d\n", forward(1), forward(a));
    for (int k = 0; k < 3; k++) printf("%d %d\n", handled(4, k), handled(a, k));
    Scan<int> s = { 4 };
    Scan<Noted> t = { a };
    printf("%d %d\n", s.run(), t.run());
    return 0;
}
