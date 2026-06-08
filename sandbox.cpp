
#include <iostream>
#include <string>

int main() {
    std::string name = "james";

    // ─── copy — copies chars into a char buffer ───────────────────────────
    char buffer[10] = {};           // destination buffer
    name.copy(buffer, 4, 0);        // copy 5 chars starting at index 0
    std::cout << buffer << "\n";    // james

    // ─── assign — replace entire string ──────────────────────────────────
    name.assign("bame");
    std::cout << name << "\n";      // bame

    // ─── replace — replace part of string ────────────────────────────────
    name = "james fuller";
    name.replace(0, 5, "bame");     // replace 5 chars at index 0
    std::cout << name << "\n";      // bame fuller

    // ─── copy constructor — copy one string to another ────────────────────
    std::string original = "james";
    std::string copy = original;    // copy of original
    copy.assign("bame");
    std::cout << original << "\n";  // james — unchanged
    std::cout << copy     << "\n";  // bame

    return 0;
}
