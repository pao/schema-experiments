#include "fmt/format.h"

#include "model.hpp"

int main() {
    props p{};
    p.name = "asdf";
    p.age = 1.4;
    fmt::println("{} - {}", p.name, p.age);
    return 0;
}