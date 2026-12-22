extern "C" int printf(const char *, ...);
template <int N> struct Tag { enum { v = N }; };
template <class T> struct Box {
    static const int K = sizeof(T);
    enum { E = 3 };
    T t;
    struct In {
        T held;
        static const int J = sizeof(T) + 1;
        static int s;
        enum { Own = 6 };
        int k() const { return K; }
        int j() const { return J + Own + E; }
        int cased(int v) const { switch (v) { case K: return 1; default: return 2; } }
        int tagged() const { return Tag<K>::v; }
        int sized() const { return sizeof(T) + sizeof(In) + sizeof held + sizeof(Box); }
        int bump() { return s += K; }
        In *self() { return this; }
        const In &ref() const { return *this; }
        In copy() const { return *this; }
        void set(const In &o) { *this = o; }
        void take(Box &b) { b.t = held; b.put(held); }
        T conv() const { return static_cast<T>(K); }
        operator T() const { return held; }
    };

    void put(T v) { t = v; }


};
template <class T> int Box<T>::In::s = 1;
template <class T> void show(T v) {
    Box<T> b;
    typename Box<T>::In i;
    i.held = v;
    printf("%d %d %d%d %d %d %d", i.k(), i.j(), i.cased(sizeof(T)), i.cased(8 - sizeof(T)), i.tagged(), i.sized(), i.bump());
    printf(" %d %d %g", i.self() == &i, &i.ref() == &i, (double)i.copy().held);
    typename Box<T>::In k;
    k.set(i);
    k.take(b);
    T w = k;
    printf(" %g %g %g\n", (double)b.t, (double)k.conv(), (double)w);
}
int main() { show<char>(2); show<int>(9); show<short>(7); show<float>(1.5f); return 0; }
