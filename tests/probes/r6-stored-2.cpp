extern "C" int printf(const char *, ...);
int g = 4; double gd = 2.5; int arr[3] = { 1, 2, 3 };
int &pick() { return arr[1]; }
template <class T> struct Holder { static T &ref; static const T &cref; static int &call; static int *ptr; static const char *name; static int &own; static int slot; static T *none; };
template <class T> int Holder<T>::slot = 9;
template <class T> T &Holder<T>::ref = gd;
template <class T> const T &Holder<T>::cref = gd;
template <class T> int &Holder<T>::call = pick();
template <class T> int &Holder<T>::own = Holder<T>::slot;
template <class T> int *Holder<T>::ptr = &g;
template <class T> const char *Holder<T>::name = "holder";
template <class T> T *Holder<T>::none = 0;
int main() {
    typedef Holder<double> H;
    H::ref += 1; H::call += 40; *H::ptr += 1; H::own++;
    printf("%g %g %d %d %s %d %d\n", gd, H::cref, arr[1], g, H::name, H::slot, H::none == 0);
    return 0;
}
