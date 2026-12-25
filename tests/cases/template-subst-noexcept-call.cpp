// [except.spec]/9: an exception leaving a noexcept template ends the program, also where the call that throws is chosen at the
// instantiation: here every caller has a handler, and none may see it.
#include <exception>
extern "C" int printf(const char *, ...);
extern "C" int fflush(void *);
extern "C" void _Exit(int);
void ended() { printf("terminated\n"); fflush(0); _Exit(0); }
int thrower(int x) { if (x > 2) throw x; return x; }
int quiet(int x) noexcept { return x; }
template <class T> int free1(T x) noexcept { return thrower(x) + quiet(x); }
template <class T> int free2(T x) noexcept { return quiet(x); }
template <class T> struct Holder {
    int may(T x) noexcept { return thrower(x); }
    int none(T x) noexcept { return quiet(x) + base(x); }
    int base(T x) noexcept { return free2(x); }
    int plain(T x) { return thrower(x); }
};
int main() {
    Holder<int> h;
    std::set_terminate(ended);
    printf("%d %d %d %d\n", free1(1), h.may(2), h.none(3), h.plain(1));
    try { h.plain(4); } catch (int e) { printf("caught %d\n", e); }
    fflush(0);
    try { free1(5); h.may(5); } catch (int) { printf("escaped\n"); }
    return 1;
}
