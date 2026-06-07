#include "functions.h"
#include <iostream>

void greet() {
  std::cout << "hello\n";
}

void greet(std::string name) {
  std::cout << "hello " + name + "\n";
}

void greet(std::string name, int age) {
  std::cout << "hello " + name + " your age is: " + std::to_string(age) + "\n";
}
