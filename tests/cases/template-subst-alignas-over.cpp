// `alignas(T)` on a class template's data member, alone and beside `alignas(N)`: laid at T's alignment for each binding.
extern "C" int printf(const char *, ...);
struct Wide { long long a; char b; };
struct Row { short s[3]; };
template <class T> struct Slot { char tag; alignas(T) unsigned char buf[sizeof(T)]; char after; };
template <class T> struct Beside { char tag; alignas(4) alignas(T) char buf[5]; alignas(T) T a, b; char c; };
template <class T> struct Inner { struct Cell { alignas(T *) char p[2]; char q; }; char c; Cell cell; };
template <class T> struct Off { char c; Slot<T> s; char d; };
template <class T> int at(const T &t, const void *m) { return (int)((const char *)m - (const char *)&t); }
template <class T> void show() {
    Slot<T> s;
    Beside<T> b;
    Inner<T> i;
    Off<T> o;
    printf("%d %d %d; ", at(s, s.buf), at(s, &s.after), (int)sizeof s);
    printf("%d %d %d %d %d; ", at(b, b.buf), at(b, &b.a), at(b, &b.b), at(b, &b.c), (int)sizeof b);
    printf("%d %d %d; ", at(i, i.cell.p), (int)sizeof i, (int)alignof(typename Inner<T>::Cell));
    printf("%d %d %d\n", at(o, o.s.buf), at(o, &o.d), (int)sizeof o);
}
int main() {
    show<char>();
    show<int>();
    show<double>();
    show<Wide>();
    show<Row>();
    show<Row *>();
}
