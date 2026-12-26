// A data member of an object a cast or a call gives, reached after the calls are chosen.
extern "C" int printf(const char *, ...);
void say(double v) { printf("%g ", v); }
struct Link { Link *next; };
template <class T> struct Item { T v; int tag[2]; };
template <class T> struct Cell : Link { Item<T> value; Cell *mine() { return this; } };
template <class N> int tagOf(Link *l) { return static_cast<N *>(l)->value.tag[1]; }
template <class T> T valueOf(Link *l) { return static_cast<Cell<T> *>(l)->value.v; }
template <class C> int through(C &c) { return c.mine()->value.tag[0] + 1; }
template <class C> void mark(Link *l, int k) { static_cast<C *>(l)->value.tag[1] = k; }
int main() {
    Cell<int> i;
    i.next = 0, i.value.v = 3, i.value.tag[0] = 4;
    mark<Cell<int> >(&i, 9);
    say(tagOf<Cell<int> >(&i)), say(valueOf<int>(&i)), say(through(i));
    Cell<double> d;
    d.next = 0, d.value.v = 2.5, d.value.tag[0] = 6;
    mark<Cell<double> >(&d, 1);
    say(tagOf<Cell<double> >(&d)), say(valueOf<double>(&d)), say(through(d));
    printf("\n");
    return 0;
}
