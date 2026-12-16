#include <cstdio>

int main() {
#if defined(__aarch64__)
    std::puts("Running on ARM64 architecture");
#elif defined(__x86_64__)
    std::puts("Running on x86_64 architecture");
#else
    std::puts("Running on an unknown architecture");
#endif
}