// A derived object passed where a base at a nonzero offset is asked for.
extern "C" int printf(const char *, ...);
struct Left { int l; };
struct Right { int r; };
struct Both : Left, Right { int b; };
int read(const Right &r) { return r.r; }
int through(Right *r) { return r == 0 ? -1 : r->r; }
void raise(Right &r, int k) { r.r += k; }
template <class T> int sum(T &t) { raise(t, 2); return read(t) * 10 + through(&t); }
template <class T> int point(T *t) { return through(t); }
template <class T> struct Holder {
    T held;
    int right() { raise(held, 1); return read(held) + through(&held); }
};
int main() {
    Both b;
    b.l = 1; b.r = 2; b.b = 3;
    printf("%d", sum(b));
    printf(" %d %d", point(&b), point(static_cast<Both *>(0)));
    Holder<Both> h;
    h.held = b;
    printf(" %d", h.right());
    printf(" %d\n", h.held.l);
    return 0;
}
