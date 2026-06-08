#include <iostream>
#include <type_traits>
#include <string>
using std::cout;

// ─── option 1: return a string from checkType ─────────────────────────────────
template <typename T>
std::string checkType(T val) {
    if constexpr (std::is_same_v<T, int>)         return "int";
    else if constexpr (std::is_same_v<T, double>) return "double";
    else if constexpr (std::is_same_v<T, char>) return "char";
    else if constexpr (std::is_same_v<T, std::string>) return "string";
    else                                           return "unknown";
}

// ─── option 2: check type directly with is_same_v ────────────────────────────
template <typename T>
void process(T val) {
    if constexpr (std::is_same_v<T, std::string>) {
        cout << "it's a string: " << val << "\n";
    } else if constexpr (std::is_same_v<T, int>) {
        cout << "it's an int: " << val << "\n";
    }
}

int main() {
    // option 1

  if (checkType('A') == "char") {
        cout << "it's a char\n";
    }

    cout << checkType(42)                   << "\n";  // int
    cout << checkType(3.14)                 << "\n";  // double
    cout << checkType(std::string("hello")) << "\n";  // string

    // option 2
    process(std::string("hey"));  // it's a string: hey
    process(42);                  // it's an int: 42

    return 0;
}
