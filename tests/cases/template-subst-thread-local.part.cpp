// The defining half of template-subst-thread-local.
struct Counted {
    int value;
    Counted(int v);
};
Counted::Counted(int v) : value(v) {}
thread_local Counted counted(21);
thread_local int plain = 5;
namespace other { thread_local long wide = 7; }
