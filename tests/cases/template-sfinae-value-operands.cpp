// R6: a signature's value over the parameters, folded under the deduced binding: `sizeof` of an expression, `~` under a mask and
// a cast of a literal ([temp.deduct]/8: false, and the overload beside it is called).
extern "C" int printf(const char *, ...);

template <bool B, class T = void> struct enable_if {};
template <class T> struct enable_if<true, T> { typedef T type; };

template <class T> typename enable_if<sizeof(T(1)) == 4, int>::type made(T) { return 1; }
int made(...) { return 2; }
template <class T> typename enable_if<(~sizeof(T) & 1) == 1, int>::type even(T) { return 3; }
int even(...) { return 4; }
template <class T> typename enable_if<sizeof(T) == (int)4.0, int>::type four(T) { return 5; }
int four(...) { return 6; }

int main() {
    char c = 'c';
    int i = 1;
    double d = 2;
    const int md = made(d), mc = made(c), mi = made(i);
    const int ec = even(c), ed = even(d), ei = even(i);
    const int fd = four(d), fc = four(c), fi = four(i);
    printf("%d %d %d\n%d %d %d\n%d %d %d\n", md, mc, mi, ed, ec, ei, fd, fc, fi);
    return 0;
}
