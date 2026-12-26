#include <cstdio>
template <class U> struct Width {
    U w;
    Width(U n) : w(n) {}
    ~Width() { w = 0; }
};
struct Entry {
    Width<short> name;
    int k;
};
int length(const Entry &e) { return e.name.w * 10 + e.k; }
template <class T> T measured(T n, short k) { return n + length(Entry{ k, 2 }); }
int main() {
    printf("%d %ld\n", measured(1, 4), measured(2L, 4));
    return 0;
}
