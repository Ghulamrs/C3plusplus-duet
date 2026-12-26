// R6: a class local copy-initialised from a temporary of a member type, `const value_type m = value_type(k, V())`: the local is
// that object ([class.copy]/31), the temporary's arguments bound by the constructor the binding chooses.
extern "C" int printf(const char *, ...);

template <class A, class B> struct Two {
    A first;
    B second;
    Two(const A &a, const B &b) : first(a), second(b) {}
};
template <class K, class V> struct Table {
    typedef Two<K, V> plain_type;
    typedef Two<const K, V> value_type;
    V last;
    V put(const K &k) {
        const value_type made = value_type(k, V());
        last = made.second;
        return made.second + static_cast<V>(made.first);
    }
    V set(const K &k, V v) {
        plain_type made = plain_type(k, v);
        made.second += 1;
        last = made.second;
        return last + made.first;
    }
    V same(const K &k, V v) {
        Two<K, V> made = Two<K, V>(k, v);
        return made.first + made.second;
    }
};

int main() {
    Table<int, int> t;
    Table<char, double> d;
    const int a = t.put(4), b = t.set(5, 6), c = t.same(7, 8);
    printf("%d %d %d %d\n", a, b, c, t.last);
    const double x = d.put('A'), y = d.set('B', 0.5), z = d.same('C', 0.25);
    printf("%g %g %g %g\n", x, y, z, d.last);
    return 0;
}
