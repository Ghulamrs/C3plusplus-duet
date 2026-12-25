// `it++;` over a dependent `it`, bound to a class whose postfix operator returns the class by value: the replay lays a slot for
// the result, discarded or kept in a local, and the frame made from the read lays the same.
#include <cstdio>
struct Pt { int x; };
struct PIt {
    Pt *p;
    Pt &operator*() const { return *p; }
    PIt &operator++() { ++p; return *this; }
    PIt operator++(int) { PIt was = *this; ++p; return was; }
    PIt operator--(int) { PIt was = *this; --p; return was; }
};
template <class I> int drop(I &it) { it++; return 1; }
template <class I> int twice(I &it) { it++; it--; it++; return (*it).x; }
template <class I> int init(I &it) { I was = it++; return (*was).x + (*it).x; }
template <class I> int mixed(I &it) { ++it; it++; return (*it).x; }
int main() {
    Pt a[8] = { {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8} };
    PIt i = { a };
    int r1 = drop(i), r2 = twice(i), r3 = init(i), r4 = mixed(i);
    int k = 2;
    std::printf("%d %d %d %d %d\n", r1, r2, r3, r4, drop(k) + k);
    return 0;
}
