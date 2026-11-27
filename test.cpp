#include <iostream>
#include "handy.hpp"

int foo(int a, double x, char y) noexcept;

int main() {

    hd::Option<bool> a = hd::None;
    bool b = a.emplace(true);
    std::cout << b << '\n';
    std::cout << a.emplace(false) << '\n';
    a.emplace(false) = true;
    // 10

    hd::Option<std::string> s = hd::Some("wow");
    std::cout << s.expect("no string :'(") << '\n';
    s = hd::None;
    std::cout << s.unwrap_or("weeacg") << '\n';
    std::cout << s << '\n';

{ // This is extremely unsafe code, but it is to show that `BoolProxy` works like a regular reference
    hd::Option<bool> x = hd::None;
    auto r = x.emplace(true);
    x = hd::None;
    r = true;

    hd::Option<int> i = hd::None;
    int& j = i.emplace(123);
    i = hd::None;
    j = 123;
}

    hd::Option<void> v = hd::Some();
    v.unwrap();

    static_assert(std::same_as<int, hd::NthParameter<0, decltype(&foo)>>);
    static_assert(std::same_as<double, hd::NthParameter<1, decltype(&foo)>>);
    static_assert(std::same_as<char, hd::NthParameter<2, decltype(&foo)>>);

    return 0;
}
