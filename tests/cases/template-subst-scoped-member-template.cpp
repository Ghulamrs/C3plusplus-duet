// [temp.deduct.call]: a static member template called through a scope the binding makes, `Box<T>::size(t)`, is deduced at each
// call: with size<char> made already, the made body called that one for an int too.
extern "C" int printf(const char *, ...);
template <class T> struct Box {
    template <class U> static int size(U) { return static_cast<int>(sizeof(U) * 100 + sizeof(T)); }
    int through(const T &t) const { return Box<T>::size('c') + Box<T>::size(t); }
};
template <class T> struct Derived : Box<T> { int based(const T &t) const { return Box<T>::size('c') + Box<T>::size(t); } };
template <class T> int again(const T &t) { return Box<T>::size(t); }
template <class T> int both(const T &t) { return Derived<T>::size('c') * 1000 + Derived<T>::size(t); }
int main() {
    Box<int> b;
    Box<double> c;
    Derived<double> d;
    int first = b.size('c') + c.size('c') + Derived<short>::size('c');
    printf("%d %d %d\n", first, again(3), both(static_cast<short>(7)));
    printf("%d %d\n", b.through(1), d.based(2.5));
}
