// Four classic bugs that often go unnoticed, and the sanitizer that finds each.
//
//   heap-overflow    write one element past the end of an array   AddressSanitizer
//   use-after-free   read memory after it was freed                AddressSanitizer
//   signed-overflow  signed integer overflow (undefined behaviour) UndefinedBehaviorSanitizer
//   data-race        two threads write one variable unprotected    ThreadSanitizer
//
// Without a sanitizer, each of these usually runs and prints something
// plausible. Build with `make` and run each case with the matching build,
// for example ./sanitizers-address heap-overflow, or all with `make demo`.

#include <climits>
#include <cstring>
#include <print>
#include <thread>
#include <vector>

int heap_overflow() {
    std::vector<int> v(10, 1);
    int* p = v.data();
    p[10] = 42;                       // one past the end
    return p[10];
}

int use_after_free() {
    int* p = new int[10]{};
    delete[] p;
    return p[3];                      // memory already returned
}

int signed_overflow(int n) {
    int x = INT_MAX - 1;
    for (int i = 0; i < n; ++i) x += 1;   // exceeds INT_MAX when n >= 2
    return x;
}

int data_race() {
    int counter = 0;
    std::thread a([&] { for (int i = 0; i < 100000; ++i) ++counter; });
    std::thread b([&] { for (int i = 0; i < 100000; ++i) ++counter; });
    a.join();
    b.join();
    return counter;                   // often less than 200000
}

int main(int argc, char** argv) {
    const char* which = argc > 1 ? argv[1] : "";
    int result;
    if (std::strcmp(which, "heap-overflow") == 0) result = heap_overflow();
    else if (std::strcmp(which, "use-after-free") == 0) result = use_after_free();
    else if (std::strcmp(which, "signed-overflow") == 0) result = signed_overflow(argc + 1);
    else if (std::strcmp(which, "data-race") == 0) result = data_race();
    else {
        std::println("usage: {} heap-overflow | use-after-free | signed-overflow | data-race", argv[0]);
        return 2;
    }
    std::println("{} finished, result {}", which, result);
}
