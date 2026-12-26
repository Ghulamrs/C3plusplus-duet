// A local of a class over the parameters that no constructor runs for: a union, one whose bases hold data, and one with
// such a union in it.
extern "C" int printf(const char *, ...);

template <class T> struct Flat { T f; };
struct Other { short o; };
template <class T> struct Mid : Flat<T> { T m; };
template <class T> struct Top : Mid<T>, Other { T t[2]; };
template <class T> union Either { T t; unsigned char bytes[sizeof(long long)]; };
template <class T> struct Tagged { int tag; Either<T> value; };

template <class T> int based(T k) {
    Top<T> top;
    top.m = k;
    top.t[1] = k + 1;
    top.f = k + 2;
    top.o = 5;
    return (int)(top.m * 100 + top.t[1] * 10 + top.f + top.o);
}
template <class T> int either(T k) {
    union Own { T t; long long wide; };
    Own own;
    own.wide = 0;
    own.t = k;
    Either<T> e;
    e.t = own.t;
    Tagged<T> g;
    g.tag = 3;
    g.value.t = e.t;
    return (int)(g.value.t + g.tag + sizeof(Own));
}

int main() {
    printf("%d %d\n", based(1), based((short)2));
    printf("%d %d\n", either(4), either((short)5));
    return 0;
}
