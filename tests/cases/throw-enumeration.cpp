// A thrown enumerator caught as its enumeration's type, not as int's.
extern "C" int printf(const char *, ...);
enum Level { Low = 1, High = 2 };
void raise(Level l) { throw l; }
int main() {
    try { raise(Low); } catch (int) { printf("int "); } catch (Level e) { printf("Level %d ", e); }
    try { raise(High); } catch (Level e) { printf("Level %d\n", e); }
    return 0;
}
