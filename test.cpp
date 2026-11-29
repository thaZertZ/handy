#include <iostream>
#include "handy.hpp"
#include <stdfloat>

int foo(int a, double x, char y) noexcept;

struct Foo {
    int x;
    char y;
    double z;
};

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

    hd::NonZero<int> n = 123;
    try {
        n = 0;
    } catch (...) {
        std::cout << "caught exception yay\n";
    }
    hd::Option<hd::NonZero<int>> z = hd::Some(n);
    z = hd::None;

    hd::Option<float> f = hd::None;
    f = hd::Some(1.5);
    static_assert(hd::impl::UnpaddedFloat<float>);
    static_assert(hd::impl::UnpaddedFloat<std::bfloat16_t>);
    static_assert(sizeof(f) == sizeof(float));
    static_assert(!hd::impl::ShouldConvertSentinel<float>);

    hd::Option<Foo> bar = hd::None;
    bar = hd::Some(Foo { .x = 123, .y = 'A', .z = 1.5 });
    bar.expect("what the hell");

    return 0;
}
