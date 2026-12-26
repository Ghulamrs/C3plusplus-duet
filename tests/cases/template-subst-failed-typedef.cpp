// A held member body whose read stops inside a typedef leaves the next body's first statement as it is written.
extern "C" int printf(const char *, ...);

template <class T> struct Box {
    enum { N = sizeof(T) * 2 };
    int bytes() const { typedef char Raw[N]; return (int)sizeof(Raw); }
    int same(int k) const { return k; }
    int inner() const { { typedef short Pair[N]; } return N; }
    int next(int k) const { return k + 1; }
};

int main() {
    Box<char> a;
    Box<double> b;
    printf("%d %d %d %d\n", a.bytes(), a.same(7), a.inner(), a.next(7));
    printf("%d %d %d %d\n", b.bytes(), b.same(8), b.inner(), b.next(8));
    return 0;
}
