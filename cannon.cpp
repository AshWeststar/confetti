#include <cstddef>
#include <cstdint>
#include <csignal>
#include <cstring>
#include <unistd.h>

static void write_all(const char* s) noexcept {
    ::write(1, s, std::strlen(s));
}

static void write_ptr(void* p) noexcept {
    std::uintptr_t v = reinterpret_cast<std::uintptr_t>(p);
    char buf[2 + sizeof(std::uintptr_t) * 2 + 2];
    buf[0] = '0'; buf[1] = 'x';
    static const char* hex = "0123456789abcdef";
    for (size_t i = 0; i < sizeof(std::uintptr_t) * 2; ++i) {
        size_t shift = (sizeof(std::uintptr_t) * 2 - 1 - i) * 4;
        buf[2 + i] = hex[(v >> shift) & 0xF];
    }
    buf[2 + sizeof(std::uintptr_t) * 2] = '\n';
    buf[3 + sizeof(std::uintptr_t) * 2] = '\0';
    ::write(1, buf, 3 + sizeof(std::uintptr_t) * 2);
}

void operator delete(void* ptr) noexcept {
    if (!ptr) return;

    static const char* confetti[] = {"🎉", "🥳", "🎊", "🍾", "🪅"};
    static thread_local int depth = 0;
    static thread_local std::uint64_t rng = 0x9e3779b97f4a7c15ULL;

    auto next = [&]() noexcept {
        rng ^= rng << 13;
        rng ^= rng >> 7;
        rng ^= rng << 17;
        return rng;
    };

    ++depth;
    const char* a = confetti[next() % 5];
    const char* b = confetti[next() % 5];
    const char* c = confetti[next() % 5];

    write_all(a); write_all(b); write_all(c);
    write_all(" Deleting memory at ");
    write_ptr(ptr);
    write_all(a); write_all(b); write_all(c);
    write_all("\n");

    if (depth < 6) {
        ::operator delete(ptr);
    } else {
        std::raise(SIGSEGV);
    }
}

#include <iostream>
int main() {
    std::cout << "Your scientists were so preoccupied with whether or not they could "
                 "that they didn't stop to think if they should.\n";
    int* num = new int(42);
    std::cout << "Allocated: " << *num << std::endl;
    delete num;
    return 0;
}
