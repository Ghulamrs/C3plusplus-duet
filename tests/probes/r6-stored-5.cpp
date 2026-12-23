extern "C" int printf(const char *, ...);
struct P { int a; double b; };
struct Q { int k; Q() : k(5) {} };
template <class T> struct Tm { static T st; static P pod; };
template <class T> T Tm<T>::st = T();
template <class T> P Tm<T>::pod = P();
int main() {
    Tm<P>::st.a = 3;
    printf("%d %.1f %d %d %d\n", Tm<P>::st.a, Tm<P>::st.b, Tm<int>::st, Tm<Q>::st.k, Tm<P>::pod.a);
    return 0;
}
