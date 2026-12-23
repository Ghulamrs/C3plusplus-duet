extern "C" int printf(const char *, ...);
struct D { int v; D(int x) : v(x) { printf("D(%d)\n", x); } ~D() { printf("~D %d\n", v); } };
int next(int n) { static int c = 0; return c += n; }
template <class T> struct Box { struct In { static D inner; static int count; static T sum; int k; }; static int own; };
template <class T> D Box<T>::In::inner(8);
template <class T> int Box<T>::own = next(2);
template <class T> int Box<T>::In::count = next(4) + sizeof(T);
template <class T> T Box<T>::In::sum = next(1);
int main() {
    typedef Box<char>::In I;
    printf("%d %d %d %d\n", I::inner.v, Box<char>::own > 0, I::count > 4, I::sum > 0);
    return 0;
}
