extern "C" int printf(const char *, ...);
template <class T> struct Ring {
    enum { Dep = sizeof(T) + 5, Fix = 4 };
    enum Kind { Small = sizeof(T), Big = sizeof(T) * 2 };
    enum class Level : int { Low = sizeof(T), High = 9 };
    int f() const { return Ring::Dep + Ring::Fix; }
    int g() const { return Kind::Big; }
    int level() const { return static_cast<int>(Level::Low) + static_cast<int>(Level::High); }
    Kind kind() const { return Kind::Small; }
    int outside() const;
};
template <class T> int Ring<T>::outside() const { return Ring::Big + Ring<T>::Dep; }
int main() {
    Ring<int> a; Ring<char> b;
    printf("%d %d %d %d %d\n", a.f(), a.g(), a.level(), (int)a.kind(), a.outside());
    printf("%d %d %d %d %d\n", b.f(), b.g(), b.level(), (int)b.kind(), b.outside());
    return 0;
}
