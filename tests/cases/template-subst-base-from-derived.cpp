// A base at a nonzero offset as a parameter's type, and cast down to the class a parameter is bound to.
extern "C" int printf(const char *, ...);
struct Link { Link *next; };
struct Head { int id; };
template <class T> struct Node : Head, Link { T value; };
template <class N> int idOf(const Link *l) { const N *n = static_cast<const N *>(l); return n->id; }
template <class N, class T> T sum(Link *l, T t) {
    for (Link *at = l; at; at = at->next) { N *n = static_cast<N *>(at); t += n->value; }
    return t;
}
int main() {
    Node<int> a, b;
    a.id = 7, a.value = 3, a.next = &b;
    b.id = 8, b.value = 4, b.next = 0;
    printf("%d %d %d", idOf<Node<int> >(&a), idOf<Node<int> >(a.next), sum<Node<int> >(&a, 10));
    Node<double> c;
    c.id = 9, c.value = 2.5, c.next = 0;
    printf(" %d %g\n", idOf<Node<double> >(&c), sum<Node<double> >(&c, 0.5));
    return 0;
}
