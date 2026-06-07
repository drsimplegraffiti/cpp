#include <iostream>
#include <string>

class Calculator {
public:
    // ─── FUNCTION OVERLOADING ─────────────────────────────────────────────
    // same name, different param types — compiler picks the right one

    int add(int a, int b) { return a + b; }
    double add(double a, double b) { return a + b; }
    int add(int a, int b, int c) { return a + b + c; }  // different param count


    // ─── OPERATOR OVERLOADING ─────────────────────────────────────────────
};

class Vector2D {
public:
    double x, y;

    Vector2D(double x, double y) : x(x), y(y) {}

    // + operator
    Vector2D operator+(const Vector2D& other) const {
        return {x + other.x, y + other.y};
    }

    // - operator
    Vector2D operator-(const Vector2D& other) const {
        return {x - other.x, y - other.y};
    }

    // * scalar
    Vector2D operator*(double scalar) const {
        return {x * scalar, y * scalar};
    }

    // == comparison
    bool operator==(const Vector2D& other) const {
        return x == other.x && y == other.y;
    }

    // != comparison
    bool operator!=(const Vector2D& other) const {
        return !(*this == other);  // reuse == logic
    }

    // += in place
    Vector2D& operator+=(const Vector2D& other) {
        this->x += other.x;
        this->y += other.y;
        return *this;
    }

    // [] index — x on 0, y on 1
    double operator[](int index) const {
        if (index == 0) return x;
        if (index == 1) return y;
        throw std::out_of_range("index must be 0 or 1");
    }

    // << for printing — defined as friend to access private members
    friend std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
        os << "(" << v.x << ", " << v.y << ")";
        return os;
    }
};

int main() {
    // function overloading
    Calculator calc;
    std::cout << calc.add(1, 2) << "\n";          // int version
    std::cout << calc.add(1.5, 2.5) << "\n";      // double version
    std::cout << calc.add(1, 2, 3) << "\n";       // 3-param version

    // operator overloading
    Vector2D v1(1, 2), v2(3, 4);

    std::cout << (v1 + v2) << "\n";   // (4, 6)
    std::cout << (v1 - v2) << "\n";   // (-2, -2)
    std::cout << (v1 * 2)  << "\n";   // (2, 4)
    std::cout << v1[0]     << "\n";   // 1 — x
    std::cout << v1[1]     << "\n";   // 2 — y

    v1 += v2;
    std::cout << v1 << "\n";          // (4, 6)

    std::cout << (v1 == v2) << "\n";  // 0 — false
    std::cout << (v1 != v2) << "\n";  // 1 — true

    return 0;
}
