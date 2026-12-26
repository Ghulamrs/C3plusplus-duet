// A named cast to a reference over the parameters: down to a derived class, up to a base, off a const, and to another type.
extern "C" int printf(const char *, ...);
struct Link { Link *next; int rank; };
template <class T> struct Node : Link { T v; };
template <class T> struct Two : Node<T> { T tag; };
template <class T> struct Lone : Link { T v; };
template <class T> struct Lones { static T at(Link &l) { return static_cast<Lone<T> &>(l).v; } };
template <class T> struct List {
    Link *head;
    static T &at(Link &l) { return static_cast<Node<T> &>(l).v; }
    static const T &at(const Link &l) { return static_cast<const Node<T> &>(l).v; }
    T &first() { return static_cast<Node<T> &>(*head).v; }
    int rank(Node<T> &n) const { return static_cast<Link &>(n).rank; }
};
template <class T> T sum(const T *p, int n) {
    T total = 0;
    for (int i = 0; i < n; i++) const_cast<T &>(p[i]) += 1, total += p[i];
    return total + const_cast<const T &>(*p);
}
template <class T> int across(Two<T> &t) {
    Node<T> &n = static_cast<Node<T> &>(t);
    Two<T> &back = static_cast<Two<T> &>(n);
    return back.tag * 100 + n.v * 10 + static_cast<const Link &>(back).rank;
}
template <class T> unsigned bits(T v) { return reinterpret_cast<unsigned &>(v); }
int main() {
    Node<int> a;
    a.v = 4, a.rank = 9;
    List<int> l = { &a };
    List<int>::at(a) += 1;
    l.first() += 2;
    const Link &c = a;
    int xs[3] = { 1, 2, 3 };
    Two<int> t;
    t.tag = 6, t.v = 5, t.rank = 3;
    Lone<int> lone;
    lone.v = 8;
    printf("%d %d %d %d %d %d %x\n", Lones<int>::at(lone), List<int>::at(c), l.first(), l.rank(a), sum(xs, 3), across(t), bits(1.0f));
    return 0;
}
