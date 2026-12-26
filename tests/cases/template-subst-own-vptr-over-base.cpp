// A class template with a virtual function of its own over a base that holds data: the vptr leads and the base follows
// it, at a nonzero offset. The constructor and the members that reach the base must agree on that place under
// -templates=subst as in the default mode. The virtual function is not called here: a call of it sent the whole unit
// back to the replay, which hid the fault.
extern "C" int printf(const char *, ...);

template <class T> struct Held {
    T a;
    Held() : a(T(2)) {}
    T scaled(int k) const { return a * k; }
};

template <class T> struct Tabled : Held<T> {
    int n;
    Tabled() : n(3) {}
    virtual int kind() const { return 40; }
    T viaThis() const { return this->scaled(3); }
    T named() const { return Held<T>::scaled(3); }
    T field() const { return this->a + Held<T>::a; }
};

int main() {
    Tabled<int> t;
    printf("%d %d %d\n", (int)(sizeof(Tabled<int>) - sizeof(void *)), (int)((char *)&t.n - (char *)&t - sizeof(void *)), (int)((char *)&t.a - (char *)&t) > 0);
    printf("%d %d %d\n", t.viaThis(), t.named(), t.field());
    return 0;
}
