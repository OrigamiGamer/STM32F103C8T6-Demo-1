#include "cpp_test.h"
#include <cstdio>

template <typename T> class Base {
  public:
    char *name;
    T value;

    Base() = default;
    ~Base() = default;

    void setName();
    char *getName();
};

void cpp_main() {
    // Base<int> base;
    // base.name = (char *)"a test base object";
    // base.value = 114;
    // printf("%c, %d", *base.name, base.value);
}

template <typename T> void Base<T>::setName() {}

template <typename T> char* Base<T>::getName() { return name; }