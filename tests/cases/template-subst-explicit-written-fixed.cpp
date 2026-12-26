// A function template called in another with its arguments written out and nothing over the outer's parameters.
extern "C" int printf(const char *, ...);
template <class U> U same(U k) { return k; }
template <class U, class V> U cast(V k) { return U(k); }
template <class U> U three() { return U(3); }
template <class U> const U &shared(const U &k) { return k; }
namespace N { template <class U> int size(U) { return (int)sizeof(U); } }
template <class T> int free(T k) {
    int n = 3;
    long wide = same<long>(n) + same<char>('a');
    wide += cast<short>(n + 0.75) + cast<int, char>('b');
    return (int)(wide + three<long>() + three<char>() + shared<int>(n) + N::size<short>(1) + k);
}
template <class T> struct Holder {
    T v;
    int sum(int n) const { return same<int>(n) + N::size<char>(2) + v; }
};
int main() {
    Holder<int> h = { 5 };
    printf("%d %d %d\n", free(1), free('a'), h.sum(2));
}
