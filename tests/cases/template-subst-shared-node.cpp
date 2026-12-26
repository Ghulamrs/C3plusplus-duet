// A data member `Node<T> *` where a function template names Node over a parameter of its own.
extern "C" int printf(const char *, ...);
template <class T> struct Node { T v; Node *next; };
template <class U> int length(const Node<U> *n) { int k = 0; for (const Node<U> *p = n; p; p = p->next) k++; return k; }
template <class T> struct List {
    Node<T> *head, *tail[2];
    const Node<T> *seen;
    List() : head(0), seen(0) { tail[0] = tail[1] = 0; }
    void push(Node<T> *n) { n->next = head; head = n; seen = n; tail[1] = tail[0]; tail[0] = n; }
};
template <class T> int sum(List<T> &l) { int k = 0; for (Node<T> *p = l.head; p; p = p->next) k += p->v; return k; }
int main() {
    List<int> a;
    List<char> b;
    Node<int> x = { 4, 0 }, y = { 5, 0 };
    Node<char> z = { 6, 0 };
    a.push(&x), a.push(&y), b.push(&z);
    printf("%d %d %d %d %d\n", length(a.head), sum(a), sum(b), a.seen->v, a.tail[1]->v);
    return 0;
}
