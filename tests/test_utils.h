// Small helpers shared by all test files
#ifndef TEST_UTILS_H
#define TEST_UTILS_H
#include <iostream>
#include <string>

static int failures = 0;

inline void check(const std::string& name, const std::string& got, const std::string& expected) {
    if (got == expected) std::cout << "PASS  " << name << "  ->  " << got << "\n";
    else {
        std::cout << "FAIL  " << name << "  got " << got << "  expected " << expected << "\n";
        ++failures;
    }
}

// Runs code and expects it to throw (the program would print ERROR)
template <typename F>
void checkError(const std::string& name, F code) {
    try { code(); }
    catch (const std::exception&) { std::cout << "PASS  " << name << "  ->  ERROR\n"; return; }
    std::cout << "FAIL  " << name << "  expected ERROR\n";
    ++failures;
}
#endif
