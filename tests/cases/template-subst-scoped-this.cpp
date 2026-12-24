// `V<I>::sum()` in a member body: a base's own function on this object, never dispatched.
extern "C" int printf(const char *, ...);
void say(double v) { printf("%g ", v); }
template <int I> struct Part {
    int at;
    virtual ~Part() {}
    virtual int sum() const { return at * 10 + I; }
    void add(int k) { at += k + I; }
};
template <class T, int I> struct Whole : Part<I> {
    T extra;
    int sum() const { return Part<I>::sum() * 2 + static_cast<int>(extra); }
    int twice() { Part<I>::add(1); return Part<I>::sum() * 2; }
};
int main() {
    Whole<int, 3> i;
    i.at = 4, i.extra = 5;
    const Part<3> &p = i;
    say(p.sum()), say(i.sum()), say(i.twice());
    Whole<double, 7> d;
    d.at = 1, d.extra = 1.5;
    say(d.sum()), say(d.twice());
    printf("\n");
    return 0;
}
