Source: https://www.stroustrup.com/
REFERENCE: https://www.cplusplus.com/reference
For Graphics code: you need Qt graphics/GUI systems
https://learncpp.com/
Project based learning C++
onlinegdb.com
pythontutor.com/cpp.html


C++: Middle level language
- Commonly used in advanced graphics apps like video editing software
- Embedded systems
- Video games


### Tools
- Compiler: gcc, clang. sudo apt install build-essential gdb
- IDE or editor


### Hello world
```c
#include <iostream> // for input and output operation
// using namespace std; // std for standard

int main() {

  // std -> standard
  std::cout << "Hello world\n"; // cout -> character output, << mean output aka
                                // le1ft shift operator
  std::cout << "hmmm" << std::endl; // method 2 for adding new line
  std::cout << "added a new line" << "\n";
  return 0;
}
```

#### Data types
```c
#include <iostream>

int main() {

  // variables
  int x; // declaration
  x = 5; // assignment

  std::cout << x << "\n";

  int z = 10;
  std::cout << z << "\n";

  int sum = x + z;
  std::cout << sum << "\n";

  // data types
  // whole numbers
  int age = 90;
  int year = 2023;
  int days = 7; // assigning floats in int will cause a truncate

  // decimal
  double weight = 89.90;
  std::cout << weight << "\n";

  // char
  char grade = 'A';
  std::cout << grade << std::endl;

  // boolean
  bool isTrue = false;
  std::cout << isTrue << std::endl;

  // strings: sequence of text
  std::string name = "jude";
  std::cout << name << std::endl;

  float a = 3.14f;       // f suffix = float. when memory matters, grpahics and
                         // embedded
  double b = 3.14;       // no suffix = double by default
  long double c = 3.14L; // L suffix = long double, high precision math,
                         // scientific operations

  // concatenation
  std::cout << "my height is " << a << std::endl;

  return 0;
}
```


### Const
```c
#include <iostream>

int main() {

  // const keyword: immutable
  const double PI = 3.14; // read-only, can't be changed
  double radius = 10;
  double circumference = PI * radius;

  std::cout << circumference << " cm" << std::endl;
  return 0;
}
```


### namespace
```c

#include <iostream>

namespace first {
int x = 0;
}

namespace math {

int add(int a, int b) { return a + b; }

int substract(int a, int b) { return a - b; }
} // namespace math

namespace speak {
std::string name = "I am joe";
}

int main() {

  // namespace: a way to group code under a name tp avoid conflicts when two
  // things have the same name
  int x = 19;

  std::cout << x << "\n";
  std::cout << first::x << "\n"; // :: is called a scope resolution operator

  std::cout << math::add(1, 2) << "\n";
  std::cout << math::substract(1, 2) << "\n";

  using namespace speak; // the using automatically brings all namespace into
                         // scope
  std::cout << name << "\n";

  // avoid using `using naming std` so that you can use cout << name << "\n"; BAD
  // practice
  // Instead use
  using std::cout;
  using std::string;

  string race = "black";
  cout << "race is " << race << "\n";
}
```


### typedef and using keyword
```c
#include <iostream>
#include <vector>

// typedef used for creating aliases for data types
typedef std::string text_t; // convention is to use _t at the end
typedef int number_t;

typedef std::vector<std::pair<std::string, int>> pairlist_t;

// instead of using typedef, it is recommended you use the using keyword
using std::cout; // using std::cout instead of using namespace std — good
                 // practice
using decimal_t = double;

int main() {
  text_t name = "jude";
  cout << "name is " << name << std::endl;

  number_t age = 18;
  cout << "age is " << age << std::endl;

  decimal_t height = 78.7;
  cout << "your height is " << height << "\n";

  // std::pair is a container that holds exactly 2 values of any type together
  std::pair<std::string, int> person = {"josh", 34};
  cout << "first field is: " << person.first << "\n";
  cout << "second field is: " << person.second << "\n";

  // std::vector: a dynamic array that can grow and shrink
  std::vector<int> numbers = {1, 2, 3, 4, 5};
  int first = numbers[0];
  cout << "first element is: " << first << "\n";

  // combined: using the pairlist
  pairlist_t pairlist;
  pairlist.push_back({"Alice", 8});
  pairlist.push_back({"Jimi", 82});

  // access pairlist by index
  cout << pairlist[0].first << "\n";
  cout << pairlist[0].second << "\n";

  // loop through
// auto tells the compiler to figure out the type automatically.
// without & — copies each pair on every iteration (expensive for strings)
// with & — reference to the actual element, no copy
  for (auto &pair : pairlist) {
    cout << pair.first << " is " << pair.second << " years old" << "\n";
  }

  pairlist_t scores;
  scores.push_back({"Math", 95});
  scores.push_back({"English", 88});
  scores.push_back({"Science", 92});

  for (auto &[subject, score] : scores) { // structured bindings (C++17)
    std::cout << subject << ": " << score << "\n";
  }

  return 0;
}
```


### Arithmetic operations
```c
#include <iostream>
using std::cout;

int main() {

  int students = 10;
  students = students + 1; // long form , 11
  students += 1;           // short form , 12
  students++;              // incremental operator, 13

  students *= 2; // 26

  // NOTE: remainder will be lost if you are dividing integers
  cout << "students is now: " << students << "\n";
}
```

### Get the type of a data
```c
#include <iostream>
#include <typeinfo>
#include <string>

int main() {
    int a = 5;
    double b = 3.14;
    std::string c = "hello";
    auto d = 42;

    std::cout << typeid(a).name() << "\n";  // i  (int)
    std::cout << typeid(b).name() << "\n";  // d  (double)
    std::cout << typeid(c).name() << "\n";  // NSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE (string)
    std::cout << typeid(d).name() << "\n";  // i  (int)
}
```

### Or just use if constexpr for cleaner type checking at compile time:
```c
#include <type_traits>

template <typename T>
void checkType(T val) {
    if constexpr (std::is_same_v<T, int>)
        std::cout << "int\n";
    else if constexpr (std::is_same_v<T, double>)
        std::cout << "double\n";
    else if constexpr (std::is_same_v<T, std::string>)
        std::cout << "string\n";
    else
        std::cout << "unknown\n";
}

int main() {
    checkType(42);           // int
    checkType(3.14);         // double
    checkType(std::string("hello")); // string
}
```

### Best method
NOTE: constexpr means evaluated at compile time — the value or function is computed before the program even runs.
```c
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
    if (checkType(std::string("hey")) == "string") {
        cout << "hmmmm\n";  // works now
    }
    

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
```


### Type conversion
```c
#include <iostream>
using std::cout;

int main() {
  // implicit (automatic conversion)
  int x = 3.14;
  cout << x << "\n"; // you get 3, this is an implicit conversion. the .14 is
                     // lost

  // explict conversion
  double y = (int)4.7; // we are converting double to int forcefully
  cout << y << "\n";   // .7 is lost here

  char grade = 100;
  cout << grade << "\n"; // cast to d, implicit

  cout << (char)100 << "\n"; // explicit conversion

  int rate = 10;
  int amount = 100;
  int commission = (double)rate / double(amount) * 100;
  cout << commission << "\n";
}
```


### User input
```c
#include <iostream>
#include <string>
using std::cin;
using std::cout;
using std::string;
using number_t = int;

int main() {
  // cout << for printing out aka (insertion operator)
  // cin >> for accepting (extraction operator). cin for character input
  string name;
  number_t age;

  cout << "what is your name? ";
  cin >> name;
  cout << "hello " << name << "\n";

  cout << "what is your age? ";
  cin >> age;
  cout << "you are " << age << " years old" << "\n";

  cin.ignore(); // flush the leftover '\n' from the buffer
  // Rule of thumb — always put cin.ignore() before any getline that follows a
  // cin >>.

  // to read a string that could contain spaces, use:
  string fullname;
  cout << "whats your fullname? ";
  std::getline(cin, fullname); // or just use std::getline(cin >> std::ws, fullname)
  cout << "your fullname is " << fullname << "\n";

  string occupation;
  cout << "whats your occupation? ";
  std::getline(cin >> std::ws, occupation); // std::ws for whitespace
  cout << "your fullname is " << fullname << "\n";

  return 0;
}
```


### fixed-width integer limits from <climits> / <cstdint
```c
#include <iostream>
#include <climits>
#include <cstdint>

int main() {
    // ─── 8-bit ────────────────────────────────────────────────────────────
    std::cout << INT8_MIN  << "\n";   // -128
    std::cout << INT8_MAX  << "\n";   //  127
    std::cout << UINT8_MAX << "\n";   //  255

    // ─── 16-bit ───────────────────────────────────────────────────────────
    std::cout << INT16_MIN  << "\n";  // -32768
    std::cout << INT16_MAX  << "\n";  //  32767
    std::cout << UINT16_MAX << "\n";  //  65535

    // ─── 32-bit ───────────────────────────────────────────────────────────
    std::cout << INT32_MIN  << "\n";  // -2147483648
    std::cout << INT32_MAX  << "\n";  //  2147483647
    std::cout << UINT32_MAX << "\n";  //  4294967295

    // ─── 64-bit ───────────────────────────────────────────────────────────
    std::cout << INT64_MIN  << "\n";  // -9223372036854775808
    std::cout << INT64_MAX  << "\n";  //  9223372036854775807
    std::cout << UINT64_MAX << "\n";  //  18446744073709551615

    // ─── classic limits (platform dependent) ─────────────────────────────
    std::cout << INT_MIN   << "\n";   // -2147483648  (usually 32-bit)
    std::cout << INT_MAX   << "\n";   //  2147483647
    std::cout << LONG_MAX  << "\n";   //  platform dependent
    std::cout << LLONG_MAX << "\n";   //  64-bit max

    return 0;
}
```


### Usage
```c
#include <iostream>
#include <cstdint>
#include <climits>
#include <stdexcept>

// ─── 1. guard against overflow ────────────────────────────────────────────────
void deposit(int32_t balance, int32_t amount) {
    if (amount > INT32_MAX - balance) {
        throw std::overflow_error("deposit would overflow balance");
    }
    balance += amount;
    std::cout << "balance: " << balance << "\n";
}

// ─── 2. validate input range ──────────────────────────────────────────────────
void setAge(int8_t age) {
    if (age < 0 || age > INT8_MAX) {
        throw std::invalid_argument("age out of range");
    }
    std::cout << "age: " << (int)age << "\n";
}

// ─── 3. bitmask / flags with exact size ──────────────────────────────────────
uint8_t permissions = 0;
constexpr uint8_t READ    = 1 << 0;  // won't exceed UINT8_MAX
constexpr uint8_t WRITE   = 1 << 1;
constexpr uint8_t EXECUTE = 1 << 2;

// ─── 4. loop boundary — avoid infinite loop on unsigned ───────────────────────
// classic bug — uint8_t wraps at 255 back to 0, loops forever
// for (uint8_t i = 0; i <= UINT8_MAX; i++) { ... }  // infinite!

// safe — check before increment
for (uint8_t i = 0; i < UINT8_MAX; i++) {
    // stops at 254
}

// ─── 5. sentinel / unset value ────────────────────────────────────────────────
int32_t userId = INT32_MIN;  // signals "not set"
if (userId == INT32_MIN) {
    std::cout << "userId not assigned\n";
}

// ─── 6. protocol / packet field size (ISO 8583 style) ────────────────────────
struct TransactionHeader {
    uint16_t messageType;   // exactly 2 bytes — UINT16_MAX = 65535 message types
    uint32_t amount;        // exactly 4 bytes — up to 4.2B cents
    uint8_t  currencyCode;  // exactly 1 byte  — up to 255 currencies
};

int main() {
    deposit(1000, 500);
    setAge(25);

    permissions |= READ | WRITE;
    std::cout << (int)permissions << "\n";  // 3

    userId = 42;
    if (userId != INT32_MIN) {
        std::cout << "userId: " << userId << "\n";
    }

    TransactionHeader tx = { 0x0200, 100000, 566 };
    std::cout << tx.amount << "\n";  // 100000 cents = 1000.00

    return 0;
}
```

### Math function
REFERENCE: https://www.cplusplus.com/reference
```c

#include <cmath>
#include <iostream>

int main() {

  double x = 2.0;
  double y = 3.0;
  double z;

  z = std::max(x, y);
  std::cout << "MAX is " << z << "\n";

  z = std::min(x, y);
  std::cout << "MIN is " << z << "\n";

  z = pow(x, y); // this is coming from <cmath> library and not the std::pow
  std::cout << "POW of x and y is " << z << "\n";
  z = std::pow(x, y);
  std::cout << "std::pow (POW) of x and y is " << z << "\n";

  z = sqrt(x);
  std::cout << "cmath (SQRT) of x is " << z << "\n";

  z = abs(-3); // absolute value of -3 is 3
  std::cout << "cmath (ABS) of -3 is " << z << "\n";

  // ─── ROUNDING ────────────────────────────────────────────
  double n = 2.7;

  z = std::floor(n);
  std::cout << "FLOOR of 2.7 is " << z << "\n"; // 2  — rounds DOWN always

  z = std::ceil(n);
  std::cout << "CEIL of 2.7 is " << z << "\n"; // 3  — rounds UP always

  z = std::round(n);
  std::cout << "ROUND of 2.7 is " << z << "\n"; // 3  — rounds to nearest

  z = std::round(2.4);
  std::cout << "ROUND of 2.4 is " << z << "\n"; // 2  — nearest is down

  z = std::trunc(2.9);
  std::cout << "TRUNC of 2.9 is " << z
            << "\n"; // 2  — chops decimal, no rounding

  // ─── LOGARITHMS ──────────────────────────────────────────
  z = std::log(x);
  std::cout << "LOG (natural) of 2 is " << z << "\n"; // 0.693 — base e

  z = std::log2(x);
  std::cout << "LOG2 of 2 is " << z << "\n"; // 1 — base 2

  z = std::log10(100.0);
  std::cout << "LOG10 of 100 is " << z << "\n"; // 2 — base 10

  // ─── TRIG ────────────────────────────────────────────────
  z = std::sin(0.0);
  std::cout << "SIN of 0 is " << z << "\n"; // 0

  z = std::cos(0.0);
  std::cout << "COS of 0 is " << z << "\n"; // 1

  z = std::tan(0.0);
  std::cout << "TAN of 0 is " << z << "\n"; // 0

  // ─── OTHER ───────────────────────────────────────────────
  z = std::hypot(3.0, 4.0);
  std::cout << "HYPOT of 3,4 is " << z << "\n"; // 5 — hypotenuse (a²+b²=c²)

  z = std::fmod(10.0, 3.0);
  std::cout << "FMOD of 10,3 is " << z
            << "\n"; // 1 — remainder for doubles (like % for int)

  z = std::exp(1.0);
  std::cout << "EXP of 1 is " << z << "\n"; // 2.71828 — e^x

  return 0;
}
```


### Hypotenus program
```c
#include <cmath>
#include <iostream>

int main() {
  // hypothenus calculation : c = sqrt pow(a) + pow(b)
  double a;
  double b;
  double c;
  std::cout << "Enter Side A: ";
  std::cin >> a;

  std::cout << "Enter Side B: ";
  std::cin >> b;

  a = pow(a, 2);
  b = pow(b, 2);

  c = sqrt(a + b);
  std::cout << "Hypotenus is : " << c << "\n";
  return 0;
}
```


### Error handling
```c
#include <iostream>
#include <stdexcept>
#include <string>
#include <optional>
#include <variant>

// ─── 1. BASIC TRY/CATCH ───────────────────────────────────────────────────────
void basicExample() {
    try {
        throw std::runtime_error("something went wrong");
    } catch (const std::runtime_error& e) {
        std::cout << "runtime_error: " << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cout << "exception: " << e.what() << "\n";
    } catch (...) {
        std::cout << "unknown error\n";  // catches everything else
    }
}


// ─── 2. STANDARD EXCEPTION TYPES ─────────────────────────────────────────────
void standardExceptions(int val) {
    if (val < 0)
        throw std::invalid_argument("value must be positive");

    if (val > INT32_MAX - 100)
        throw std::overflow_error("value would overflow");

    if (val == 0)
        throw std::logic_error("value cannot be zero");

    std::cout << "val: " << val << "\n";
}


// ─── 3. CUSTOM EXCEPTION ─────────────────────────────────────────────────────
class PaymentException : public std::exception {
    std::string message;
    int         code;
public:
    PaymentException(std::string msg, int code) : message(msg), code(code) {}
    const char* what() const noexcept override { return message.c_str(); }
    int getCode() const { return code; }
};

void processPayment(double amount) {
    if (amount <= 0)
        throw PaymentException("invalid amount", 400);
    if (amount > 1000000)
        throw PaymentException("amount exceeds limit", 422);

    std::cout << "payment processed: " << amount << "\n";
}


// ─── 4. NESTED TRY/CATCH — rethrow ───────────────────────────────────────────
void inner() {
    throw std::runtime_error("inner error");
}

void outer() {
    try {
        inner();
    } catch (const std::exception& e) {
        std::cout << "outer caught: " << e.what() << "\n";
        throw;  // rethrow — propagate up
    }
}


// ─── 5. NOEXCEPT — promise not to throw ──────────────────────────────────────
int add(int a, int b) noexcept {
    return a + b;  // guaranteed no exception — compiler can optimize
}


// ─── 6. std::optional — return failure without throwing ──────────────────────
std::optional<int> divide(int a, int b) {
    if (b == 0) return std::nullopt;  // no value
    return a / b;
}

void optionalExample() {
    auto result = divide(10, 2);
    if (result.has_value())
        std::cout << "result: " << result.value() << "\n";  // 5
    else
        std::cout << "division failed\n";

    auto bad = divide(10, 0);
    std::cout << bad.value_or(-1) << "\n";  // -1 — default on nullopt
}


// ─── 7. std::variant — return value or error ─────────────────────────────────
struct Error { std::string message; int code; };

std::variant<int, Error> safeDivide(int a, int b) {
    if (b == 0) return Error{"division by zero", 400};
    return a / b;
}

void variantExample() {
    auto result = safeDivide(10, 2);
    if (std::holds_alternative<int>(result))
        std::cout << "result: " << std::get<int>(result) << "\n";
    else {
        auto err = std::get<Error>(result);
        std::cout << "error " << err.code << ": " << err.message << "\n";
    }
}


int main() {
    // 1. basic
    basicExample();

    // 2. standard exceptions
    try { standardExceptions(-1); }
    catch (const std::invalid_argument& e) { std::cout << e.what() << "\n"; }

    try { standardExceptions(0); }
    catch (const std::logic_error& e) { std::cout << e.what() << "\n"; }

    // 3. custom exception
    try { processPayment(-50); }
    catch (const PaymentException& e) {
        std::cout << "payment error " << e.getCode() << ": " << e.what() << "\n";
    }

    // 4. rethrow
    try { outer(); }
    catch (const std::exception& e) { std::cout << "main caught: " << e.what() << "\n"; }

    // 5. noexcept
    std::cout << add(1, 2) << "\n";  // 3 — no exception possible

    // 6. optional
    optionalExample();

    // 7. variant
    variantExample();

    return 0;
}
```


### control flow
```c

#include <iostream>

int main() {
  int age;

  std::cout << "Enter your age: ";
  std::cin >> age;

  if (age >= 18) {
    std::cout << "you are of age" << "\n";
  } else if (age < 0) {
    std::cout << "you are not born yet" << "\n";
  } else {
    std::cout << "premature, not old enough" << "\n";
  }

  int month;
  std::cout << "Enter month(1-12): ";
  std::cin >> month;
  switch (month) {
  case 1:
    std::cout << "January" << "\n";
    break;
  case 2:
    std::cout << "February" << "\n";
    break;
  default:
    std::cout << "unknown" << "\n";
  }

  char grade;
  std::cout << "Enter grade: ";
  std::cin >> grade;

  switch (grade) {
  case 'A':
    std::cout << "pass" << "\n";
    break;
  case 'B':
    std::cout << "failed" << "\n";
    break;
  default:
    std::cout << "unknown" << "\n";
  }

  return 0;
}
```


### Calculator using Switch
```c
#include <iostream>

int main() {
  char op;
  double numone;
  double numtwo;

  std::cout << "Enter number one: ";
  std::cin >> numone;

  std::cout << "Enter number two: ";
  std::cin >> numtwo;

  std::cout << "Enter operator: ";
  std::cin >> op;

  switch (op) {
  case '+':
    std::cout << "result is: " << numone + numtwo << "\n";
    break;

  case '-':
    std::cout << "result is: " << numone - numtwo << "\n";
    break;

  case '/':
    std::cout << "result is: " << numone / numtwo << "\n";
    break;
  default:
    std::cout << "unknown operator entered" << "\n";
  }
}
```


### Ternary operator
```c

#include <iostream>

int main() {
  bool tall = true;
  std::string result = tall ? "yay" : "nay";
  std::cout << result << "\n";

  int number = 9;
  std::cout << (number % 2 == 1 ? "ODD" : "EVEN") << "\n";

  return 0;
}
```

### Logical Operator
```c

#include <iostream>

int main() {

  // || ! &&
  double temp = 3.14;
  bool rainy = true;
  int age = 9;

  if (age < 10 || temp || rainy) {
    std::cout << "rainy and temp is hot" << "\n";
  }

  if (age < 10 && temp && !rainy) {
    std::cout << "rainy and temp is hot" << "\n";
  }

  std::cout << !rainy << "\n";
  return 0;
}
```


### Temperature 
```c

#include <iostream>
#include <string>

using std::cout;
using std::cin;
using std::string;

double celsiusToFahrenheit(double c) {
    return (c * 9.0 / 5.0) + 32;
}

double fahrenheitToCelsius(double f) {
    return (f - 32) * 5.0 / 9.0;
}

double celsiusToKelvin(double c) {
    return c + 273.15;
}

double kelvinToCelsius(double k) {
    return k - 273.15;
}

double fahrenheitToKelvin(double f) {
    return celsiusToKelvin(fahrenheitToCelsius(f));
}

double kelvinToFahrenheit(double k) {
    return celsiusToFahrenheit(kelvinToCelsius(k));
}

int main() {
    double temp;
    int choice;

    cout << "─── Temperature Converter ───\n";
    cout << "1. Celsius    → Fahrenheit\n";
    cout << "2. Fahrenheit → Celsius\n";
    cout << "3. Celsius    → Kelvin\n";
    cout << "4. Kelvin     → Celsius\n";
    cout << "5. Fahrenheit → Kelvin\n";
    cout << "6. Kelvin     → Fahrenheit\n";
    cout << "Enter choice: ";
    cin  >> choice;
    cout << "Enter temperature: ";
    cin  >> temp;

    switch (choice) {
        case 1:
            cout << temp << "°C = " << celsiusToFahrenheit(temp) << "°F\n";
            break;
        case 2:
            cout << temp << "°F = " << fahrenheitToCelsius(temp) << "°C\n";
            break;
        case 3:
            cout << temp << "°C = " << celsiusToKelvin(temp) << "K\n";
            break;
        case 4:
            cout << temp << "°K = " << kelvinToCelsius(temp) << "°C\n";
            break;
        case 5:
            cout << temp << "°F = " << fahrenheitToKelvin(temp) << "K\n";
            break;
        case 6:
            cout << temp << "°K = " << kelvinToFahrenheit(temp) << "°F\n";
            break;
        default:
            cout << "Invalid choice\n";
            break;
    }

    return 0;
}
```

### String method 1
```c
#include <iostream>
#include <string>

int main() {
  // strings method
  std::string name = "johnson";

  int len = name.length();
  std::cout << "Length is: " << len << "\n";

  bool isempty = name.empty();
  std::cout << "Is empty?: " << isempty << "\n";

  

  std::cout << "Check if firstname is empty" << "\n";
  std::string firstname;
  std::cout << "Enter firstname: ";
  std::getline(std::cin, firstname);  // use getline to catch empty input

  if (firstname.empty()) {
    std::cout << "please fill all fields" << "\n";
  } else {
    std::cout << "first name is: " << firstname << "\n";
  }

  return 0;
}
```

### copy and replace
```c
#include <iostream>
#include <string>

int main() {
    std::string name = "james";

    // ─── copy — copies chars into a char buffer ───────────────────────────
    char buffer[10] = {};           // destination buffer
    name.copy(buffer, 5, 0);        // copy 5 chars starting at index 0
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
```

### String method 2
```c
#include <iostream>
#include <string>

int main() {
  std::string name = "johnson doe";

  // ─── LENGTH / SIZE ───────────────────────────────────────
  std::cout << name.length() << "\n";        // 11 — number of characters
  std::cout << name.size() << "\n";          // 11 — same as length()

  // ─── CASE ────────────────────────────────────────────────
  // no built-in upper/lower, use <algorithm>
  #include <algorithm>
  std::string upper = name;
  std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
  std::cout << upper << "\n";                // JOHNSON DOE

  // ─── ACCESS ──────────────────────────────────────────────
  std::cout << name[0] << "\n";             // j   — first char
  std::cout << name.at(0) << "\n";          // j   — safer, throws if out of range
  std::cout << name.front() << "\n";        // j   — first char
  std::cout << name.back() << "\n";         // e   — last char

  // ─── SEARCH ──────────────────────────────────────────────
  std::cout << name.find("doe") << "\n";    // 8   — index where "doe" starts
  std::cout << name.find("xyz") << "\n";    // std::string::npos — not found

  // safe find check
  if (name.find("doe") != std::string::npos) {
    std::cout << "found!\n";
  }

  // ─── SUBSTRING ───────────────────────────────────────────
  std::cout << name.substr(0, 7) << "\n";   // johnson — (start, length)
  std::cout << name.substr(8) << "\n";      // doe     — from index 8 to end

  // ─── MODIFY ──────────────────────────────────────────────
  name.append(" jr");
  std::cout << name << "\n";                // johnson doe jr

  name.insert(7, " paul");
  std::cout << name << "\n";                // johnson paul doe jr

  name.erase(7, 5);
  std::cout << name << "\n";                // johnson doe jr  — (start, count)

  name.replace(0, 7, "mike");
  std::cout << name << "\n";                // mike doe jr  — (start, count, replacement)

  // ─── COMPARE ─────────────────────────────────────────────
  std::string a = "apple";
  std::string b = "apple";
  std::cout << (a == b) << "\n";            // 1 (true)
  std::cout << a.compare(b) << "\n";        // 0 = equal, <0 = less, >0 = greater

  // ─── CLEAR / EMPTY ───────────────────────────────────────
  std::string temp = "hello";
  temp.clear();
  std::cout << temp.empty() << "\n";        // 1 (true) — clear wipes the string

  // ─── CONVERSION ──────────────────────────────────────────
  int num = std::stoi("42");                // string → int
  double dec = std::stod("3.14");           // string → double
  std::string s = std::to_string(42);       // int → string

  std::cout << num << "\n";                 // 42
  std::cout << dec << "\n";                 // 3.14
  std::cout << s  << "\n";                  // "42"

  return 0;
}
```


### While loop
```c

#include <iostream>
#include <string>

int main() {

  std::string name;

  while (name.empty()) { // it is like an if statement but repeats infinitely
    std::cout << "Enter your name: ";
    std::getline(std::cin, name);
  }

  std::cout << "Hello " << name << "\n";

  int number = 0;
  while (number < 5) {
    std::cout << "number is now: " << number << "\n";
    number++;
  }
}
```

### DO while loop
```c
#include <iostream>

int main() {
  // do while loop: do something once, then repeat the condition
  int number = 90;
  do {

    std::cout << "the number is now: " << number << "\n";
    number++;
  } while (number < 100);
}
```

### for loop
```c

#include <iostream>

int main() {

  int number = 20;
  for (int i = 0; i < number; i ++) { // you can use ++ or +=1, +=2 ..
    if (i == 12) {
      // break; // stops and breakout
        continue; // just skips the current cycle
    }
    std::cout << "number is now: " << i << "\n";
  }
}
```

### nested loops
```c

#include <iostream>

int main() {

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 10; j++) {
      std::cout << j << " ";
    }

    std::cout << "\n";
  }
}

// Result:
//
// 0 1 2 3 4 5 6 7 8 9 
// 0 1 2 3 4 5 6 7 8 9 
// 0 1 2 3 4 5 6 7 8 9 
```

### nested loops 2
```c
#include <iostream>

int main() {

    int rows;
    int columns;
    char symbol;

    std::cout << "How many rows: ";
    std::cin >> rows;


    std::cout << "How many columns: ";
    std::cin >> columns;

    
    std::cout << "Enter symbol: ";
    std::cin >> symbol;

  for (int i = 0; i < rows; i++) { // rows
    for (int j = 0; j < columns; j++) { // columns
      std::cout << symbol << " ";
    }

    std::cout << "\n";
  }
}

// Result:
// * * * * * 
// * * * * * 
// * * * * * 
// * * * * * 
```


### Generate random number
```c
#include <ctime>
#include <iostream>

int main() {
  // pseudo random number
  srand(time(NULL)); // use current time as seed
  int num = rand(); // rand number btw 0-32667

  std::cout << num << "\n";

  // 6 sided dice
  int diceOne = (rand() % 6) + 1; //dice btw 1 and 6
  std::cout << "dice thrown is: " << diceOne << "\n";


  int diceTwo = (rand() % 6) + 1; //dice btw 1 and 6
  std::cout << "dice thrown is: " << diceTwo<< "\n";
}
```


### Generate randon event generator
```c

#include <ctime>
#include <iostream>

int main() {
  srand(time(0));
  int randomNumber = rand() % 5 + 1;

  switch (randomNumber) {

  case 1:
    std::cout << "you won a ticket!!" << "\n";
    break;

  case 2:
    std::cout << "you won a car!!" << "\n";
    break;

  case 3:
    std::cout << "you won a laptop!!" << "\n";
    break;

  case 4:
    std::cout << "you won a cup!!" << "\n";
    break;

  case 5:
    std::cout << "you won a spoon!!" << "\n";
    break;
  default:
    std::cout << "you won nothing!!" << "\n";
  }
}
```


### Guessing game:
```c
#include <iostream>
#include <string>
#include <cstdlib>  // rand(), srand()
#include <ctime>    // time()

int main() {
  srand(time(0));  // seed random number generator

  int secret = rand() % 100 + 1;  // random number between 1 and 100
  int guess = 0;
  int attempts = 0;
  int maxAttempts = 10;

  std::cout << "─── Guessing Game ───\n";
  std::cout << "Guess a number between 1 and 100\n";
  std::cout << "You have " << maxAttempts << " attempts\n\n";

  do {
    std::cout << "Attempt " << attempts + 1 << "/" << maxAttempts << " — Enter guess: ";
    std::cin >> guess;
    attempts++;

    if (guess < 1 || guess > 100) {
      std::cout << "Please enter a number between 1 and 100\n";
      attempts--;  // dont count invalid input
    } else if (guess < secret) {
      std::cout << "Too low!\n";
    } else if (guess > secret) {
      std::cout << "Too high!\n";
    } else {
      std::cout << "\nCorrect! The number was " << secret << "\n";
      std::cout << "You got it in " << attempts << " attempts\n";
      return 0;
    }

  } while (attempts < maxAttempts);

  std::cout << "\nGame over! The number was " << secret << "\n";

  return 0;
}
```


### Functions
```c
#include <iostream>


// function prototype/ function declaration
void greet(std::string name);
std::string sayHi(std::string name);
double squareArea(double x, double y);

int main() {
  std::string name = "jude";
  greet(name);

  std::string result = sayHi("jude");
  std::cout << result << "\n";

  double sqrtA = squareArea(2, 2);
  std::cout << sqrtA << "\n";
}

// function definition
// block of resuable code
void greet(std::string name) { std::cout << "happy birthday " << name << "\n"; }
std::string sayHi(std::string name) { return "hi there " + name + "!"; }
double squareArea(double x, double y) { return x * x + y * y; }
```

### Seperate concerns/function
Create 3 files:
- functions.h — declarations (prototypes)
```c
#pragma once
#include <string>

void greet(std::string name);
std::string sayHi(std::string name);
double squareArea(double x, double y);
```
### functions.cpp — definitions
```c
#include "functions.h"
#include <iostream>

void greet(std::string name) {
  std::cout << "happy birthday " << name << "\n";
}

std::string sayHi(std::string name) {
  return "hi there " + name + "!";
}

double squareArea(double x, double y) {
  return x * x + y * y;
}
```
### main.cpp — just import and use

```c
#include <iostream>
#include "functions.h"

int main() {
  std::string name = "jude";
  greet(name);

  std::string result = sayHi("jude");
  std::cout << result << "\n";

  double sqrtA = squareArea(2, 2);
  std::cout << sqrtA << "\n";

  return 0;
}
```
Then compile both .cpp files together:
```bash
g++ main.cpp functions.cpp -o main
./main
```

## What each file does

| File         | Purpose                                          |
|--------------|--------------------------------------------------|
| `.h` header  | declares what exists — like a contract           |
| `.cpp`       | defines the actual implementation                |
| `main.cpp`   | includes the header and uses the functions       |

`#pragma once` prevents the header from being included twice if multiple files import it.


## CMake Build System

### Project structure
```
myproject/
├── CMakeLists.txt
├── main.cpp
├── functions.h
└── functions.cpp
```

### CMakeLists.txt
```cmake
cmake_minimum_required(VERSION 3.10)
project(myproject)

set(CMAKE_CXX_STANDARD 17)

add_executable(myproject
    main.cpp
    functions.cpp
)
```

### Build & Run
```bash
mkdir build && cd build   # create build directory
cmake ..                  # generate build files
make                      # compile
./myproject               # run
```

After first setup, only need:
```bash
cd build && make          # recompile on changes
```

### Why CMake over raw g++

| | g++ | CMake |
|---|---|---|
| Single file | fine | overkill |
| Multiple files | tedious | automatic |
| Dependencies | manual | handled |
| Cross platform | no | yes |
| Industry standard | no | yes |

### CMake with external libraries
```cmake
# example adding nlohmann/json
find_package(nlohmann_json REQUIRED)
target_link_libraries(myproject nlohmann_json::nlohmann_json)
```


#### Better way
## Auto-include all .cpp files in CMake

### Single directory
```cmake
cmake_minimum_required(VERSION 3.10)
project(myproject)

set(CMAKE_CXX_STANDARD 17)

file(GLOB_RECURSE SOURCES "*.cpp")

# remove anything inside the build directory
list(FILTER SOURCES EXCLUDE REGEX "${CMAKE_BINARY_DIR}/.*")

add_executable(myproject ${SOURCES})
```

### With subdirectories
```
myproject/
├── main.cpp
├── src/
│   ├── functions.cpp
│   ├── payments/
│   │   └── payment.cpp
│   └── utils/
│       └── helpers.cpp
```

```cmake
cmake_minimum_required(VERSION 3.10)
project(myproject)

set(CMAKE_CXX_STANDARD 17)

file(GLOB_RECURSE SOURCES
    "*.cpp"
    "src/*.cpp"
)

add_executable(myproject ${SOURCES})
```

### Caveat
GLOB_RECURSE won't auto-detect newly added files until you re-run cmake.
After adding a new .cpp file:

```bash
cd build && cmake .. && make
```
NOTE: when using globbing you must have something in the e.g .cpp and .h files. Other wise please use the manual 
```txt

void greet() {
  std::cout << "hello\n";
}

void greet(std::string name) {
  std::cout << "hello " + name + "\n";
}

void greet(std::string name, int age) {
  std::cout << "hello " + name + " your age is: " + std::to_string(age) + "\n";
}
```


# Header Files in C++

```
project/
├── main.cpp
├── bankaccount.hpp   ← declaration
└── bankaccount.cpp   ← implementation
```

## bankaccount.hpp
```c
#pragma once          // include guard — prevents double inclusion
// Include guard.
// Prevents this header file from being included multiple times
// in the same compilation unit.


#include <string>

class BankAccount {
private:
    // Private members can only be accessed by functions
    // inside the BankAccount class.
    double balance;
    std::string owner;

public:
    BankAccount(std::string owner, double initial);
    // Constructor.
    // Runs automatically when a BankAccount object is created.
    // Example:
    // BankAccount acc("John", 1000);

    void deposit(double amount);
    void withdraw(double amount);
        // Removes money from the account balance.
    // Example:
    // acc.withdraw(200);
    double getBalance() const;
    // Returns the current balance.
    // The 'const' means this function does not modify
    // any data members of the object.
    // Example:
    // double bal = acc.getBalance();
    void display() const;
    // Displays account information.
    // The 'const' means this function only reads data
    // and does not change the object's state.
    // Example output:
    // John: $1300
};
```

## bankaccount.cpp
```c
#include "bankaccount.hpp"   // Includes the class declaration (header file)
#include <iostream>          // Needed for std::cout (printing to console)

// Constructor: initializes a BankAccount object
// The initializer list sets owner and balance directly
BankAccount::BankAccount(std::string owner, double initial)
    : owner(owner), balance(initial) {}

// Deposit function: adds money to the account
void BankAccount::deposit(double amount) {
    // Only allow positive deposits
    if (amount > 0)
        balance += amount;   // Increase balance by deposit amount
}

// Withdraw function: removes money from the account
void BankAccount::withdraw(double amount) {
    // Ensure amount is positive AND does not exceed current balance
    if (amount > 0 && amount <= balance)
        balance -= amount;   // Reduce balance safely
}

// Getter function (read-only)
// 'const' at the end means this function will NOT modify any member variables
double BankAccount::getBalance() const {
    return balance;   // Just returns current balance
}

// Display function: prints account details to console
void BankAccount::display() const {
    // Prints owner name and current balance
    std::cout << owner << ": $" << balance << "\n";
}
```

## main.cpp
```c
#include "bankaccount.hpp"

int main() {
    BankAccount acc("Simple", 1000.0);
    acc.deposit(500.0);
    acc.withdraw(200.0);
    acc.display();           // Simple: $1300
    return 0;
}
```

## Compile
```bash
g++ main.cpp bankaccount.cpp -o app
./app
```

## TLDR

| File | Purpose |
|---|---|
| `.hpp` | declaration — what exists (class, functions, types) |
| `.cpp` | implementation — how it works |
| `#pragma once` | prevents the header being included twice |
| `#include "file.hpp"` | local file — use quotes |
| `#include <file>` | system/library — use angle brackets |

`.hpp` vs `.h` — both work for C++ headers, `.hpp` signals it's C++-specific, `.h` is shared with C.


### Method overloading
```c

#include <iostream>
#include <string>

void greet();
void greet(std::string name);
void greet(std::string name, int age);

int main() {
  // function overloading — same name, different parameters
  greet();
  greet("jude");
  greet("jude", 25);
  return 0;
}

void greet() {
  std::cout << "hello\n";
}

void greet(std::string name) {
  std::cout << "hello " + name + "\n";
}

void greet(std::string name, int age) {
  std::cout << "hello " + name + " your age is: " + std::to_string(age) + "\n";
}
```


### Local and global variable
```c
#include <iostream>

//  Global variable
int x = 10;

void demo() {
  //  Local variable
  int y = 5;

  std::cout << "Inside function:\n";
  std::cout << "Global x = " << x << "\n";
  std::cout << "Local y = " << y << "\n";
}

int main() {
  demo();

  // Local variable from demo() is NOT accessible here
  // std::cout << y;  error

  std::cout << "Inside main:\n";
  std::cout << "Global x = " << x << "\n";

  x = 20; // modifying global variable
  std::cout << "Updated global x = " << x << "\n";

  return 0;
}
```


#### Banking app
```c

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>  // setprecision
#include <ctime>    // time for transaction timestamp

// ─── TRANSACTION ─────────────────────────────────────────────────────────────
struct Transaction {
    std::string type;
    double amount;
    double balance;
    std::string timestamp;

    // Constructor: runs when a Transaction object is created
    Transaction(std::string t, double a, double b) {
        type = t;
        amount = a;
        balance = b;
        // get current time
        time_t now = time(0);            // get current system time (seconds since epoch)
        timestamp = std::string(ctime(&now)); // convert time to human-readable string
        timestamp.pop_back(); // remove trailing newline, // remove trailing newline added by ctime()
    }
};

// ─── ACCOUNT ─────────────────────────────────────────────────────────────────
struct Account {
    std::string name;
    std::string accountNumber;
    double balance;
    std::string pin;
    std::vector<Transaction> transactions;

    Account(std::string n, std::string accNum, double initialBalance, std::string p) {
        name = n;
        accountNumber = accNum;
        balance = initialBalance;
        pin = p;
    }

    bool verifyPin(std::string inputPin) {
        return pin == inputPin;
    }

    void deposit(double amount) {
        if (amount <= 0) {
            std::cout << "Invalid deposit amount\n";
            return;
        }
        balance += amount;
        transactions.push_back(Transaction("DEPOSIT", amount, balance));
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Deposit successful. New balance: $" << balance << "\n";
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            std::cout << "Invalid withdrawal amount\n";
            return;
        }
        if (amount > balance) {
            std::cout << "Insufficient funds\n";
            return;
        }
        balance -= amount;
        transactions.push_back(Transaction("WITHDRAWAL", amount, balance));
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Withdrawal successful. New balance: $" << balance << "\n";
    }

    bool transfer(Account& recipient, double amount) {
        if (amount <= 0) {
            std::cout << "Invalid transfer amount\n";
            return false;
        }
        if (amount > balance) {
            std::cout << "Insufficient funds\n";
            return false;
        }
        balance -= amount;
        recipient.balance += amount;
        transactions.push_back(Transaction("TRANSFER OUT to " + recipient.name, amount, balance));
        recipient.transactions.push_back(Transaction("TRANSFER IN from " + name, amount, recipient.balance));
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Transfer successful. New balance: $" << balance << "\n";
        return true;
    }

    void printStatement() {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\n─── Statement for " << name << " (" << accountNumber << ") ───\n";
        if (transactions.empty()) {
            std::cout << "No transactions yet\n";
            return;
        }
        std::cout << std::left
                  << std::setw(12) << "TYPE"
                  << std::setw(12) << "AMOUNT"
                  << std::setw(12) << "BALANCE"
                  << "DATE\n";
        std::cout << std::string(70, '-') << "\n";
        for (auto& t : transactions) {
            std::cout << std::left
                      << std::setw(12) << t.type
                      << "$" << std::setw(11) << t.amount
                      << "$" << std::setw(11) << t.balance
                      << t.timestamp << "\n";
        }
        std::cout << "\nCurrent Balance: $" << balance << "\n";
    }
};

// ─── BANK ─────────────────────────────────────────────────────────────────────
struct Bank {
    std::string bankName;
    std::vector<Account> accounts;

    Bank(std::string name) : bankName(name) {}

    void createAccount(std::string name, std::string accNum, double initialBalance, std::string pin) {
        accounts.push_back(Account(name, accNum, initialBalance, pin));
        std::cout << "\nAccount created successfully!\n";
        std::cout << "Account Number: " << accNum << "\n";
        std::cout << "Initial Balance: $" << initialBalance << "\n";
    }

    Account* findAccount(std::string accNum) {
        for (auto& acc : accounts) {
            if (acc.accountNumber == accNum) return &acc;
        }
        return nullptr;
    }

    Account* login(std::string accNum, std::string pin) {
        Account* acc = findAccount(accNum);
        if (!acc) {
            std::cout << "Account not found\n";
            return nullptr;
        }
        if (!acc->verifyPin(pin)) {
            std::cout << "Invalid PIN\n";
            return nullptr;
        }
        std::cout << "\nWelcome back, " << acc->name << "!\n";
        return acc;
    }
};

// ─── MENUS ───────────────────────────────────────────────────────────────────
void accountMenu(Account* acc, Bank& bank) {
    int choice;
    do {
        std::cout << "\n─── " << bank.bankName << " ───\n";
        std::cout << "Account: " << acc->name << " | Balance: $"
                  << std::fixed << std::setprecision(2) << acc->balance << "\n";
        std::cout << "1. Deposit\n";
        std::cout << "2. Withdraw\n";
        std::cout << "3. Transfer\n";
        std::cout << "4. View Statement\n";
        std::cout << "5. Logout\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                double amount;
                std::cout << "Enter deposit amount: $";
                std::cin >> amount;
                acc->deposit(amount);
                break;
            }
            case 2: {
                double amount;
                std::cout << "Enter withdrawal amount: $";
                std::cin >> amount;
                acc->withdraw(amount);
                break;
            }
            case 3: {
                std::string recipientAcc;
                double amount;
                std::cout << "Enter recipient account number: ";
                std::cin >> recipientAcc;
                Account* recipient = bank.findAccount(recipientAcc);
                if (!recipient) {
                    std::cout << "Recipient account not found\n";
                    break;
                }
                if (recipient->accountNumber == acc->accountNumber) {
                    std::cout << "Cannot transfer to same account\n";
                    break;
                }
                std::cout << "Enter transfer amount: $";
                std::cin >> amount;
                acc->transfer(*recipient, amount);
                break;
            }
            case 4:
                acc->printStatement();
                break;
            case 5:
                std::cout << "Logged out\n";
                break;
            default:
                std::cout << "Invalid choice\n";
        }
    } while (choice != 5);
}

void mainMenu(Bank& bank) {
    int choice;
    do {
        std::cout << "\n═══ " << bank.bankName << " ═══\n";
        std::cout << "1. Login\n";
        std::cout << "2. Create Account\n";
        std::cout << "3. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string accNum, pin;
                std::cout << "Account Number: ";
                std::cin >> accNum;
                std::cout << "PIN: ";
                std::cin >> pin;
                Account* acc = bank.login(accNum, pin);
                if (acc) accountMenu(acc, bank);
                break;
            }
            case 2: {
                std::string name, accNum, pin;
                double initialBalance;
                std::cout << "Full Name: ";
                std::cin.ignore();
                std::getline(std::cin, name);
                std::cout << "Account Number: ";
                std::cin >> accNum;
                std::cout << "Initial Deposit: $";
                std::cin >> initialBalance;
                std::cout << "Set PIN: ";
                std::cin >> pin;
                bank.createAccount(name, accNum, initialBalance, pin);
                break;
            }
            case 3:
                std::cout << "Thank you for banking with " << bank.bankName << "\n";
                break;
            default:
                std::cout << "Invalid choice\n";
        }
    } while (choice != 3);
}

// ─── MAIN ─────────────────────────────────────────────────────────────────────
int main() {
    Bank bank("XyBank");

    // seed accounts for testing
    bank.createAccount("Jude Smith",  "ACC001", 5000.00, "1234");
    bank.createAccount("Josh Coffey", "ACC002", 3000.00, "5678");

    mainMenu(bank);

    return 0;
}
```


### Rock paper
```c
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

std::string getComputerChoice() {
    int r = rand() % 3;
    if (r == 0) return "rock";
    if (r == 1) return "paper";
    return "scissors";
}

std::string getResult(std::string player, std::string computer) {
    if (player == computer) return "draw";
    if ((player == "rock"     && computer == "scissors") ||
        (player == "paper"    && computer == "rock")     ||
        (player == "scissors" && computer == "paper"))
        return "win";
    return "lose";
}

int main() {
    srand(time(0));

    int wins = 0, losses = 0, draws = 0;
    std::string choice;

    std::cout << "═══ Rock Paper Scissors ═══\n";
    std::cout << "Type 'rock', 'paper', or 'scissors' to play\n";
    std::cout << "Type 'quit' to exit\n\n";

    while (true) {
        std::cout << "Your choice: ";
        std::cin >> choice;

        if (choice == "quit") break;

        if (choice != "rock" && choice != "paper" && choice != "scissors") {
            std::cout << "Invalid choice — type rock, paper, or scissors\n";
            continue;
        }

        std::string computer = getComputerChoice();
        std::string result   = getResult(choice, computer);

        std::cout << "Computer chose: " << computer << "\n";

        if (result == "win") {
            std::cout << "You WIN!\n\n";
            wins++;
        } else if (result == "lose") {
            std::cout << "You LOSE!\n\n";
            losses++;
        } else {
            std::cout << "DRAW!\n\n";
            draws++;
        }

        std::cout << "Score — Wins: " << wins
                  << " | Losses: "   << losses
                  << " | Draws: "    << draws << "\n\n";
    }

    std::cout << "\n─── Final Score ───\n";
    std::cout << "Wins:   " << wins   << "\n";
    std::cout << "Losses: " << losses << "\n";
    std::cout << "Draws:  " << draws  << "\n";

    int total = wins + losses + draws;
    if (total > 0) {
        double winRate = (double)wins / total * 100;
        std::cout << "Win rate: " << winRate << "%\n";
    }

    return 0;
}
```


#### Arrays
```c

#include <iostream>

int main() {

  std::string cars[] = {"mustang", "corvette", "camry"};
  std::cout << cars << "\n";    // gives you memory address
  std::cout << cars[0] << "\n"; // can contain values of the same data types
  cars[0] = "Benz";
  std::cout << cars[0] << "\n";

  // to declare an array and assign value later, you need to specify the size
  std::string animals[3];
  animals[0] = "monkey";
  animals[1] = "zebra";
  std::cout << animals[0] << "\n";

  
  return 0;
}
```


### Sizeof
```c
#include <iostream>

int main() {
  // sizeof : determines the size in bytes
  double gpa = 2.5;
  int age = 12;
  std::string name = "james";

  char grade = 'A';
  bool tall = true;

  std::cout << sizeof(gpa) << " bytes" << "\n";
  std::cout << sizeof(double) << " bytes" << "\n";
  std::cout << sizeof(age) << " bytes" << "\n";
  std::cout << sizeof(name) << " bytes" << "\n"; // reference data type

  std::cout << sizeof(grade) << " bytes" << "\n";
  std::cout << sizeof(tall) << " bytes" << "\n";

  char marks[] = {'A', 'B', 'C'};
  std::cout << sizeof(marks) << " bytes" << "\n"; // i.e 1 byte * 3

  // number of elements in an array
  std::cout << "number of elements in marks array is: " << sizeof(marks) / sizeof(marks[0]) << "\n";
  std::cout << "number of elements in marks array is: " << sizeof(marks) / sizeof(char) << "\n";
}
```


### iteration over arrays
```c
#include <iostream>

int main() {
  // iterate over array
  std::string animals[] = {"zebra", "monkey", "dog"};
  for (int i = 0; i < sizeof(animals) / sizeof(std::string); i++) {
    std::cout << "I am a: " << animals[i] << "\n";
  }

  // for each
  std::cout << "=====================================" << "\n";
  for (std::string animal : animals) {
    std::cout << "I am a: " << animal << "\n";
  }


  std::cout << "=====================================" << "\n";
  char grades[] = {'A', 'B', 'C', 'D'};
  for (char grade : grades) {
    std::cout << "Grade : " << grade << "\n";
  }

  return 0;
}
```

### Pass arrays to function
```c
#include <iostream>

// array decays to a pointer — must pass size too
void printArray(int arr[], int size) {
  for (int i = 0; i < size; i++) {
    std::cout << arr[i] << " ";
  }
  std::cout << "\n";
}

double getAverage(int arr[], int size) {
  double sum = 0;
  for (int i = 0; i < size; i++) {
    sum += arr[i];
  }
  return sum / size;
}

// modifying array inside function affects original (no copy is made)
void doubleValues(int arr[], int size) {
  for (int i = 0; i < size; i++) {
    arr[i] *= 2;
  }
}

int main() {
  int numbers[] = {1, 2, 3, 4, 5};
  int size = sizeof(numbers) / sizeof(numbers[0]); // get array size

  printArray(numbers, size); // 1 2 3 4 5. Note: when you are passing array to a
                             // function you don't need the []
  std::cout << getAverage(numbers, size) << "\n"; // 3

  doubleValues(numbers, size);
  printArray(numbers, size); // 2 4 6 8 10 — original modified

  return 0;
}
```

### Modern way
```c
#include <iostream>
#include <vector>
#include <array>

// vector — dynamic size
void printVector(std::vector<int>& v) {
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

// std::array — fixed size, size known at compile time
void printArray(std::array<int, 5>& arr) {
    for (int x : arr) std::cout << x << " ";
    std::cout << "\n";
}

int main() {
    std::vector<int> v = {1, 2, 3, 4, 5};
    printVector(v);

    std::array<int, 5> arr = {6, 7, 8, 9, 10};
    printArray(arr);

    return 0;
}
```


###  Search an array for an element
```c
#include <iostream>
#include <vector>
#include <algorithm> // std::find

// ─── LINEAR SEARCH — manual, works on any array ──────────────────────────────
int linearSearch(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) return i; // return index if found
    }
    return -1; // not found
}

// ─── BINARY SEARCH — manual, array must be sorted ────────────────────────────
int binarySearch(int arr[], int size, int target) {
    int left  = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) return mid;  // found
        if (arr[mid] < target)  left = mid + 1;  // search right half
        else                    right = mid - 1; // search left half
    }
    return -1; // not found
}

int main() {
    int numbers[] = {3, 7, 1, 9, 4, 6, 2, 8, 5};
    int size      = sizeof(numbers) / sizeof(numbers[0]);
    int target    = 6;

    // ─── LINEAR SEARCH ───────────────────────────────────────────────────────
    int index = linearSearch(numbers, size, target);
    if (index != -1) {
        std::cout << "Linear: found " << target << " at index " << index << "\n";
    } else {
        std::cout << "Linear: " << target << " not found\n";
    }

    // ─── BINARY SEARCH (needs sorted array) ──────────────────────────────────
    int sorted[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int sortedSize = sizeof(sorted) / sizeof(sorted[0]);

    int bIndex = binarySearch(sorted, sortedSize, target);
    if (bIndex != -1) {
        std::cout << "Binary: found " << target << " at index " << bIndex << "\n";
    } else {
        std::cout << "Binary: " << target << " not found\n";
    }

    // ─── STD::FIND — modern way, works on vectors ─────────────────────────────
    std::vector<int> v = {3, 7, 1, 9, 4, 6, 2, 8, 5};
    auto it = std::find(v.begin(), v.end(), target);

    if (it != v.end()) {
        std::cout << "std::find: found " << target
                  << " at index " << std::distance(v.begin(), it) << "\n";
    } else {
        std::cout << "std::find: " << target << " not found\n";
    }

    return 0;
}
```

### Sort an array
```c
#include <iostream>
#include <vector>
#include <algorithm> // std::sort

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) std::cout << arr[i] << " ";
    std::cout << "\n";
}

void printVector(std::vector<int>& v) {
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

// ─── BUBBLE SORT — repeatedly swaps adjacent elements ────────────────────────
void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp   = arr[j];
                arr[j]     = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// ─── SELECTION SORT — finds minimum and places it at front ───────────────────
void selectionSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        // swap min with current
        int temp       = arr[minIndex];
        arr[minIndex]  = arr[i];
        arr[i]         = temp;
    }
}

// ─── INSERTION SORT — builds sorted array one element at a time ──────────────
void insertionSort(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j   = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    // ─── BUBBLE SORT ─────────────────────────────────────────────────────────
    int a[] = {64, 34, 25, 12, 22, 11, 90};
    int size = sizeof(a) / sizeof(a[0]);
    std::cout << "Before bubble sort:    ";
    printArray(a, size);
    bubbleSort(a, size);
    std::cout << "After bubble sort:     ";
    printArray(a, size);

    // ─── SELECTION SORT ──────────────────────────────────────────────────────
    int b[] = {64, 34, 25, 12, 22, 11, 90};
    std::cout << "\nBefore selection sort: ";
    printArray(b, size);
    selectionSort(b, size);
    std::cout << "After selection sort:  ";
    printArray(b, size);

    // ─── INSERTION SORT ──────────────────────────────────────────────────────
    int c[] = {64, 34, 25, 12, 22, 11, 90};
    std::cout << "\nBefore insertion sort: ";
    printArray(c, size);
    insertionSort(c, size);
    std::cout << "After insertion sort:  ";
    printArray(c, size);

    // ─── STD::SORT — modern way, fastest ─────────────────────────────────────
    std::vector<int> v = {64, 34, 25, 12, 22, 11, 90};
    std::cout << "\nBefore std::sort:      ";
    printVector(v);

    std::sort(v.begin(), v.end());                         // ascending
    std::cout << "After std::sort asc:   ";
    printVector(v);

    std::sort(v.begin(), v.end(), std::greater<int>());    // descending
    std::cout << "After std::sort desc:  ";
    printVector(v);

    // ─── SORT VECTOR OF STRINGS ──────────────────────────────────────────────
    std::vector<std::string> names = {"josh", "alice", "jude", "bob"};
    std::sort(names.begin(), names.end());
    std::cout << "\nSorted names: ";
    for (auto& n : names) std::cout << n << " ";
    std::cout << "\n";

    // ─── CUSTOM SORT — sort by string length ─────────────────────────────────
    std::sort(names.begin(), names.end(), [](std::string a, std::string b) {
        return a.length() < b.length();
    });
    std::cout << "Sorted by length: ";
    for (auto& n : names) std::cout << n << " ";
    std::cout << "\n";

    return 0;
}
```


### fill
```c
#include <algorithm> // std::fill, std::fill_n
#include <iostream>
#include <vector>

void printVector(std::vector<int> &v) {
  for (int x : v)
    std::cout << x << " ";
  std::cout << "\n";
}

int main() {
  // ─── STD::FILL — fill a range with a value ────────────────────────────────
  std::vector<int> v(10); // vector of 10 zeros
  std::cout << "Before fill:     ";
  printVector(v);

  std::fill(v.begin(), v.end(), 5); // fill all with 5
  std::cout << "After fill(5):   ";
  printVector(v);

  // ─── FILL PART OF A VECTOR ───────────────────────────────────────────────
  std::fill(v.begin(), v.begin() + 5, 9); // fill first 5 with 9
  std::cout << "Partial fill(9): ";
  printVector(v);

  // ─── STD::FILL_N — fill n elements from a position ───────────────────────
  std::vector<int> v2(10, 0);
  std::fill_n(v2.begin(), 4, 7); // fill first 4 with 7
  std::cout << "fill_n(4, 7):    ";
  printVector(v2);

  // ─── FILL A RAW ARRAY ────────────────────────────────────────────────────
  int arr[10];
  std::fill(arr, arr + 10, 3); // fill all with 3
  std::cout << "Array fill(3):   ";
  for (int x : arr)
    std::cout << x << " ";
  std::cout << "\n";

  // ─── FILL WITH DIFFERENT TYPES ───────────────────────────────────────────
  std::vector<std::string> names(5);
  std::fill(names.begin(), names.end(), "unknown");
  std::cout << "String fill:     ";
  for (auto &n : names)
    std::cout << n << " ";
  std::cout << "\n";

  std::vector<bool> flags(5);
  std::fill(flags.begin(), flags.end(), true);
  std::cout << "Bool fill:       ";
  for (bool f : flags)
    std::cout << f << " ";
  std::cout << "\n";

  std::string foods[3];
  fill(foods, foods + 3, "pizza");
  for (std::string food : foods) {
    std::cout << food << "\n";
  }

  std::string snacks[20];

  std::fill(snacks, snacks + 10, "pizza");       // first half
  std::fill(snacks + 10, snacks + 20, "burger"); // second half

  for (std::string food : snacks) {
    std::cout << food << "\n";
  }
  return 0;
}
```


### Fill an array with user input
```c
#include <iostream>
#include <string>

int main() {
    int size;
    std::cout << "How many foods? ";
    std::cin >> size;

    std::string foods[100];  // max 100

    for (int i = 0; i < size; i++) {
        std::cout << "Enter food " << i + 1 << ": ";
        std::cin >> foods[i];
    }

    std::cout << "\n─── Your Foods ───\n";
    for (int i = 0; i < size; i++) {
        std::cout << i + 1 << ". " << foods[i] << "\n";
    }

    return 0;
}
```
Ex 2
```c
#include <iostream>
#include <string>

int main() {
    std::string foods[100];
    int count = 0;

    std::cout << "Enter foods (type 'q' to quit):\n";
    std::cin.ignore();  // flush buffer for getline

    while (count < 100) {
        std::cout << "Enter food " << count + 1 << ": ";
        std::getline(std::cin, foods[count]);

        if (foods[count] == "q") break;

        count++;
    }

    std::cout << "\n─── Your Foods ───\n";
    for (int i = 0; i < count; i++) {
        std::cout << i + 1 << ". " << foods[i] << "\n";
    }

    std::cout << "Total: " << count << " foods\n";

    return 0;
}
```


### 2d array
```c

#include <iostream>
#include <string>

int main() {
    // ─── DECLARATION ─────────────────────────────────────────────────────────
    // rows x cols
    int matrix[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    // ─── ACCESS ──────────────────────────────────────────────────────────────
    std::cout << matrix[0][0] << "\n";  // 1 — row 0, col 0
    std::cout << matrix[1][1] << "\n";  // 5 — row 1, col 1
    std::cout << matrix[2][2] << "\n";  // 9 — row 2, col 2

    // ─── PRINT ALL ───────────────────────────────────────────────────────────
    std::cout << "\n─── Matrix ───\n";
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            std::cout << matrix[row][col] << " ";
        }
        std::cout << "\n";
    }

    // ─── MODIFY ──────────────────────────────────────────────────────────────
    matrix[0][0] = 99;
    std::cout << "\nmodified [0][0]: " << matrix[0][0] << "\n";

    // ─── STRING 2D ARRAY ─────────────────────────────────────────────────────
    std::string grid[2][3] = {
        {"apple",  "banana", "cherry"},
        {"mango",  "grape",  "melon"}
    };

    std::cout << "\n─── Fruit Grid ───\n";
    for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 3; col++) {
            std::cout << grid[row][col] << " ";
        }
        std::cout << "\n";
    }

    // ─── USER INPUT INTO 2D ARRAY ────────────────────────────────────────────
    int rows = 2, cols = 3;
    int table[2][3];

    std::cout << "\n─── Enter " << rows * cols << " numbers ───\n";
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            std::cout << "Enter [" << row << "][" << col << "]: ";
            std::cin >> table[row][col];
        }
    }

    std::cout << "\n─── Your Table ───\n";
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            std::cout << table[row][col] << " ";
        }
        std::cout << "\n";
    }


  std::string cars[][3] = {
        {"Mustang",   "Escape",   "F-150"},
        {"Corvette",  "Equinox",  "Silverado"},
        {"Challenger","Durango",  "Ram 1500"}
    };

    int rows_s    = sizeof(cars) / sizeof(cars[0]);
    int columns_s = sizeof(cars[0]) / sizeof(cars[0][0]);

    std::cout << "Rows: "    << rows_s    << "\n";
    std::cout << "Columns: " << columns_s << "\n";

    std::cout << "\n─── Cars ───\n";
    for (int row = 0; row < rows_s; row++) {
        for (int col = 0; col < columns_s; col++) {
            std::cout << cars[row][col] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}
```

#### Quiz game
```c
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // std::shuffle
#include <random>    // std::mt19937

// ─── QUESTION ────────────────────────────────────────────────────────────────
struct Question {
    std::string question;
    std::vector<std::string> options;
    int correctIndex; // 0-based index of correct answer
};

// ─── PRINT QUESTION ──────────────────────────────────────────────────────────
void printQuestion(Question& q, int num) {
    std::cout << "\nQ" << num << ". " << q.question << "\n";
    for (int i = 0; i < (int)q.options.size(); i++) {
        std::cout << "  " << i + 1 << ". " << q.options[i] << "\n";
    }
}

int main() {
    // ─── QUESTIONS ───────────────────────────────────────────────────────────
    std::vector<Question> questions = {
        {
            "What is the capital of France?",
            {"Berlin", "Madrid", "Paris", "Rome"},
            2
        },
        {
            "Which language is used for web styling?",
            {"Python", "CSS", "Java", "C++"},
            1
        },
        {
            "What does CPU stand for?",
            {"Central Processing Unit", "Central Program Utility", "Computer Personal Unit", "Core Processing Unit"},
            0
        },
        {
            "Which data structure uses LIFO?",
            {"Queue", "Array", "Stack", "LinkedList"},
            2
        },
        {
            "What is 2^10?",
            {"512", "1024", "2048", "256"},
            1
        },
        {
            "Which of these is not a programming language?",
            {"Rust", "Swift", "Photoshop", "Go"},
            2
        },
        {
            "What does RAM stand for?",
            {"Read Access Memory", "Random Access Memory", "Run Access Memory", "Random Array Memory"},
            1
        },
        {
            "Which symbol is used for single line comments in C++?",
            {"#", "//", "/*", "--"},
            1
        },
    };

    // ─── SHUFFLE QUESTIONS ───────────────────────────────────────────────────
    std::mt19937 rng(std::random_device{}());
    std::shuffle(questions.begin(), questions.end(), rng);

    // ─── GAME START ──────────────────────────────────────────────────────────
    std::string playerName;
    std::cout << "═══ C++ Quiz Game ═══\n";
    std::cout << "Enter your name: ";
    std::getline(std::cin, playerName);
    std::cout << "\nWelcome " << playerName << "! Answer each question (1-4)\n";
    std::cout << "Type 'q' to quit early\n";
    std::cout << std::string(40, '-') << "\n";

    int score    = 0;
    int answered = 0;

    for (int i = 0; i < (int)questions.size(); i++) {
        printQuestion(questions[i], i + 1);

        std::string input;
        std::cout << "Your answer: ";
        std::cin >> input;

        if (input == "q") {
            std::cout << "Quitting early...\n";
            break;
        }

        int answer = std::stoi(input) - 1; // convert to 0-based

        if (answer < 0 || answer > 3) {
            std::cout << "Invalid choice — skipping\n";
            continue;
        }

        answered++;

        if (answer == questions[i].correctIndex) {
            std::cout << "✓ Correct!\n";
            score++;
        } else {
            std::cout << "✗ Wrong! Answer was: "
                      << questions[i].options[questions[i].correctIndex] << "\n";
        }

        std::cout << "Score: " << score << "/" << answered << "\n";
    }

    // ─── RESULTS ─────────────────────────────────────────────────────────────
    std::cout << "\n" << std::string(40, '=') << "\n";
    std::cout << "─── Final Results for " << playerName << " ───\n";
    std::cout << "Score:    " << score << "/" << answered << "\n";

    double percent = answered > 0 ? (double)score / answered * 100 : 0;
    std::cout << "Percent:  " << percent << "%\n";

    if      (percent == 100) std::cout << "Rating:   Perfect! 🎉\n";
    else if (percent >= 80)  std::cout << "Rating:   Excellent!\n";
    else if (percent >= 60)  std::cout << "Rating:   Good!\n";
    else if (percent >= 40)  std::cout << "Rating:   Keep practicing!\n";
    else                     std::cout << "Rating:   Keep studying!\n";

    return 0;
}
```


### Memory address and pointer
```c
#include <iostream>

int main() {
    // ─── MEMORY ADDRESS ──────────────────────────────────────────────────────
    // every variable is stored somewhere in memory
    // & is the "address-of" operator — gives you the memory address

    int age = 25;
    std::cout << "value:   " << age  << "\n";   // 25
    std::cout << "address: " << &age << "\n";   // 0x7ffee4b1a8bc (example)

    std::string name = "jude";
    std::cout << "value:   " << name  << "\n";  // jude
    std::cout << "address: " << &name << "\n";  // 0x7ffee4b1a8a0 (example)

    // each variable has a DIFFERENT address
    int x = 10;
    int y = 20;
    std::cout << "x address: " << &x << "\n";   // different
    std::cout << "y address: " << &y << "\n";   // different

    // ─── POINTERS ────────────────────────────────────────────────────────────
    // a pointer is a variable that STORES a memory address
    // declared with * after the type
    // think of it as: "this variable points to where something lives"

    int  num     = 42;
    int* ptr     = &num;   // ptr stores the ADDRESS of num

    std::cout << "\n─── Pointer Basics ───\n";
    std::cout << "num value:      " << num  << "\n";  // 42      — the value
    std::cout << "num address:    " << &num << "\n";  // 0x...   — address of num
    std::cout << "ptr value:      " << ptr  << "\n";  // 0x...   — ptr holds the address
    std::cout << "ptr address:    " << &ptr << "\n";  // 0x...   — address of ptr itself
    std::cout << "ptr deref (*):  " << *ptr << "\n";  // 42      — go to address, get value

    // * has two meanings:
    // 1. in declaration  → int* ptr  = declares a pointer
    // 2. on a pointer    → *ptr      = dereference (get value at address)

    // ─── MODIFY VALUE VIA POINTER ────────────────────────────────────────────
    *ptr = 99;  // go to the address ptr points to, change the value there
    std::cout << "\nafter *ptr = 99:\n";
    std::cout << "num: " << num  << "\n";  // 99 — num changed too! same address
    std::cout << "ptr: " << *ptr << "\n";  // 99

    // ─── NULL POINTER ────────────────────────────────────────────────────────
    // a pointer that points to nothing — always initialize pointers
    int* nullPtr = nullptr;
    std::cout << "\nnullptr: " << nullPtr << "\n";  // 0

    // NEVER dereference a null pointer — it will crash
    // *nullPtr = 5;  // segfault!

    // always check before using
    if (nullPtr != nullptr) {
        std::cout << *nullPtr << "\n";
    } else {
        std::cout << "pointer is null — safe!\n";
    }

    // ─── POINTER TO DIFFERENT TYPES ──────────────────────────────────────────
    double  price    = 9.99;
    double* pricePtr = &price;
    std::cout << "\ndouble pointer: " << *pricePtr << "\n";  // 9.99

    std::string  food    = "pizza";
    std::string* foodPtr = &food;
    std::cout << "string pointer: " << *foodPtr << "\n";     // pizza

    // ─── POINTER ARITHMETIC ──────────────────────────────────────────────────
    // pointers can move through memory — useful for arrays
    int arr[] = {10, 20, 30, 40, 50};
    int* arrPtr = arr;  // array name IS already a pointer to first element

    std::cout << "\n─── Pointer Arithmetic ───\n";
    std::cout << "arr[0]: " << *arrPtr       << "\n";  // 10
    std::cout << "arr[1]: " << *(arrPtr + 1) << "\n";  // 20
    std::cout << "arr[2]: " << *(arrPtr + 2) << "\n";  // 30

    // walking through array with pointer
    std::cout << "\nwalk array with pointer:\n";
    for (int i = 0; i < 5; i++) {
        std::cout << *(arrPtr + i) << " ";
    }
    std::cout << "\n";

    // ─── PASS POINTER TO FUNCTION ────────────────────────────────────────────
    // passing a pointer lets the function modify the original variable
    auto doubleIt = [](int* p) {
        *p = *p * 2;  // modify value at the address
    };

    int val = 5;
    std::cout << "\nbefore doubleIt: " << val << "\n";  // 5
    doubleIt(&val);
    std::cout << "after doubleIt:  " << val << "\n";   // 10

    return 0;
}
```

### Pass by value vs reference
```c
#include <iostream>
#include <string>

// ─── PASS BY VALUE ───────────────────────────────────────────────────────────
// a COPY of the variable is made
// changes inside the function do NOT affect the original
void doubleByValue(int x) {
    x = x * 2;  // only modifies the copy
    std::cout << "inside doubleByValue: " << x << "\n";
}

// ─── PASS BY REFERENCE ───────────────────────────────────────────────────────
// NO copy is made — function works on the ORIGINAL variable
// & in parameter means "reference to"
void doubleByReference(int& x) {
    x = x * 2;  // modifies the original
    std::cout << "inside doubleByRef:   " << x << "\n";
}

// ─── PASS BY POINTER ─────────────────────────────────────────────────────────
// passes the memory address — also modifies original
// older C style, prefer reference in modern C++
void doubleByPointer(int* x) {
    *x = *x * 2;  // dereference and modify
    std::cout << "inside doubleByPtr:   " << *x << "\n";
}

// ─── SWAP EXAMPLES ───────────────────────────────────────────────────────────
// by value — does NOT swap originals
void swapByValue(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
    // originals unchanged
}

// by reference — DOES swap originals
void swapByReference(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// ─── CONST REFERENCE ─────────────────────────────────────────────────────────
// read only — no copy made but cannot modify
// best for large objects like strings/vectors you dont want to copy
void printName(const std::string& name) {
    // name = "other";  // error — cant modify const ref
    std::cout << "name: " << name << "\n";
}

int main() {
    // ─── VALUE VS REFERENCE ──────────────────────────────────────────────────
    int num = 10;

    std::cout << "─── Pass by Value ───\n";
    std::cout << "before: " << num << "\n";     // 10
    doubleByValue(num);
    std::cout << "after:  " << num << "\n";     // 10 — unchanged

    std::cout << "\n─── Pass by Reference ───\n";
    std::cout << "before: " << num << "\n";     // 10
    doubleByReference(num);
    std::cout << "after:  " << num << "\n";     // 20 — changed

    std::cout << "\n─── Pass by Pointer ───\n";
    std::cout << "before: " << num << "\n";     // 20
    doubleByPointer(&num);
    std::cout << "after:  " << num << "\n";     // 40 — changed

    // ─── SWAP ────────────────────────────────────────────────────────────────
    int a = 5, b = 10;

    std::cout << "\n─── Swap by Value ───\n";
    std::cout << "before: a=" << a << " b=" << b << "\n";  // 5, 10
    swapByValue(a, b);
    std::cout << "after:  a=" << a << " b=" << b << "\n";  // 5, 10 — unchanged

    std::cout << "\n─── Swap by Reference ───\n";
    std::cout << "before: a=" << a << " b=" << b << "\n";  // 5, 10
    swapByReference(a, b);
    std::cout << "after:  a=" << a << " b=" << b << "\n";  // 10, 5 — swapped

    // ─── CONST REFERENCE ─────────────────────────────────────────────────────
    std::cout << "\n─── Const Reference ───\n";
    std::string name = "jude";
    printName(name);

    return 0;
}
```


### const parameters
```c
#include <iostream>
#include <string>
#include <vector>

// ─── CONST VALUE PARAMETER ───────────────────────────────────────────────────
// copy is made, const just prevents modifying the copy inside the function
// not very useful — rarely used
void printAge(const int age) {
    // age = 10;  // error — cannot modify const parameter
    std::cout << "age: " << age << "\n";
}

// ─── CONST REFERENCE PARAMETER ───────────────────────────────────────────────
// NO copy made + cannot modify original
// BEST practice for large types (string, vector, struct)
void printName(const std::string& name) {
    // name = "other";  // error — cannot modify
    std::cout << "name: " << name << "\n";
}

// ─── CONST POINTER PARAMETER ─────────────────────────────────────────────────
// cannot modify the VALUE being pointed to
void printValue(const int* ptr) {
    // *ptr = 99;  // error — cannot modify value
    std::cout << "value: " << *ptr << "\n";
}

// ─── POINTER CONST ───────────────────────────────────────────────────────────
// cannot change WHERE the pointer points but CAN change the value
void changeValue(int* const ptr) {
    *ptr = 99;   // ok — can change value
    // ptr = nullptr;  // error — cannot change address
}

// ─── CONST POINTER TO CONST ──────────────────────────────────────────────────
// cannot change the address OR the value — fully locked
void readOnly(const int* const ptr) {
    // *ptr  = 99;      // error
    // ptr   = nullptr; // error
    std::cout << "read only value: " << *ptr << "\n";
}

// ─── CONST VECTOR REFERENCE ──────────────────────────────────────────────────
// common pattern — pass large vector without copying, read only
void printVector(const std::vector<int>& v) {
    for (const int& x : v) {  // const in range loop too
        std::cout << x << " ";
    }
    std::cout << "\n";
}

// ─── WHY CONST REF BEATS VALUE FOR LARGE TYPES ───────────────────────────────
// bad  — makes a full copy of the entire vector (expensive)
void byValue(std::vector<int> v) {
    std::cout << "by value size: " << v.size() << "\n";
}

// good — no copy, read only (cheap)
void byConstRef(const std::vector<int>& v) {
    std::cout << "by const ref size: " << v.size() << "\n";
}

int main() {
    // ─── CONST VALUE ─────────────────────────────────────────────────────────
    std::cout << "─── Const Value ───\n";
    printAge(25);

    // ─── CONST REFERENCE ─────────────────────────────────────────────────────
    std::cout << "\n─── Const Reference ───\n";
    std::string name = "jude";
    printName(name);
    printName("inline string");  // works with literals too

    // ─── CONST POINTER ───────────────────────────────────────────────────────
    std::cout << "\n─── Const Pointer ───\n";
    int num = 42;
    printValue(&num);

    // ─── POINTER CONST ───────────────────────────────────────────────────────
    std::cout << "\n─── Pointer Const ───\n";
    std::cout << "before: " << num << "\n";  // 42
    changeValue(&num);
    std::cout << "after:  " << num << "\n";  // 99

    // ─── CONST POINTER TO CONST ──────────────────────────────────────────────
    std::cout << "\n─── Const Pointer to Const ───\n";
    readOnly(&num);

    // ─── CONST VECTOR ────────────────────────────────────────────────────────
    std::cout << "\n─── Const Vector Reference ───\n";
    std::vector<int> v = {1, 2, 3, 4, 5};
    printVector(v);
    byValue(v);
    byConstRef(v);

    return 0;
}
```
The 4 const combinations:
```c
const int* ptr        // can't modify VALUE  — can change address
int* const ptr        // can't modify ADDRESS — can change value
const int* const ptr  // can't modify EITHER  — fully locked
int* ptr              // can modify both      — no restriction
```
### Rule of thumb
- passing int, double, bool, char  → pass by value
- passing string, vector, struct   → pass by const reference
- need to modify original          → pass by reference
- need nullptr as valid state      → pass by pointer


### Luhn
```c
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // std::reverse

// ─── LUHN ALGORITHM ──────────────────────────────────────────────────────────
// industry standard formula for validating credit card numbers
bool luhnCheck(const std::string& number) {
    int sum     = 0;
    bool double_ = false;

    // traverse from right to left
    for (int i = number.size() - 1; i >= 0; i--) {
        int digit = number[i] - '0';  // convert char to int

        if (double_) {
            digit *= 2;
            if (digit > 9) digit -= 9;  // if result > 9, subtract 9
        }

        sum     += digit;
        double_  = !double_;  // alternate every digit
    }

    return sum % 10 == 0;  // valid if divisible by 10
}

// ─── STRIP SPACES AND DASHES ─────────────────────────────────────────────────
std::string sanitize(const std::string& input) {
    std::string result;
    for (char c : input) {
        if (c != ' ' && c != '-') result += c;
    }
    return result;
}

// ─── VALIDATE ONLY DIGITS ────────────────────────────────────────────────────
bool isAllDigits(const std::string& number) {
    for (char c : number) {
        if (!isdigit(c)) return false;
    }
    return true;
}

// ─── DETECT CARD TYPE ────────────────────────────────────────────────────────
std::string detectCardType(const std::string& number) {
    int len = number.size();

    // visa — starts with 4, length 13 or 16
    if (number[0] == '4' && (len == 13 || len == 16))
        return "Visa";

    // mastercard — starts with 51-55 or 2221-2720, length 16
    if (len == 16) {
        int prefix2 = std::stoi(number.substr(0, 2));
        int prefix4 = std::stoi(number.substr(0, 4));
        if ((prefix2 >= 51 && prefix2 <= 55) ||
            (prefix4 >= 2221 && prefix4 <= 2720))
            return "Mastercard";
    }

    // amex — starts with 34 or 37, length 15
    if (len == 15) {
        std::string prefix2 = number.substr(0, 2);
        if (prefix2 == "34" || prefix2 == "37")
            return "American Express";
    }

    // discover — starts with 6011 or 65, length 16
    if (len == 16) {
        std::string prefix4 = number.substr(0, 4);
        std::string prefix2 = number.substr(0, 2);
        if (prefix4 == "6011" || prefix2 == "65")
            return "Discover";
    }

    return "Unknown";
}

// ─── MASK CARD NUMBER ────────────────────────────────────────────────────────
// show only last 4 digits: **** **** **** 1234
std::string maskNumber(const std::string& number) {
    std::string masked = "";
    int len = number.size();

    for (int i = 0; i < len - 4; i++) {
        if (i > 0 && i % 4 == 0) masked += " ";
        masked += "*";
    }
    masked += " " + number.substr(len - 4);
    return masked;
}

// ─── VALIDATE EXPIRY ─────────────────────────────────────────────────────────
bool validateExpiry(const std::string& expiry) {
    // format MM/YY
    if (expiry.size() != 5 || expiry[2] != '/') return false;

    int month = std::stoi(expiry.substr(0, 2));
    int year  = std::stoi(expiry.substr(3, 2)) + 2000;

    if (month < 1 || month > 12) return false;

    // get current date
    time_t now = time(0);
    tm*    t   = localtime(&now);
    int curYear  = t->tm_year + 1900;
    int curMonth = t->tm_mon  + 1;

    if (year < curYear) return false;
    if (year == curYear && month < curMonth) return false;

    return true;
}

// ─── VALIDATE CVV ────────────────────────────────────────────────────────────
bool validateCVV(const std::string& cvv, const std::string& cardType) {
    if (!isAllDigits(cvv)) return false;
    if (cardType == "American Express") return cvv.size() == 4;
    return cvv.size() == 3;
}

// ─── PRINT RESULT ────────────────────────────────────────────────────────────
void printResult(bool valid, const std::string& message) {
    std::cout << (valid ? "✓ " : "✗ ") << message << "\n";
}

int main() {
    std::cout << "═══ Credit Card Validator ═══\n\n";

    while (true) {
        // ─── CARD NUMBER ─────────────────────────────────────────────────────
        std::string input;
        std::cout << "Enter card number (or 'q' to quit): ";
        std::getline(std::cin, input);

        if (input == "q") break;

        std::string number = sanitize(input);

        std::cout << "\n─── Validation Results ───\n";

        // digits only check
        if (!isAllDigits(number)) {
            printResult(false, "Invalid — contains non-digit characters");
            std::cout << "\n";
            continue;
        }

        // length check
        bool validLength = (number.size() == 13 ||
                            number.size() == 15 ||
                            number.size() == 16);
        printResult(validLength, "Length (" + std::to_string(number.size()) + " digits)");

        // card type
        std::string cardType = detectCardType(number);
        std::cout << "  Card Type:  " << cardType << "\n";

        // masked number
        std::cout << "  Number:     " << maskNumber(number) << "\n";

        // luhn check
        bool luhn = luhnCheck(number);
        printResult(luhn, "Luhn algorithm check");

        // ─── EXPIRY ──────────────────────────────────────────────────────────
        std::string expiry;
        std::cout << "Enter expiry (MM/YY): ";
        std::getline(std::cin, expiry);

        bool validExpiry = validateExpiry(expiry);
        printResult(validExpiry, "Expiry date");

        // ─── CVV ─────────────────────────────────────────────────────────────
        std::string cvv;
        std::cout << "Enter CVV: ";
        std::getline(std::cin, cvv);

        bool validCVV = validateCVV(cvv, cardType);
        printResult(validCVV, "CVV (" + std::to_string(cvv.size()) + " digits)");

        // ─── FINAL VERDICT ───────────────────────────────────────────────────
        std::cout << "\n";
        if (validLength && luhn && validExpiry && validCVV) {
            std::cout << "✓ CARD IS VALID\n";
        } else {
            std::cout << "✗ CARD IS INVALID\n";
        }
        std::cout << std::string(40, '-') << "\n\n";
    }

    return 0;
}
```



Test VisaCard (NOAUTH_INTERNATIONAL)

    4556 0527 0417 2643
    cvv: 899
    Expiry: 01/29

## Luhn Algorithm

---

### The 5 Steps

**Step 1 — Double every second digit from right to left**
```
6  0  1  1  0  0  0  9  9  0  1  3  9  4  2  4
   ↑     ↑     ↑     ↑     ↑     ↑     ↑     ↑
   x2    x2    x2    x2    x2    x2    x2    x2

original: 6  0  1  1  0  0  0  9  9  0  1  3  9  4  2  4
doubled:  12 0  2  1  0  0  0  9  18 0  2  3  18 4  4  4
```

If doubling gives a 2-digit number — split and add the digits:
```
12 → 1+2 = 3
18 → 1+8 = 9
18 → 1+8 = 9
```

So doubled row becomes:
```
3  0  2  1  0  0  0  9  9  0  2  3  9  4  4  4
```

---

**Step 2 — Add all the doubled digits**
```
3+0+2+1+0+0+0+9+9+0+2+3+9+4+4+4 = 29
```

---

**Step 3 — Add all the odd position digits (untouched, from right)**
```
0+9+0+3+0+0+9+1 = 21
```

---

**Step 4 — Sum results from steps 2 and 3**
```
29 + 21 = 50
```

---

**Step 5 — If divisible by 10 → valid**
```
50 % 10 = 0  ✓ VALID
```

---

### In code

```cpp
bool luhnCheck(const std::string& number) {
    int sum      = 0;
    bool double_ = false;

    for (int i = number.size() - 1; i >= 0; i--) {
        int digit = number[i] - '0';

        if (double_) {
            digit *= 2;
            if (digit > 9) digit -= 9;  // same as splitting: 18-9=9, 12-9=3
        }

        sum    += digit;
        double_ = !double_;
    }

    return sum % 10 == 0;
}
```

### digit -= 9 shortcut

```
12 → 1+2 = 3  ==  12-9 = 3  ✓
18 → 1+8 = 9  ==  18-9 = 9  ✓
16 → 1+6 = 7  ==  16-9 = 7  ✓
```


### Pointers, dereference and address
```c
#include <iostream>
#include <string>

int main() {
    // ─── BASICS ──────────────────────────────────────────────────────────────
    int age  = 25;
    int* ptr = &age;  // ptr stores the ADDRESS of age

    std::cout << "─── Basics ───\n";
    std::cout << "age:         " << age  << "\n";  // 25        — value
    std::cout << "&age:        " << &age << "\n";  // 0x7fee... — address of age
    std::cout << "ptr:         " << ptr  << "\n";  // 0x7fee... — ptr holds address
    std::cout << "&ptr:        " << &ptr << "\n";  // 0x7fef... — address of ptr itself
    std::cout << "*ptr:        " << *ptr << "\n";  // 25        — dereference: value at address

    // ─── DEREFERENCE ─────────────────────────────────────────────────────────
    // * on a pointer = go to that address and get/set the value
    std::cout << "\n─── Dereference ───\n";
    *ptr = 99;  // go to address ptr points to, change value there
    std::cout << "after *ptr = 99:\n";
    std::cout << "age:  " << age  << "\n";  // 99 — original changed
    std::cout << "*ptr: " << *ptr << "\n";  // 99 — same address same value

    // ─── MULTIPLE POINTERS TO SAME ADDRESS ───────────────────────────────────
    std::cout << "\n─── Multiple Pointers ───\n";
    int  num  = 10;
    int* ptr1 = &num;
    int* ptr2 = &num;  // two pointers, same address

    std::cout << "num:   " << num   << "\n";  // 10
    std::cout << "*ptr1: " << *ptr1 << "\n";  // 10
    std::cout << "*ptr2: " << *ptr2 << "\n";  // 10

    *ptr1 = 50;  // change via ptr1
    std::cout << "after *ptr1 = 50:\n";
    std::cout << "num:   " << num   << "\n";  // 50 — all reflect change
    std::cout << "*ptr1: " << *ptr1 << "\n";  // 50
    std::cout << "*ptr2: " << *ptr2 << "\n";  // 50

    // ─── POINTER TO POINTER ───────────────────────────────────────────────────
    std::cout << "\n─── Pointer to Pointer ───\n";
    int   val   = 100;
    int*  p     = &val;   // pointer to int
    int** pp    = &p;     // pointer to pointer to int

    std::cout << "val:   " << val   << "\n";  // 100      — value
    std::cout << "p:     " << p     << "\n";  // 0x7fee.. — address of val
    std::cout << "*p:    " << *p    << "\n";  // 100      — value at p
    std::cout << "pp:    " << pp    << "\n";  // 0x7fef.. — address of p
    std::cout << "*pp:   " << *pp   << "\n";  // 0x7fee.. — address of val (same as p)
    std::cout << "**pp:  " << **pp  << "\n";  // 100      — double deref = value

    // ─── POINTER ARITHMETIC ───────────────────────────────────────────────────
    std::cout << "\n─── Pointer Arithmetic ───\n";
    int arr[] = {10, 20, 30, 40, 50};
    int* aptr = arr;  // points to first element

    std::cout << "aptr:       " << aptr       << "\n";  // address of arr[0]
    std::cout << "aptr + 1:   " << aptr + 1   << "\n";  // address of arr[1] (+4 bytes)
    std::cout << "aptr + 2:   " << aptr + 2   << "\n";  // address of arr[2] (+8 bytes)

    std::cout << "*aptr:      " << *aptr       << "\n";  // 10
    std::cout << "*(aptr+1):  " << *(aptr + 1) << "\n";  // 20
    std::cout << "*(aptr+2):  " << *(aptr + 2) << "\n";  // 30

    // walk array with pointer
    std::cout << "\nwalk with pointer:\n";
    for (int i = 0; i < 5; i++) {
        std::cout << "arr[" << i << "] "
                  << "address: " << (aptr + i)
                  << "  value: " << *(aptr + i) << "\n";
    }

    // ─── NULL POINTER ─────────────────────────────────────────────────────────
    std::cout << "\n─── Null Pointer ───\n";
    int* null_ptr = nullptr;
    std::cout << "null_ptr: " << null_ptr << "\n";  // 0

    if (null_ptr == nullptr) {
        std::cout << "pointer is null — do not dereference!\n";
    }
    // *null_ptr = 5;  // NEVER do this — segfault crash

    // ─── CONST POINTER ────────────────────────────────────────────────────────
    std::cout << "\n─── Const Pointer ───\n";
    int        x  = 10;
    int        y  = 20;
    const int* cp = &x;   // pointer to const — cant change value
    int* const pc = &x;   // const pointer    — cant change address

    // *cp = 99;  // error — cant modify value
    cp = &y;     // ok    — can change address

    *pc = 99;    // ok    — can change value
    // pc = &y;  // error — cant change address

    std::cout << "x after *pc = 99: " << x << "\n";  // 99

    return 0;
}
```

### Mental model
VARIABLE          POINTER            POINTER TO POINTER
int val = 100     int* p = &val      int** pp = &p

┌─────────┐       ┌─────────────┐    ┌─────────────┐
│   100   │◄──────│  0x7fee...  │◄───│  0x7fef...  │
└─────────┘       └─────────────┘    └─────────────┘
0x7fee...         0x7fef...          0x7ff0...

val  = 100        p   = 0x7fee...    pp  = 0x7fef...
&val = 0x7fee...  *p  = 100          *pp = 0x7fee...
                  &p  = 0x7fef...    **pp= 100

### Null pointer
```c
#include <iostream>
#include <string>

int main() {
    // ─── WHAT IS A NULL POINTER ───────────────────────────────────────────────
    // a pointer that points to NOTHING
    // it has no valid memory address
    // used to indicate a pointer is not yet assigned or is empty

    int* ptr = nullptr;  // nullptr is the modern C++ way (C++11+)
    // int* ptr = NULL;  // old C style — avoid in modern C++
    // int* ptr = 0;     // also works but nullptr is clearer

    std::cout << "ptr value:   " << ptr << "\n";  // 0 — nullptr prints as 0

    // ─── WHY NULL POINTERS EXIST ─────────────────────────────────────────────
    // 1. safe initialization — uninitialized pointers hold garbage addresses
    // 2. signals "no value" — like returning nullptr from a search function
    // 3. marks end of data structures — linked lists, trees end with nullptr

    // DANGEROUS — uninitialized pointer holds garbage address
    // int* danger;
    // *danger = 5;  // undefined behavior — could crash or corrupt memory

    // SAFE — always initialize pointers
    int* safe = nullptr;
    // now we know it points to nothing until we assign it

    // ─── ALWAYS CHECK BEFORE DEREFERENCING ───────────────────────────────────
    // dereferencing nullptr is undefined behavior — crash / segfault
    // ALWAYS check if pointer is null before using it

    if (ptr == nullptr) {
        std::cout << "ptr is null — cannot dereference\n";
    }

    // shorter way to check — nullptr is falsy
    if (!ptr) {
        std::cout << "ptr is null (falsy check)\n";
    }

    // ─── ASSIGNING AFTER NULL ─────────────────────────────────────────────────
    int age = 25;
    ptr = &age;  // now ptr points to something valid

    if (ptr != nullptr) {
        std::cout << "ptr is valid — value: " << *ptr << "\n";  // 25
    }

    // ─── RESET TO NULL AFTER USE ──────────────────────────────────────────────
    // after you're done with a pointer, set it back to nullptr
    // prevents accidental use of a dangling pointer
    ptr = nullptr;
    std::cout << "ptr reset to null: " << ptr << "\n";  // 0

    // ─── NULL POINTER IN FUNCTIONS ────────────────────────────────────────────
    // common pattern — return nullptr to signal "not found" or "failed"
    auto findEven = [](int arr[], int size) -> int* {
        for (int i = 0; i < size; i++) {
            if (arr[i] % 2 == 0) return &arr[i];  // found — return address
        }
        return nullptr;  // not found — return null
    };

    int numbers[]  = {1, 3, 5, 4, 7};
    int* evenFound = findEven(numbers, 5);

    if (evenFound != nullptr) {
        std::cout << "found even number: " << *evenFound << "\n";  // 4
    } else {
        std::cout << "no even number found\n";
    }

    // test with no even numbers
    int odds[]      = {1, 3, 5, 7, 9};
    int* noEven     = findEven(odds, 5);

    if (noEven != nullptr) {
        std::cout << "found even: " << *noEven << "\n";
    } else {
        std::cout << "no even number found\n";  // this runs
    }

    // ─── NULLPTR VS NULL VS 0 ────────────────────────────────────────────────
    // nullptr — type safe, only converts to pointer types (use this)
    // NULL    — just #define NULL 0, can cause ambiguity
    // 0       — integer, compiler might pick wrong overload

    // example of ambiguity NULL causes:
    // void foo(int x)   { std::cout << "int\n"; }
    // void foo(int* x)  { std::cout << "pointer\n"; }
    // foo(NULL);     // ambiguous — could call either
    // foo(nullptr);  // always calls pointer version

    // ─── COMMON NULL POINTER MISTAKES ────────────────────────────────────────
    std::cout << "\n─── Common Mistakes ───\n";

    // MISTAKE 1 — forgetting to check before dereferencing
    int* p1 = nullptr;
    // *p1 = 5;  // CRASH — always check first
    if (p1) *p1 = 5;  // safe — only runs if not null
    std::cout << "p1 check passed safely\n";

    // MISTAKE 2 — dangling pointer (pointing to freed/out-of-scope memory)
    int* p2 = nullptr;
    {
        int temp = 42;
        p2 = &temp;
        std::cout << "inside scope *p2: " << *p2 << "\n";  // 42 — valid here
    }
    // temp is now destroyed — p2 is a dangling pointer
    // *p2 = 10;  // UNDEFINED BEHAVIOR — set to null after scope ends
    p2 = nullptr;  // always reset after variable goes out of scope
    std::cout << "p2 reset after scope: safe\n";

    // MISTAKE 3 — not resetting after delete (dynamic memory)
    int* p3 = new int(100);  // allocate on heap
    std::cout << "*p3 before delete: " << *p3 << "\n";  // 100
    delete p3;      // free the memory
    p3 = nullptr;   // ALWAYS set to null after delete
    // *p3 = 5;     // would be undefined behavior without nullptr reset
    if (!p3) std::cout << "p3 safely reset after delete\n";

    return 0;
}
```

### Rules to never break
1. always initialize pointers   → int* p = nullptr
2. always check before use      → if (p) { *p = 5; }
3. always reset after delete    → delete p; p = nullptr;
4. always reset after scope     → p = nullptr after variable dies
5. use nullptr not NULL or 0    → type safe, no ambiguity


#### Tic tac toe
```c
#include <iostream>
#include <string>
#include <vector>

// ─── BOARD ───────────────────────────────────────────────────────────────────
char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

// ─── PRINT BOARD ─────────────────────────────────────────────────────────────
void printBoard() {
    std::cout << "\n";
    for (int row = 0; row < 3; row++) {
        std::cout << " ";
        for (int col = 0; col < 3; col++) {
            std::cout << board[row][col];
            if (col < 2) std::cout << " | ";
        }
        std::cout << "\n";
        if (row < 2) std::cout << "---+---+---\n";
    }
    std::cout << "\n";
}

// ─── RESET BOARD ─────────────────────────────────────────────────────────────
void resetBoard() {
    char num = '1';
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            board[row][col] = num++;
        }
    }
}

// ─── PLACE MARKER ────────────────────────────────────────────────────────────
bool placeMarker(int pos, char marker) {
    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;

    // check if cell is already taken
    if (board[row][col] == 'X' || board[row][col] == 'O') {
        std::cout << "Cell already taken — try again\n";
        return false;
    }

    board[row][col] = marker;
    return true;
}

// ─── CHECK WIN ───────────────────────────────────────────────────────────────
bool checkWin(char marker) {
    // check rows
    for (int row = 0; row < 3; row++) {
        if (board[row][0] == marker &&
            board[row][1] == marker &&
            board[row][2] == marker) return true;
    }

    // check columns
    for (int col = 0; col < 3; col++) {
        if (board[0][col] == marker &&
            board[1][col] == marker &&
            board[2][col] == marker) return true;
    }

    // check diagonals
    if (board[0][0] == marker &&
        board[1][1] == marker &&
        board[2][2] == marker) return true;

    if (board[0][2] == marker &&
        board[1][1] == marker &&
        board[2][0] == marker) return true;

    return false;
}

// ─── CHECK DRAW ──────────────────────────────────────────────────────────────
bool checkDraw() {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            // if any cell still has a number it's not a draw
            if (board[row][col] != 'X' && board[row][col] != 'O') {
                return false;
            }
        }
    }
    return true;
}

// ─── PLAY GAME ───────────────────────────────────────────────────────────────
void playGame(const std::string& p1, const std::string& p2) {
    char markers[2] = {'X', 'O'};
    std::string players[2] = {p1, p2};
    int turn = 0;

    while (true) {
        printBoard();

        std::string& currentPlayer = players[turn % 2];
        char         currentMarker = markers[turn % 2];

        std::cout << currentPlayer << " (" << currentMarker << ") — choose position (1-9): ";

        int pos;
        std::cin >> pos;

        // validate input
        if (pos < 1 || pos > 9) {
            std::cout << "Invalid position — enter 1 to 9\n";
            continue;
        }

        // place marker — retry if cell taken
        if (!placeMarker(pos, currentMarker)) continue;

        // check win
        if (checkWin(currentMarker)) {
            printBoard();
            std::cout << "🎉 " << currentPlayer << " wins!\n";
            return;
        }

        // check draw
        if (checkDraw()) {
            printBoard();
            std::cout << "It's a draw!\n";
            return;
        }

        turn++;
    }
}

// ─── MAIN ────────────────────────────────────────────────────────────────────
int main() {
    std::cout << "═══ Tic Tac Toe ═══\n\n";

    std::string p1, p2;
    std::cout << "Player 1 name: ";
    std::cin >> p1;
    std::cout << "Player 2 name: ";
    std::cin >> p2;

    while (true) {
        resetBoard();
        playGame(p1, p2);

        std::cout << "\nPlay again? (y/n): ";
        char again;
        std::cin >> again;
        if (again != 'y') break;
    }

    std::cout << "Thanks for playing!\n";
    return 0;
}
```


### tic tac toe 2
```c

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

// Declare some global variables
char board[3][3]; // Our game board
const char PLAYER = 'X'; // Set myself to be 'X'
const char COMPUTER = 'O'; // Set computer to be 'O'

void resetBoard(); // The first function, the "Board" will be a 2D character array
void printBoard(); // The second function
int checkFreeSpaces(); // The third function, returns 0 when the game is over, there is no spaces to move
void playerMove(); // The fourth function
void computerMove(); // The fifth function
char checkWinner(); // The sixth function
void printWinner(char); // The seventh function

int main()
{
    char winner = ' '; // Sets the winner to be empty as there is no winner for now
    char response;

    do
    {
        winner = ' ';
        response = ' ';
        resetBoard(); // Reset our board

        while(winner == ' ' && checkFreeSpaces() != 0)
        {
            printBoard(); // Print the board

            playerMove(); // Player move
            winner = checkWinner(); // Check if there is a winner
            if(winner != ' ' || checkFreeSpaces() == 0) // All places are occupied and no winner
            {
                break;
            }

            computerMove(); // Computer move
            winner = checkWinner(); // Check if there is a winner
            if(winner != ' ' || checkFreeSpaces() == 0) // All places are occupied and no winner
            {
                break;
            }
        }

        printBoard();
        printWinner(winner);

        printf("\nWould you like to play again? (Y/N): ");
        scanf("%c");
        scanf("%c", &response);
        response = toupper(response);
    } while (response == 'Y');
    
    printf("Thanks for playing!");

    return 0;
}

// resetBoard function
void resetBoard()
{
    for(int i = 0; i < 3; i++) // The outer for loop is for the row
    {
        for(int j = 0; j < 3; j++) // The inner for loop is for the column
        {
            board[i][j] = ' '; // Set the board to be empty
        }
    }
}

// printBoard function
void printBoard()
{
    printf(" %c | %c | %c ", board[0][0], board[0][1], board[0][2]);
    printf("\n---|---|---\n");
    printf(" %c | %c | %c ", board[1][0], board[1][1], board[1][2]);
    printf("\n---|---|---\n");
    printf(" %c | %c | %c ", board[2][0], board[2][1], board[2][2]);
    printf("\n");
}

// checkFreeSpaces function
int checkFreeSpaces()
{
    int freeSpaces = 9;

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] != ' ')
            {
                freeSpaces--;
                // Every time we found there is a non-free space, freeSpaces will decrease by 1
            }
        }
    }
    return freeSpaces;
}

// playerMove function
void playerMove()
{
    int x; // Row number
    int y; // Column number

    do
    {
        printf("Enter row #(1-3): "); // Ask the player to enter which row he wants to move to
        scanf("%d", &x);
        x--; // Remember that in C, the number starts from 0, so we need to decrease the number by 1

        printf("Enter column #(1-3): "); // Ask the player to enter which column he wants to move to
        scanf("%d", &y);
        y--; // Remember that in C, the number starts from 0, so we need to decrease the number by 1

        if(board[x][y] != ' ') // Check if the coordinates the user gives is occupied or not
        {
            printf("Invalid move!\n");
        }
        else
        {
            board[x][y] = PLAYER;
            break;
        }
    } while(board[x][y] != ' ');
}

// computerMove function
void computerMove()
{
    // Creates a seed based on current time
    srand(time(0));
    int x;
    int y;

    // Checks if we have any free spaces available
    if(checkFreeSpaces() > 0)
    {
        do
        {
        // Generates two random numbers between 0 and 2
            x = rand() % 3;
            y = rand() % 3;
        } while(board[x][y] != ' ');

        board[x][y] = COMPUTER;
    }
    else
    {
        printWinner(' '); // There is no winner
    }
}

// checkWinner function
char checkWinner()
{
    // Check rows
    for(int i = 0; i < 3; i++)
    {
        if(board[i][0] == board[i][1] && board[i][0] == board[i][2])
        // If they are all consistent, we have a winner
        {
            return board[i][0];
        }
    }

    // Check columns
    for(int i = 0; i < 3; i++)
    {
        if(board[0][i] == board[1][i] && board[0][i] == board[2][i])
        // If they are all consistent, we have a winner
        {
            return board[0][i];
        }
    }


    // Check diagonals
    if(board[0][0] == board[1][1] && board[0][0] == board[2][2])
    // If they are all consistent, we have a winner
    {
        return board[0][0];
    }

    if(board[0][2] == board[1][1] && board[0][2] == board[2][0])
    // If they are all consistent, we have a winner
    {
        return board[0][2];
    }

    return ' '; // If all conditions above are not fulfilled, then there is no winner now
}

void printWinner(char winner)
{
    if(winner == PLAYER)
    {
        printf("YOU WIN!");
    }
    else if(winner == COMPUTER)
    {
        printf("YOU LOSE!");
    }
    else
    {
        printf("IT'S A TIE!");
    }
}
```


### Dynamic memory
```c
#include <iostream>
#include <string>

int main() {
    // ─── STACK VS HEAP ────────────────────────────────────────────────────────
    // stack — automatic, fixed size, managed by compiler, fast
    //         variables destroyed when they go out of scope
    int stackVar = 10;  // lives on stack, auto destroyed

    // heap  — manual, flexible size, managed by YOU, slower
    //         lives until you explicitly delete it
    //         this is "dynamic memory"

    // ─── NEW — allocate on heap ───────────────────────────────────────────────
    int* ptr = new int;     // allocate single int on heap
    *ptr     = 42;          // assign value via dereference
    std::cout << "heap value:   " << *ptr << "\n";  // 42
    std::cout << "heap address: " << ptr  << "\n";  // 0x...

    // ─── DELETE — free heap memory ────────────────────────────────────────────
    // ALWAYS delete what you new — memory leak if you forget
    delete ptr;      // free the memory
    ptr = nullptr;   // reset to null — prevents dangling pointer

    // ─── NEW WITH INITIAL VALUE ───────────────────────────────────────────────
    int* age    = new int(25);          // allocate + initialize
    double* gpa = new double(3.95);     // allocate + initialize
    std::string* name = new std::string("jude");  // allocate + initialize

    std::cout << "\n─── Initialized ───\n";
    std::cout << "age:  " << *age  << "\n";  // 25
    std::cout << "gpa:  " << *gpa  << "\n";  // 3.95
    std::cout << "name: " << *name << "\n";  // jude

    delete age;
    delete gpa;
    delete name;
    age  = nullptr;
    gpa  = nullptr;
    name = nullptr;

    // ─── DYNAMIC ARRAY ────────────────────────────────────────────────────────
    // size decided at runtime — unlike regular arrays which need compile time size
    int size;
    std::cout << "\nHow many numbers? ";
    std::cin >> size;

    int* arr = new int[size];  // allocate array on heap

    for (int i = 0; i < size; i++) {
        std::cout << "Enter number " << i + 1 << ": ";
        std::cin >> arr[i];
    }

    std::cout << "\n─── Your Numbers ───\n";
    for (int i = 0; i < size; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";

    delete[] arr;   // delete ARRAY with [] — not just delete
    arr = nullptr;

    // ─── MEMORY LEAK EXAMPLE ─────────────────────────────────────────────────
    // what happens if you forget to delete
    // {
    //     int* leak = new int(99);
    //     // forgot to delete — memory is lost until program ends
    // }  // leak goes out of scope but heap memory stays allocated

    // ─── DYNAMIC 2D ARRAY ─────────────────────────────────────────────────────
    std::cout << "\n─── Dynamic 2D Array ───\n";
    int rows = 3, cols = 3;

    // allocate array of pointers (rows)
    int** matrix = new int*[rows];

    // allocate each row
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
    }

    // fill with values
    int val = 1;
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            matrix[row][col] = val++;
        }
    }

    // print
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            std::cout << matrix[row][col] << " ";
        }
        std::cout << "\n";
    }

    // delete — must delete each row first then the array of pointers
    for (int i = 0; i < rows; i++) {
        delete[] matrix[i];  // delete each row
    }
    delete[] matrix;         // delete array of pointers
    matrix = nullptr;

    // ─── NEW VS MALLOC ────────────────────────────────────────────────────────
    // new  — C++ way, calls constructor, throws exception on failure
    // malloc — C way, just allocates bytes, returns nullptr on failure
    // always use new in C++

    // ─── COMMON MISTAKES ─────────────────────────────────────────────────────
    std::cout << "\n─── Rules ───\n";

    // 1. delete what you new
    int* p1 = new int(10);
    delete p1;
    p1 = nullptr;
    std::cout << "1. deleted p1 safely\n";

    // 2. delete[] what you new[]
    int* p2 = new int[5];
    delete[] p2;
    p2 = nullptr;
    std::cout << "2. deleted p2[] safely\n";

    // 3. never delete twice — double free = crash
    int* p3 = new int(30);
    delete p3;
    p3 = nullptr;
    // delete p3;  // CRASH — already deleted
    std::cout << "3. p3 reset after delete — no double free\n";

    // 4. never dereference after delete
    int* p4 = new int(40);
    delete p4;
    p4 = nullptr;
    // *p4 = 5;  // CRASH — dangling pointer
    std::cout << "4. p4 not used after delete — safe\n";

    return 0;
}
```


### Recursion
```c
#include <iostream>
#include <string>

// ─── WHAT IS RECURSION ────────────────────────────────────────────────────────
// a function that calls ITSELF
// must have a BASE CASE — condition to stop, prevents infinite loop
// must have a RECURSIVE CASE — the function calling itself with smaller input

// ─── COUNTDOWN ───────────────────────────────────────────────────────────────
void countdown(int n) {
    if (n <= 0) {           // base case — stop here
        std::cout << "GO!\n";
        return;
    }
    std::cout << n << "...\n";
    countdown(n - 1);       // recursive case — call with smaller value
}

// ─── FACTORIAL ────────────────────────────────────────────────────────────────
// 5! = 5 * 4 * 3 * 2 * 1 = 120
int factorial(int n) {
    if (n <= 1) return 1;       // base case
    return n * factorial(n - 1); // recursive case
}

// ─── FIBONACCI ────────────────────────────────────────────────────────────────
// 0 1 1 2 3 5 8 13 21...
// each number is sum of the two before it
int fibonacci(int n) {
    if (n <= 0) return 0;       // base case 1
    if (n == 1) return 1;       // base case 2
    return fibonacci(n - 1) + fibonacci(n - 2);  // recursive case
}

// ─── SUM OF ARRAY ────────────────────────────────────────────────────────────
int sumArray(int arr[], int size) {
    if (size == 0) return 0;                        // base case
    return arr[0] + sumArray(arr + 1, size - 1);    // recursive case
}

// ─── POWER ───────────────────────────────────────────────────────────────────
// x^n = x * x^(n-1)
double power(double base, int exp) {
    if (exp == 0) return 1;                  // base case — anything^0 = 1
    if (exp < 0)  return 1 / power(base, -exp);  // handle negative exponent
    return base * power(base, exp - 1);     // recursive case
}

// ─── REVERSE STRING ──────────────────────────────────────────────────────────
std::string reverseString(const std::string& str) {
    if (str.empty()) return "";                              // base case
    return reverseString(str.substr(1)) + str[0];           // recursive case
}

// ─── BINARY SEARCH ───────────────────────────────────────────────────────────
int binarySearch(int arr[], int left, int right, int target) {
    if (left > right) return -1;  // base case — not found

    int mid = left + (right - left) / 2;

    if (arr[mid] == target) return mid;          // base case — found
    if (arr[mid] < target)                       // recursive case — search right
        return binarySearch(arr, mid + 1, right, target);
    return binarySearch(arr, left, mid - 1, target);  // recursive case — search left
}

// ─── PRINT DIGITS ────────────────────────────────────────────────────────────
// print each digit of a number
void printDigits(int n) {
    if (n < 10) {                   // base case — single digit
        std::cout << n << " ";
        return;
    }
    printDigits(n / 10);            // recursive case — print left digits first
    std::cout << n % 10 << " ";     // then print current digit
}

// ─── SUM OF DIGITS ───────────────────────────────────────────────────────────
int sumDigits(int n) {
    if (n < 10) return n;           // base case
    return n % 10 + sumDigits(n / 10);  // recursive case
}

// ─── FLATTEN ─────────────────────────────────────────────────────────────────
// print spaces to visualize recursion depth
void visualize(int n, int depth = 0) {
    std::string indent(depth * 2, ' ');  // indent by depth

    if (n <= 0) {
        std::cout << indent << "base case reached\n";
        return;
    }

    std::cout << indent << "visualize(" << n << ") called\n";
    visualize(n - 1, depth + 1);
    std::cout << indent << "visualize(" << n << ") returning\n";
}

int main() {
    // ─── COUNTDOWN ───────────────────────────────────────────────────────────
    std::cout << "─── Countdown ───\n";
    countdown(5);

    // ─── FACTORIAL ───────────────────────────────────────────────────────────
    std::cout << "\n─── Factorial ───\n";
    std::cout << "5!  = " << factorial(5)  << "\n";  // 120
    std::cout << "10! = " << factorial(10) << "\n";  // 3628800

    // ─── FIBONACCI ───────────────────────────────────────────────────────────
    std::cout << "\n─── Fibonacci ───\n";
    std::cout << "sequence: ";
    for (int i = 0; i < 10; i++) {
        std::cout << fibonacci(i) << " ";
    }
    std::cout << "\n";

    // ─── SUM ARRAY ───────────────────────────────────────────────────────────
    std::cout << "\n─── Sum Array ───\n";
    int arr[] = {1, 2, 3, 4, 5};
    std::cout << "sum: " << sumArray(arr, 5) << "\n";  // 15

    // ─── POWER ───────────────────────────────────────────────────────────────
    std::cout << "\n─── Power ───\n";
    std::cout << "2^10 = " << power(2, 10) << "\n";   // 1024
    std::cout << "3^4  = " << power(3, 4)  << "\n";   // 81
    std::cout << "2^-2 = " << power(2, -2) << "\n";   // 0.25

    // ─── REVERSE STRING ──────────────────────────────────────────────────────
    std::cout << "\n─── Reverse String ───\n";
    std::cout << reverseString("hello")   << "\n";  // olleh
    std::cout << reverseString("jude")    << "\n";  // eduj
    std::cout << reverseString("racecar") << "\n";  // racecar

    // ─── BINARY SEARCH ───────────────────────────────────────────────────────
    std::cout << "\n─── Binary Search ───\n";
    int sorted[] = {1, 3, 5, 7, 9, 11, 13, 15};
    int idx = binarySearch(sorted, 0, 7, 7);
    std::cout << "found 7 at index: " << idx << "\n";  // 3
    idx = binarySearch(sorted, 0, 7, 6);
    std::cout << "found 6 at index: " << idx << "\n";  // -1 not found

    // ─── PRINT DIGITS ────────────────────────────────────────────────────────
    std::cout << "\n─── Print Digits ───\n";
    std::cout << "digits of 12345: ";
    printDigits(12345);
    std::cout << "\n";

    // ─── SUM OF DIGITS ───────────────────────────────────────────────────────
    std::cout << "\n─── Sum of Digits ───\n";
    std::cout << "sum of 12345: " << sumDigits(12345) << "\n";  // 15
    std::cout << "sum of 999:   " << sumDigits(999)   << "\n";  // 27

    // ─── VISUALIZE CALL STACK ────────────────────────────────────────────────
    std::cout << "\n─── Visualize Call Stack ───\n";
    visualize(3);

    return 0;
}
```


### Function template
```c
#include <iostream>
#include <string>
#include <vector>

// ─── BASIC TEMPLATE ──────────────────────────────────────────────────────────
template <typename T>
T add(T a, T b) {
    return a + b;
}

// ─── MULTIPLE TYPE PARAMETERS ────────────────────────────────────────────────
template <typename T, typename U>
void display(T a, U b) {
    std::cout << a << " and " << b << "\n";
}

// ─── TEMPLATE WITH RETURN TYPE ───────────────────────────────────────────────
template <typename T>
T getMax(T a, T b) {
    return (a > b) ? a : b;
}

template <typename T>
T getMin(T a, T b) {
    return (a < b) ? a : b;
}

// ─── TEMPLATE SWAP ───────────────────────────────────────────────────────────
template <typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// ─── TEMPLATE PRINT ARRAY ────────────────────────────────────────────────────
template <typename T>
void printArray(T arr[], int size) {
    for (int i = 0; i < size; i++) {
        std::cout << arr[i];
        if (i < size - 1)
            std::cout << ", ";
    }
    std::cout << "\n";
}

// ─── TEMPLATE WITH SIZE PARAMETER ────────────────────────────────────────────
template <typename T, int N>
void printFixedArray(T (&arr)[N]) {
    for (int i = 0; i < N; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

// ─── TEMPLATE VECTOR PRINT ───────────────────────────────────────────────────
template <typename T>
void printVector(const std::vector<T>& v) {
    for (const T& item : v) {
        std::cout << item << " ";
    }
    std::cout << "\n";
}

// ─── TEMPLATE SUM ────────────────────────────────────────────────────────────
template <typename T>
T sumVector(const std::vector<T>& v) {
    T total{};
    for (const T& item : v) {
        total += item;
    }
    return total;
}

// ─── TEMPLATE CLAMP ──────────────────────────────────────────────────────────
template <typename T>
T clamp(T value, T minVal, T maxVal) {
    if (value < minVal)
        return minVal;

    if (value > maxVal)
        return maxVal;

    return value;
}

// ─── EXPLICIT SPECIALIZATION ─────────────────────────────────────────────────
template <typename T>
void printType(T value) {
    std::cout << "value: " << value << "\n";
}

template <>
void printType<bool>(bool value) {
    std::cout << "bool: " << (value ? "true" : "false") << "\n";
}

template <>
void printType<std::string>(std::string value) {
    std::cout << "string: \"" << value << "\"\n";
}

int main() {

    // ─── ADD ────────────────────────────────────────────────────────────────
    std::cout << "─── Add ───\n";
    std::cout << add(1, 2) << "\n";
    std::cout << add(1.5, 2.5) << "\n";
    std::cout << add('A', '\1') << "\n";
    std::cout << add<int>(3, 4) << "\n";

    // ─── DISPLAY ────────────────────────────────────────────────────────────
    std::cout << "\n─── Display ───\n";
    display(1, "hello");
    display(3.14, true);
    display("jude", 25);

    // ─── MAX / MIN ──────────────────────────────────────────────────────────
    std::cout << "\n─── Max / Min ───\n";
    std::cout << "max(3, 7):     " << getMax(3, 7) << "\n";
    std::cout << "max(3.1, 2.9): " << getMax(3.1, 2.9) << "\n";
    std::cout << "max('a','z'):  " << getMax('a', 'z') << "\n";
    std::cout << "min(10,20):    " << getMin(10, 20) << "\n";

    // ─── SWAP ───────────────────────────────────────────────────────────────
    std::cout << "\n─── Swap ───\n";

    int a = 5;
    int b = 10;

    std::cout << "before: a=" << a << " b=" << b << "\n";
    swapValues(a, b);
    std::cout << "after:  a=" << a << " b=" << b << "\n";

    std::string s1 = "hello";
    std::string s2 = "world";

    std::cout << "before: s1=" << s1 << " s2=" << s2 << "\n";
    swapValues(s1, s2);
    std::cout << "after:  s1=" << s1 << " s2=" << s2 << "\n";

    // ─── ARRAY ──────────────────────────────────────────────────────────────
    std::cout << "\n─── Array ───\n";

    int numbers[] = {1, 2, 3, 4, 5};
    printArray(numbers, 5);

    // ─── FIXED ARRAY ────────────────────────────────────────────────────────
    std::cout << "\n─── Fixed Array ───\n";
    printFixedArray(numbers);

    // ─── VECTOR ─────────────────────────────────────────────────────────────
    std::cout << "\n─── Vector ───\n";

    std::vector<int> vec = {10, 20, 30, 40};

    printVector(vec);
    std::cout << "sum = " << sumVector(vec) << "\n";

    // ─── CLAMP ──────────────────────────────────────────────────────────────
    std::cout << "\n─── Clamp ───\n";

    std::cout << clamp(5, 1, 10) << "\n";
    std::cout << clamp(15, 1, 10) << "\n";
    std::cout << clamp(-5, 1, 10) << "\n";

    // ─── SPECIALIZATION ─────────────────────────────────────────────────────
    std::cout << "\n─── Specialization ───\n";

    printType(42);
    printType(true);
    printType(std::string("Template"));

    return 0;
}
```


#### auto with template
```c
// 1. auto return type deduction (C++14)
template <typename T, typename U>
auto add(T a, U b) -> decltype(a + b) {  // trailing return type
    return a + b;
}

// C++14 simplified — compiler deduces return type
template <typename T, typename U>
auto add(T a, U b) {
    return a + b;
}


// 2. auto in template lambda (C++14 generic lambda)
auto multiply = [](auto a, auto b) {
    return a * b;
};

multiply(2, 3);      // int
multiply(2.0, 3.0);  // double


// 3. Abbreviated function templates (C++20) — auto as param type
auto add(auto a, auto b) {
    return a + b;
}
// equivalent to writing a full template<typename T, typename U>


// 4. auto with decltype for perfect forwarding
template <typename T>
auto wrapper(T&& val) -> decltype(auto) {  // preserves ref/const
    return std::forward<T>(val);
}


// 5. auto in template variable type deduction
template <typename T>
void print(T val) {
    auto copy = val;        // deduces T
    const auto& ref = val;  // deduces const T&
}
```


#### struct
```c
// 1. Basic struct
struct Point {
    int x;
    int y; //variables in a struct are known as members
};

struct People{
    int age = 90;  // 90 is the default value
};

Point p = {1, 2};
p.x; // 1


// 2. Struct with constructor
struct Point {
    int x, y;
    Point(int x, int y) : x(x), y(y) {}
};

Point p(1, 2);


// 3. Default member values (C++11)
struct Config {
    int port = 8080;
    bool debug = false;
    std::string host = "localhost";
};

Config c;         // uses defaults
Config c2 = {9090, true, "0.0.0.0"};


// 4. Struct with methods
struct Rectangle {
    int width, height;

    int area() const {
        return width * height;
    }

    void scale(int factor) {
        width *= factor;
        height *= factor;
    }
};


// 5. Nested structs
struct Address {
    std::string city;
    std::string country;
};

struct Person {
    std::string name;
    int age;
    Address address;
};

Person p = {"Simple", 20, {"Lagos", "Nigeria"}};
p.address.city; // "Lagos"


// 6. Struct with pointer to self (linked list node)
struct Node {
    int value;
    Node* next = nullptr;
};


// 7. Template struct
template <typename T>
struct Pair {
    T first;
    T second;
};

Pair<int> p = {1, 2};
Pair<std::string> s = {"hello", "world"};


// 8. Struct vs class — only difference is default access
struct Foo { int x; };   // x is public by default
class Bar { int x; };    // x is private by default


// 9. Aggregate initialization (C++20 designated initializers)
struct Config {
    int port;
    bool debug;
};

Config c = { .port = 9090, .debug = true };  // named fields
```

### Key points:
- Structs in C++ are full types — they can have constructors, methods, and inheritance
- Prefer structs for plain data, classes when encapsulation/invariants matter
- Use const on methods that don't mutate state
- Designated initializers (C++20) make initialization self-documenting


### Pass structs as arguments in cpp
```c
// 1. Pass by value — copy is made, original unchanged
void print(Point p) {
    std::cout << p.x << " " << p.y;
}

Point p = {1, 2};
print(p); // p is copied


// 2. Pass by reference — no copy, original can be modified
void move(Point& p, int dx, int dy) {
    p.x += dx;
    p.y += dy;
}

Point p = {1, 2};
move(p, 3, 4); // p.x = 4, p.y = 6


// 3. Pass by const reference — no copy, original protected (most common)
void print(const Point& p) {
    std::cout << p.x << " " << p.y;
}

// p cannot be modified inside the function
// no copy made — efficient for large structs


// 4. Pass by pointer
void reset(Point* p) {
    p->x = 0;
    p->y = 0;
}

Point p = {1, 2};
reset(&p); // p.x = 0, p.y = 0


// 5. Pass by const pointer — pointer to read-only data
void print(const Point* p) {
    std::cout << p->x << " " << p->y;
    // p->x = 5; // error — const
}


// 6. Return a struct
Point midpoint(const Point& a, const Point& b) {
    return {(a.x + b.x) / 2, (a.y + b.y) / 2};
}

Point mid = midpoint({0, 0}, {4, 4}); // {2, 2}


// 7. With templates
template <typename T>
void print(const T& s) {
    // works with any struct
}


// 8. Move semantics — transfer ownership, no copy (C++11)
void process(Point&& p) {
    // p is an rvalue ref — caller gives up ownership
}

process(Point{1, 2});        // temporary — ok
process(std::move(p));       // explicit move
```

| Intent | How |
|---|---|
| Read only | `const T&` |
| Modify original | `T&` |
| Optional / nullable | `T*` |
| Small struct (int-sized) | `T` by value |
| Transfer ownership | `T&&` |



### Enum in Cpp
```c

#include <cstdint>
#include <iostream>

// 1. Basic enum (C-style)
enum Direction { North, South, East, West };

// 2. Enum with explicit values
enum Status { Pending = 0, Active = 1, Closed = 2 };

// 3. Enum class (C++11)
enum class Color { Red, Green, Blue };

// 4. Enum class with explicit underlying type
enum class StatusEx : uint8_t { Pending = 0, Active = 1, Closed = 2 };

// 5. Scoped direction with underlying type
enum class DirectionEx : int { North, South, East, West };

// 6. Switch with enum class
void handle(StatusEx s) {
    switch (s) {
        case StatusEx::Pending: std::cout << "pending"; break;
        case StatusEx::Active:  std::cout << "active";  break;
        case StatusEx::Closed:  std::cout << "closed";  break;
    }
}

// 7. Enum in struct
struct Transaction {
    enum class Type { Credit, Debit };
    int amount;
    Type type;
};

// 8. Enum as flags (bitmask)
enum class Permission : uint8_t {
    None    = 0,
    Read    = 1 << 0,
    Write   = 1 << 1,
    Execute = 1 << 2
};

int main() {
    // 1
    Direction d1 = North;

    // 2
    Status s = Pending;

    // 3
    Color c = Color::Red;

    // 4
    StatusEx se = StatusEx::Active;

    // 5
    int val = static_cast<int>(DirectionEx::North);
    DirectionEx d2 = static_cast<DirectionEx>(2);

    // 6
    handle(StatusEx::Pending);

    // 7
    Transaction t = {500, Transaction::Type::Credit};

    // 8
    uint8_t perms = static_cast<uint8_t>(Permission::Read)
                  | static_cast<uint8_t>(Permission::Write);
    bool canRead = perms & static_cast<uint8_t>(Permission::Read);

    return 0;
}
```


### oop

```c
#include <iostream>
#include <string>

// 1. Basic class
class Animal {
private:
    std::string name;
    int age;

public:
    Animal(std::string name, int age) : name(name), age(age) {}
    std::string getName() const { return name; }
    int getAge() const { return age; }
    virtual void speak() const { std::cout << getName() << " makes a sound\n"; }
    virtual ~Animal() {}
};

// 2. Inheritance + Polymorphism
class Dog : public Animal {
    std::string breed;
public:
    Dog(std::string name, int age, std::string breed)
        : Animal(name, age), breed(breed) {}
    void speak() const override { std::cout << getName() << " barks\n"; }
    std::string getBreed() const { return breed; }
};

class Cat : public Animal {
public:
    Cat(std::string name, int age) : Animal(name, age) {}
    void speak() const override { std::cout << getName() << " meows\n"; }
};

// 3. Abstract class
class Shape {
public:
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual ~Shape() {}
};

class Circle : public Shape {
    double radius;
public:
    Circle(double r) : radius(r) {}
    double area() const override { return 3.14159 * radius * radius; }
    double perimeter() const override { return 2 * 3.14159 * radius; }
};

class Rectangle : public Shape {
    double w, h;
public:
    Rectangle(double w, double h) : w(w), h(h) {}
    double area() const override { return w * h; }
    double perimeter() const override { return 2 * (w + h); }
};

// 4. Encapsulation
class BankAccount {
    double balance;
public:
    BankAccount(double initial) : balance(initial) {}
    void deposit(double amount) { if (amount > 0) balance += amount; }
    void withdraw(double amount) { if (amount > 0 && amount <= balance) balance -= amount; }
    double getBalance() const { return balance; }
};

// 5. Static members
class Counter {
    static int count;
public:
    Counter() { count++; }
    ~Counter() { count--; }
    static int getCount() { return count; }
};
int Counter::count = 0;

// 6. Operator overloading
class Vector2D {
public:
    double x, y;
    Vector2D(double x, double y) : x(x), y(y) {}
    Vector2D operator+(const Vector2D& other) const { return {x + other.x, y + other.y}; }
    Vector2D operator*(double scalar) const { return {x * scalar, y * scalar}; }
    void print() const { std::cout << "(" << x << ", " << y << ")\n"; }
};

// 7. Interface pattern
class Printable {
public:
    virtual void print() const = 0;
    virtual ~Printable() {}
};

class Serializable {
public:
    virtual std::string serialize() const = 0;
    virtual ~Serializable() {}
};

class Document : public Printable, public Serializable {
    std::string content;
public:
    Document(std::string content) : content(content) {}
    void print() const override { std::cout << content << "\n"; }
    std::string serialize() const override { return "{content:" + content + "}"; }
};

int main() {
    // 1. Basic class
    Animal a("Cat", 3);
    a.speak();

    // 2. Inheritance
    Dog d("Rex", 5, "Labrador");
    d.speak();
    std::cout << d.getName() << "\n";

    // 3. Polymorphism
    Animal* a1 = new Dog("Rex", 5, "Labrador");
    Animal* a2 = new Cat("Whiskers", 3);
    a1->speak();
    a2->speak();
    delete a1;
    delete a2;

    // 4. Abstract
    Circle c(5.0);
    Rectangle r(4.0, 6.0);
    std::cout << c.area() << "\n";
    std::cout << r.area() << "\n";

    // 5. Encapsulation
    BankAccount acc(1000.0);
    acc.deposit(500.0);
    acc.withdraw(200.0);
    std::cout << acc.getBalance() << "\n";

    // 6. Static
    Counter c1, c2, c3;
    std::cout << Counter::getCount() << "\n"; // 3

    // 7. Operator overloading
    Vector2D v1(1, 2), v2(3, 4);
    (v1 + v2).print();
    (v1 * 2).print();

    // 8. Interface
    Document doc("Hello World");
    doc.print();
    std::cout << doc.serialize() << "\n";

    return 0;
}
```


### class with explanation
```c
#include <iostream>
#include <string>

// ─── 1. BASIC CLASS ───────────────────────────────────────────────────────────
class Animal {
private:
    std::string name;  // private — only accessible within this class
    int age;

public:
    // constructor with initializer list — preferred over assignment in body
    Animal(std::string name, int age) : name(name), age(age) {}

    // const methods — promise not to modify the object
    std::string getName() const { return name; }
    int getAge() const { return age; }

    // virtual — allows derived classes to override this method
    virtual void speak() const { std::cout << getName() << " makes a sound\n"; }

    // virtual destructor — ensures derived class destructor is called
    // when deleting via a base class pointer
    virtual ~Animal() {}
};


// ─── 2. INHERITANCE + POLYMORPHISM ───────────────────────────────────────────

// Dog inherits all public/protected members of Animal
class Dog : public Animal {
    std::string breed;  // private by default in class
public:
    // delegating to Animal constructor via initializer list
    Dog(std::string name, int age, std::string breed)
        : Animal(name, age), breed(breed) {}

    // override — replaces Animal::speak() for Dog instances
    // override keyword lets compiler verify the signature matches
    void speak() const override { std::cout << getName() << " barks\n"; }

    std::string getBreed() const { return breed; }
};

class Cat : public Animal {
public:
    Cat(std::string name, int age) : Animal(name, age) {}
    void speak() const override { std::cout << getName() << " meows\n"; }
};


// ─── 3. ABSTRACT CLASS ────────────────────────────────────────────────────────

// Shape cannot be instantiated — it's a contract for subclasses
class Shape {
public:
    virtual double area() const = 0;       // = 0 means pure virtual — must override
    virtual double perimeter() const = 0;  // pure virtual
    virtual ~Shape() {}
};

class Circle : public Shape {
    double radius;
public:
    Circle(double r) : radius(r) {}
    // must implement all pure virtuals or Circle is also abstract
    double area() const override { return 3.14159 * radius * radius; }
    double perimeter() const override { return 2 * 3.14159 * radius; }
};

class Rectangle : public Shape {
    double w, h;
public:
    Rectangle(double w, double h) : w(w), h(h) {}
    double area() const override { return w * h; }
    double perimeter() const override { return 2 * (w + h); }
};


// ─── 4. ENCAPSULATION ─────────────────────────────────────────────────────────

// balance is private — external code can't corrupt it directly
// all mutation goes through controlled methods
class BankAccount {
    double balance;  // private by default in class
public:
    BankAccount(double initial) : balance(initial) {}

    // guard against negative deposits
    void deposit(double amount) { if (amount > 0) balance += amount; }

    // guard against overdraft and negative withdrawals
    void withdraw(double amount) { if (amount > 0 && amount <= balance) balance -= amount; }

    double getBalance() const { return balance; }
};


// ─── 5. STATIC MEMBERS ────────────────────────────────────────────────────────

// static members belong to the class, not any instance
class Counter {
    static int count;  // shared across all Counter instances
public:
    Counter() { count++; }   // increments on every new instance
    ~Counter() { count--; }  // decrements when instance is destroyed
    static int getCount() { return count; }  // callable without an instance
};

// static members must be defined outside the class
int Counter::count = 0;


// ─── 6. OPERATOR OVERLOADING ──────────────────────────────────────────────────

class Vector2D {
public:
    double x, y;
    Vector2D(double x, double y) : x(x), y(y) {}

    // overload + to add two vectors component-wise
    Vector2D operator+(const Vector2D& other) const { return {x + other.x, y + other.y}; }

    // overload * to scale vector by a scalar
    Vector2D operator*(double scalar) const { return {x * scalar, y * scalar}; }

    void print() const { std::cout << "(" << x << ", " << y << ")\n"; }
};


// ─── 7. INTERFACE PATTERN ─────────────────────────────────────────────────────

// pure abstract classes act as interfaces — define a contract, no implementation
class Printable {
public:
    virtual void print() const = 0;
    virtual ~Printable() {}
};

class Serializable {
public:
    virtual std::string serialize() const = 0;
    virtual ~Serializable() {}
};

// multiple inheritance — Document must implement both interfaces
class Document : public Printable, public Serializable {
    std::string content;
public:
    Document(std::string content) : content(content) {}
    void print() const override { std::cout << content << "\n"; }
    std::string serialize() const override { return "{content:" + content + "}"; }
};


// ─── MAIN ─────────────────────────────────────────────────────────────────────
int main() {
    // 1. basic class — stack allocated, auto destroyed at end of scope
    Animal a("Cat", 3);
    a.speak();  // Animal::speak() called directly

    // 2. inheritance — Dog has Animal's members + breed
    Dog d("Rex", 5, "Labrador");
    d.speak();               // Dog::speak() — overridden
    std::cout << d.getName() << "\n";  // getName() inherited from Animal

    // 3. polymorphism — base pointer holds derived instance
    // speak() resolves at runtime via vtable (dynamic dispatch)
    Animal* a1 = new Dog("Rex", 5, "Labrador");
    Animal* a2 = new Cat("Whiskers", 3);
    a1->speak();  // Dog::speak()
    a2->speak();  // Cat::speak()
    delete a1;    // virtual destructor ensures Dog's destructor runs
    delete a2;

    // 4. abstract class — Shape* can't be instantiated directly
    Circle c(5.0);
    Rectangle r(4.0, 6.0);
    std::cout << c.area() << "\n";  // Circle::area()
    std::cout << r.area() << "\n";  // Rectangle::area()

    // 5. encapsulation — balance only mutated through controlled methods
    BankAccount acc(1000.0);
    acc.deposit(500.0);
    acc.withdraw(200.0);
    std::cout << acc.getBalance() << "\n";  // 1300

    // 6. static — count is shared; 3 instances exist here
    Counter c1, c2, c3;
    std::cout << Counter::getCount() << "\n";  // 3

    // 7. operator overloading — + and * work naturally on Vector2D
    Vector2D v1(1, 2), v2(3, 4);
    (v1 + v2).print();  // (4, 6)
    (v1 * 2).print();   // (2, 4)

    // 8. interface — Document satisfies both Printable and Serializable contracts
    Document doc("Hello World");
    doc.print();
    std::cout << doc.serialize() << "\n";

    return 0;
}
```


### Ex2 
```c
// -> is used to access members through a pointer

struct Engine {
    int horsepower;
    void start() { std::cout << "Engine started\n"; }
};

struct Car {
    std::string brand;
    Engine* engine;  // pointer to Engine

    Car(std::string brand, Engine* engine) : brand(brand), engine(engine) {}

    void start() {
        engine->start();  // -> to call method on pointer member
        std::cout << brand << " is moving\n";
    }
};

int main() {
    Engine e = {450};
    Car car("Ferrari", &e);

    car.start();           // dot — car is not a pointer
    car.engine->start();   // -> — engine is a pointer

    // heap allocated — must use ->
    Car* ptr = new Car("BMW", &e);
    ptr->start();                        // -> to call method
    std::cout << ptr->brand << "\n";     // -> to access field
    std::cout << ptr->engine->horsepower << "\n";  // chained ->

    delete ptr;

    return 0;
}
```


### Ex 3
```c
#include <iostream>
#include <string>

class Student {
public:
    std::string name;
    int age;
    double gpa;

    // this-> disambiguates when param names clash with member names
    Student(std::string name, int age, double gpa) {
        this->name = name;  // this->name = member, name = param
        this->age  = age;
        this->gpa  = gpa;
    }

    void display() {
        // this-> optional here but explicit
        std::cout << this->name << ", age " << this->age << ", GPA " << this->gpa << "\n";
    }

    // returning current instance — useful for method chaining
    Student& setName(std::string name) {
        this->name = name;
        return *this;  // dereference this to return the object itself
    }

    Student& setAge(int age) {
        this->age = age;
        return *this;
    }
};

int main() {
    Student s("Simple", 20, 4.0);
    s.display();

    // method chaining via *this
    s.setName("Ogunnusi").setAge(21);
    s.display();

    return 0;
}
```


![image](images/paste_1780849085.png)



### Method overloading in Class
```c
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

```

![image](images/paste_1780849149.png)




### Getter Setter and inheritance
```c
#include <iostream>
#include <string>

// ─── BASE CLASS ───────────────────────────────────────────────────────────────
class Person {
private:
    std::string name;  // private — not directly accessible by derived classes
    int age;

protected:
    std::string id;    // protected — accessible by derived classes, not outside

public:
    Person(std::string name, int age, std::string id)
        : name(name), age(age), id(id) {}

    // ─── GETTERS ──────────────────────────────────────────────────────────
    std::string getName() const { return name; }
    int getAge() const { return age; }
    std::string getId() const { return id; }

    // ─── SETTERS ──────────────────────────────────────────────────────────
    void setName(std::string name) {
        if (name.empty()) return;  // guard
        this->name = name;
    }

    void setAge(int age) {
        if (age < 0 || age > 150) return;  // guard
        this->age = age;
    }

    virtual void display() const {
        std::cout << "Name: " << name << ", Age: " << age << ", ID: " << id << "\n";
    }

    virtual ~Person() {}
};


// ─── DERIVED CLASS ────────────────────────────────────────────────────────────
class Student : public Person {
private:
    double gpa;
    std::string course;

public:
    Student(std::string name, int age, std::string id, double gpa, std::string course)
        : Person(name, age, id),  // call base constructor
          gpa(gpa), course(course) {}

    // ─── GETTERS ──────────────────────────────────────────────────────────
    double getGpa() const { return gpa; }
    std::string getCourse() const { return course; }

    // ─── SETTERS ──────────────────────────────────────────────────────────
    void setGpa(double gpa) {
        if (gpa < 0.0 || gpa > 4.0) return;  // guard
        this->gpa = gpa;
    }

    void setCourse(std::string course) {
        if (course.empty()) return;
        this->course = course;
    }

    // override base display — extends it
    void display() const override {
        Person::display();  // call base display first
        std::cout << "Course: " << course << ", GPA: " << gpa << "\n";
    }
};


// ─── FURTHER DERIVED CLASS ────────────────────────────────────────────────────
class GradStudent : public Student {
private:
    std::string thesis;

public:
    GradStudent(std::string name, int age, std::string id,
                double gpa, std::string course, std::string thesis)
        : Student(name, age, id, gpa, course),  // call Student constructor
          thesis(thesis) {}

    // ─── GETTERS / SETTERS ────────────────────────────────────────────────
    std::string getThesis() const { return thesis; }
    void setThesis(std::string thesis) { this->thesis = thesis; }

    void display() const override {
        Student::display();  // call Student display first
        std::cout << "Thesis: " << thesis << "\n";
    }
};


int main() {
    // base class
    Person p("Simple", 20, "P001");
    p.display();

    // setters with guards
    p.setName("Ogunnusi");
    p.setAge(-5);      // rejected — negative
    p.setAge(21);      // accepted
    p.display();

    std::cout << "\n";

    // derived class — inherits Person's getters/setters + adds its own
    Student s("Ada", 22, "S001", 3.8, "Computer Science");
    s.display();

    s.setGpa(5.0);    // rejected — out of range
    s.setGpa(3.9);    // accepted
    s.setCourse("Cybersecurity");
    s.display();

    // access inherited getter
    std::cout << "Student name: " << s.getName() << "\n";  // from Person
    std::cout << "Student GPA: "  << s.getGpa()  << "\n";  // from Student

    std::cout << "\n";

    // further derived
    GradStudent g("Turing", 28, "G001", 4.0, "CS", "Neural Networks in Payment Systems");
    g.display();

    g.setThesis("Low-latency HSM Integration in C++");
    g.display();

    std::cout << "\n";

    // polymorphism — base pointer, derived behavior
    Person* people[] = {&p, &s, &g};
    for (Person* person : people) {
        person->display();  // calls correct display() via vtable
        std::cout << "---\n";
    }

    return 0;
}
```


### constructor overloading
```c
#include <iostream>
#include <string>

class Pizza {
public:
    std::string topping1;
    std::string topping2;
    std::string topping3;
    int size;

    // no args — default pizza
    Pizza() {
        this->topping1 = "cheese";
        this->size     = 10;
    }

    // one topping
    Pizza(std::string topping1) {
        this->topping1 = topping1;
        this->size     = 10;
    }

    // two toppings
    Pizza(std::string topping1, std::string topping2) {
        this->topping1 = topping1;
        this->topping2 = topping2;
        this->size     = 10;
    }

    // two toppings + size
    Pizza(std::string topping1, std::string topping2, int size) {
        this->topping1 = topping1;
        this->topping2 = topping2;
        this->size     = size;
    }

    void display() const {
        std::cout << "Pizza ["
                  << "size: "     << size     << ", "
                  << "topping1: " << topping1 << ", "
                  << "topping2: " << topping2
                  << "]\n";
    }
};

int main() {
    Pizza p1;                              // default
    Pizza p2("pepperoni");                 // one topping
    Pizza p3("pepperoni", "mushrooms");    // two toppings
    Pizza p4("pepperoni", "mushrooms", 14); // two toppings + size

    p1.display();
    p2.display();
    p3.display();
    p4.display();

    return 0;
}
```


### Database
```c

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <sqlite3.h>

// sudo apt install libsqlite3-dev
// g++ sandbox.cpp -o main -lsqlite3

// ─── TRANSACTION ─────────────────────────────────────────────────────────────
struct Transaction {
    std::string type;
    double amount;
    double balance;
    std::string timestamp;

    Transaction(std::string t, double a, double b, std::string ts = "") {
        type = t;
        amount = a;
        balance = b;
        if (ts.empty()) {
            time_t now = time(0);
            timestamp = std::string(ctime(&now));
            timestamp.pop_back();
        } else {
            timestamp = ts;
        }
    }
};

// ─── DATABASE ─────────────────────────────────────────────────────────────────
class Database {
    sqlite3* db;

public:
    Database(const std::string& path) {
        if (sqlite3_open(path.c_str(), &db) != SQLITE_OK) {
            std::cerr << "Failed to open database: " << sqlite3_errmsg(db) << "\n";
            exit(1);
        }
        // Enable WAL for safer concurrent writes
        sqlite3_exec(db, "PRAGMA journal_mode=WAL;", nullptr, nullptr, nullptr);
        initSchema();
    }

    ~Database() {
        sqlite3_close(db);
    }

    void initSchema() {
        const char* sql =
            "CREATE TABLE IF NOT EXISTS accounts ("
            "  account_number TEXT PRIMARY KEY,"
            "  name           TEXT NOT NULL,"
            "  balance        REAL NOT NULL DEFAULT 0,"
            "  pin            TEXT NOT NULL"
            ");"
            "CREATE TABLE IF NOT EXISTS transactions ("
            "  id             INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  account_number TEXT NOT NULL,"
            "  type           TEXT NOT NULL,"
            "  amount         REAL NOT NULL,"
            "  balance        REAL NOT NULL,"
            "  timestamp      TEXT NOT NULL,"
            "  FOREIGN KEY(account_number) REFERENCES accounts(account_number)"
            ");";

        char* err = nullptr;
        if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK) {
            std::cerr << "Schema error: " << err << "\n";
            sqlite3_free(err);
            exit(1);
        }
    }

    // Returns true if account with that number already exists
    bool accountExists(const std::string& accNum) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "SELECT 1 FROM accounts WHERE account_number = ?;", -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, accNum.c_str(), -1, SQLITE_STATIC);
        bool exists = (sqlite3_step(stmt) == SQLITE_ROW);
        sqlite3_finalize(stmt);
        return exists;
    }

    bool saveAccount(const std::string& accNum, const std::string& name,
                     double balance, const std::string& pin) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "INSERT INTO accounts(account_number, name, balance, pin) VALUES(?,?,?,?);",
            -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, accNum.c_str(),  -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, name.c_str(),    -1, SQLITE_STATIC);
        sqlite3_bind_double(stmt, 3, balance);
        sqlite3_bind_text(stmt, 4, pin.c_str(),     -1, SQLITE_STATIC);
        bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
        sqlite3_finalize(stmt);
        return ok;
    }

    void begin()  { sqlite3_exec(db, "BEGIN;",  nullptr, nullptr, nullptr); }
    void commit() { sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr); }

    bool updateBalance(const std::string& accNum, double newBalance) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "UPDATE accounts SET balance = ? WHERE account_number = ?;",
            -1, &stmt, nullptr);
        sqlite3_bind_double(stmt, 1, newBalance);
        sqlite3_bind_text(stmt,  2, accNum.c_str(), -1, SQLITE_STATIC);
        bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
        sqlite3_finalize(stmt);
        return ok;
    }

    void saveTransaction(const std::string& accNum, const Transaction& t) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "INSERT INTO transactions(account_number, type, amount, balance, timestamp)"
            " VALUES(?,?,?,?,?);",
            -1, &stmt, nullptr);
        sqlite3_bind_text(stmt,   1, accNum.c_str(),      -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt,   2, t.type.c_str(),      -1, SQLITE_STATIC);
        sqlite3_bind_double(stmt, 3, t.amount);
        sqlite3_bind_double(stmt, 4, t.balance);
        sqlite3_bind_text(stmt,   5, t.timestamp.c_str(), -1, SQLITE_STATIC);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }

    // Fetch account row — returns false if not found
    bool loadAccount(const std::string& accNum,
                     std::string& name, double& balance, std::string& pin) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "SELECT name, balance, pin FROM accounts WHERE account_number = ?;",
            -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, accNum.c_str(), -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) != SQLITE_ROW) {
            sqlite3_finalize(stmt);
            return false;
        }
        name    = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        balance = sqlite3_column_double(stmt, 1);
        pin     = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        sqlite3_finalize(stmt);
        return true;
    }

    std::vector<Transaction> loadTransactions(const std::string& accNum) {
        std::vector<Transaction> txns;
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "SELECT type, amount, balance, timestamp"
            " FROM transactions WHERE account_number = ? ORDER BY id;",
            -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, accNum.c_str(), -1, SQLITE_STATIC);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            std::string type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            double amount    = sqlite3_column_double(stmt, 1);
            double balance   = sqlite3_column_double(stmt, 2);
            std::string ts   = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            txns.emplace_back(type, amount, balance, ts);
        }
        sqlite3_finalize(stmt);
        return txns;
    }
};

// ─── ACCOUNT ─────────────────────────────────────────────────────────────────
struct Account {
    std::string name;
    std::string accountNumber;
    double balance;
    std::string pin;
    std::vector<Transaction> transactions;
    Database* db; // non-owning pointer

    Account(std::string n, std::string accNum, double bal,
            std::string p, Database* database)
        : name(n), accountNumber(accNum), balance(bal), pin(p), db(database)
    {
        // Load transaction history from DB
        transactions = db->loadTransactions(accountNumber);
    }

    bool verifyPin(const std::string& inputPin) {
        return pin == inputPin;
    }

    void deposit(double amount) {
        if (amount <= 0) { std::cout << "Invalid deposit amount\n"; return; }
        balance += amount;
        Transaction t("DEPOSIT", amount, balance);
        transactions.push_back(t);
        db->updateBalance(accountNumber, balance);
        db->saveTransaction(accountNumber, t);
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Deposit successful. New balance: $" << balance << "\n";
    }

    void withdraw(double amount) {
        if (amount <= 0) { std::cout << "Invalid withdrawal amount\n"; return; }
        if (amount > balance) { std::cout << "Insufficient funds\n"; return; }
        balance -= amount;
        Transaction t("WITHDRAWAL", amount, balance);
        transactions.push_back(t);
        db->updateBalance(accountNumber, balance);
        db->saveTransaction(accountNumber, t);
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Withdrawal successful. New balance: $" << balance << "\n";
    }

    bool transfer(Account& recipient, double amount) {
        if (amount <= 0) { std::cout << "Invalid transfer amount\n"; return false; }
        if (amount > balance) { std::cout << "Insufficient funds\n"; return false; }

        balance -= amount;
        recipient.balance += amount;

        Transaction tOut("TRANSFER OUT to " + recipient.name, amount, balance);
        Transaction tIn("TRANSFER IN from " + name, amount, recipient.balance);

        transactions.push_back(tOut);
        recipient.transactions.push_back(tIn);

        // Persist both sides atomically
        db->begin();
        db->updateBalance(accountNumber, balance);
        db->updateBalance(recipient.accountNumber, recipient.balance);
        db->saveTransaction(accountNumber, tOut);
        db->saveTransaction(recipient.accountNumber, tIn);
        db->commit();

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Transfer successful. New balance: $" << balance << "\n";
        return true;
    }

    void printStatement() {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\n─── Statement for " << name << " (" << accountNumber << ") ───\n";
        if (transactions.empty()) { std::cout << "No transactions yet\n"; return; }
        std::cout << std::left
                  << std::setw(30) << "TYPE"
                  << std::setw(12) << "AMOUNT"
                  << std::setw(12) << "BALANCE"
                  << "DATE\n";
        std::cout << std::string(80, '-') << "\n";
        for (auto& t : transactions) {
            std::cout << std::left
                      << std::setw(30) << t.type
                      << "$" << std::setw(11) << t.amount
                      << "$" << std::setw(11) << t.balance
                      << t.timestamp << "\n";
        }
        std::cout << "\nCurrent Balance: $" << balance << "\n";
    }
};

// ─── BANK ─────────────────────────────────────────────────────────────────────
struct Bank {
    std::string bankName;
    Database db;

    Bank(const std::string& name, const std::string& dbPath)
        : bankName(name), db(dbPath) {}

    bool createAccount(const std::string& name, const std::string& accNum,
                       double initialBalance, const std::string& pin) {
        if (db.accountExists(accNum)) {
            std::cout << "Account number already exists\n";
            return false;
        }
        if (!db.saveAccount(accNum, name, initialBalance, pin)) {
            std::cout << "Failed to create account\n";
            return false;
        }
        // Record the initial deposit as a transaction
        Transaction t("INITIAL DEPOSIT", initialBalance, initialBalance);
        db.saveTransaction(accNum, t);

        std::cout << "\nAccount created successfully!\n";
        std::cout << "Account Number: " << accNum << "\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Initial Balance: $" << initialBalance << "\n";
        return true;
    }

    // Returns heap-allocated Account or nullptr — caller must delete
    Account* findAccount(const std::string& accNum) {
        std::string name, pin;
        double balance;
        if (!db.loadAccount(accNum, name, balance, pin)) return nullptr;
        return new Account(name, accNum, balance, pin, &db);
    }

    Account* login(const std::string& accNum, const std::string& pin) {
        Account* acc = findAccount(accNum);
        if (!acc) { std::cout << "Account not found\n"; return nullptr; }
        if (!acc->verifyPin(pin)) {
            std::cout << "Invalid PIN\n";
            delete acc;
            return nullptr;
        }
        std::cout << "\nWelcome back, " << acc->name << "!\n";
        return acc;
    }
};

// ─── MENUS ───────────────────────────────────────────────────────────────────
void accountMenu(Account* acc, Bank& bank) {
    int choice;
    do {
        std::cout << "\n─── " << bank.bankName << " ───\n";
        std::cout << "Account: " << acc->name << " | Balance: $"
                  << std::fixed << std::setprecision(2) << acc->balance << "\n";
        std::cout << "1. Deposit\n2. Withdraw\n3. Transfer\n4. View Statement\n5. Logout\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                double amount;
                std::cout << "Enter deposit amount: $";
                std::cin >> amount;
                acc->deposit(amount);
                break;
            }
            case 2: {
                double amount;
                std::cout << "Enter withdrawal amount: $";
                std::cin >> amount;
                acc->withdraw(amount);
                break;
            }
            case 3: {
                std::string recipientAccNum;
                double amount;
                std::cout << "Enter recipient account number: ";
                std::cin >> recipientAccNum;
                if (recipientAccNum == acc->accountNumber) {
                    std::cout << "Cannot transfer to same account\n";
                    break;
                }
                Account* recipient = bank.findAccount(recipientAccNum);
                if (!recipient) { std::cout << "Recipient account not found\n"; break; }
                std::cout << "Enter transfer amount: $";
                std::cin >> amount;
                acc->transfer(*recipient, amount);
                delete recipient;
                break;
            }
            case 4:
                acc->printStatement();
                break;
            case 5:
                std::cout << "Logged out\n";
                break;
            default:
                std::cout << "Invalid choice\n";
        }
    } while (choice != 5);
}

void mainMenu(Bank& bank) {
    int choice;
    do {
        std::cout << "\n═══ " << bank.bankName << " ═══\n";
        std::cout << "1. Login\n2. Create Account\n3. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string accNum, pin;
                std::cout << "Account Number: "; std::cin >> accNum;
                std::cout << "PIN: ";            std::cin >> pin;
                Account* acc = bank.login(accNum, pin);
                if (acc) { accountMenu(acc, bank); delete acc; }
                break;
            }
            case 2: {
                std::string name, accNum, pin;
                double initialBalance;
                std::cout << "Full Name: ";
                std::cin.ignore();
                std::getline(std::cin, name);
                std::cout << "Account Number: ";  std::cin >> accNum;
                std::cout << "Initial Deposit: $"; std::cin >> initialBalance;
                std::cout << "Set PIN: ";          std::cin >> pin;
                bank.createAccount(name, accNum, initialBalance, pin);
                break;
            }
            case 3:
                std::cout << "Thank you for banking with " << bank.bankName << "\n";
                break;
            default:
                std::cout << "Invalid choice\n";
        }
    } while (choice != 3);
}

// ─── MAIN ─────────────────────────────────────────────────────────────────────
int main() {
    Bank bank("XyBank", "bank.db");

    // Seed accounts only if they don't exist yet
    bank.createAccount("Jude Smith",  "ACC001", 5000.00, "1234");
    bank.createAccount("Josh Coffey", "ACC002", 3000.00, "5678");

    mainMenu(bank);
    return 0;
}
```


```bash
# open shell
sqlite3 bank.db

# list tables
.tables

# see schema
.schema

# query
SELECT * FROM accounts;
SELECT * FROM transactions;

# nicer output
.mode column
.headers on
SELECT * FROM transactions;

# exit
.quit

# ─── one-liners (no shell) ───
sqlite3 bank.db "SELECT * FROM accounts;"
sqlite3 bank.db -column -header "SELECT * FROM transactions;"
```
