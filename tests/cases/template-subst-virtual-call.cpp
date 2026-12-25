// A virtual function called through this, an object or a reference: its own, or one it overrides.
extern "C" int printf(const char *, ...);
template <class T> struct Shape {
    T w;
    Shape() : w(1) {}
    virtual T area() const { return w; }
    virtual int id(int k) { return k; }
    virtual Shape &self() { return *this; }
    int twice() { return this->id(2) + id(3) + (*this).id(4); }
};
template <class T> struct Square : Shape<T> {
    T area() const { return this->w * this->w; }
    int id(int k) { return k * 10; }
    int all() { return area() + this->area() + id(1) + this->id(2) + this->twice(); }
    int plain() { return Shape<T>::area() + Shape<T>::id(5); }
};
template <class T> struct Tilted : Square<T> {
    T area() const { return 100; }
    int id(int k) { return k + 1000; }
};
template <class T> int through(Shape<T> &r, Shape<T> &q) {
    Square<T> s;
    s.w = 3;
    return r.area() + q.id(4) + s.area() + s.id(1) + r.self().id(5) + q.area();
}
int main() {
    Square<int> a;
    a.w = 2;
    Tilted<int> b;
    Tilted<double> c;
    printf("%d %d %d %d ", a.all(), b.all(), c.all(), b.plain());
    printf("%d %d\n", through(a, b), through(c, c));
    return 0;
}
