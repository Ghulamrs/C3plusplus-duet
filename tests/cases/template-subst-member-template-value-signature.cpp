#include <cstdio>
typedef decltype(sizeof 0) size_t;

template <size_t N> struct Vec {
    double v[N];
    static int size() { return static_cast<int>(N); }
    void fill(double from) { for (size_t i = 0; i < N; i++) v[i] = from + static_cast<double>(i); }
    template <size_t K> Vec<N + K> joined(const Vec<K> &rhs) const {
        Vec<N + K> out;
        for (size_t i = 0; i < N; i++) out.v[i] = v[i];
        for (size_t i = 0; i < K; i++) out.v[N + i] = rhs.v[i] * 10;
        return out;
    }
    template <size_t K> int room(const Vec<N * K> &big) const { return big.size() - static_cast<int>(N); }
    template <class T> Vec<N + sizeof(T)> grown(T first) const {
        Vec<N + sizeof(T)> out;
        out.fill(static_cast<double>(first));
        return out;
    }
    template <size_t K> double dot(const Vec<K> &rhs, const Vec<N + K> &sum) const { return v[0] * rhs.v[0] + sum.v[N]; }
};

template <int A> struct Step {
    int at;
    template <int B> Step<A - B> back(Step<B> by) const { Step<A - B> out; out.at = at - by.at; return out; }
    template <int B> int span(const Step<A * B + 1> &far) const { return far.at - at + A * B; }
    static int value() { return A; }
};

int main() {
    Vec<3> a; Vec<2> b; a.fill(1); b.fill(5);
    Vec<5> c = a.joined(b);
    std::printf("%g %g %g %g %g\n", c.v[0], c.v[1], c.v[2], c.v[3], c.v[4]);
    Vec<6> wide; wide.fill(0);
    Vec<4> g = a.grown('b');
    std::printf("%d %d %g %g\n", a.room<2>(wide), g.size(), g.v[3], a.dot(b, c));
    Step<7> s; s.at = 70;
    Step<2> t; t.at = 20;
    Step<5> u = s.back(t);
    Step<15> far; far.at = 100;
    std::printf("%d %d %d\n", u.value(), u.at, s.span<2>(far));
    return 0;
}
