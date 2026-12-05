#include <iostream>
#include "handy.hpp"
#include <stdfloat>

int foo(int a, double x, char y) noexcept;

struct Foo {
    int x;
    char y;
    double z;
};

struct Bar {
    std::uint8_t a, b;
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
    static_assert(hd::UnpaddedFloat<float>);
    static_assert(hd::UnpaddedFloat<std::bfloat16_t>);
    static_assert(sizeof(f) == sizeof(float));
    static_assert(!hd::impl::ShouldConvertSentinel<float>);

    hd::Option<Foo> bar = hd::None;
    bar = hd::Some(Foo { .x = 123, .y = 'A', .z = 1.5 });
    bar.expect("what the hell");

    static_assert(std::same_as<hd::SameSizedInt<Bar>, std::uint16_t>);
    // This check passes but of course we don't give it `hd::CanFail` it because we wouldn't compile
    static_assert(std::same_as<hd::SameSizedInt<Foo, hd::DontFail>, void>);

    static_assert(std::same_as<hd::MaxSized<int, double, char>, double>);
    static_assert(std::same_as<hd::MinSized<int, double, char>, char>);
    static_assert(std::same_as<hd::ConditionalType<1 == 1, int, char>, int>);
    // These are guaranteed to be evaluated at compile time
    static_assert(hd::Max<123, 456> == 456);
    static_assert(hd::Min<123, 456> == 123);

    // These are evaluated at compile time because the functions are constexpr
    static_assert(hd::max('A', 123, '4') == 123);
    static_assert(hd::min('A', 123, '4') == '4');

    static_assert(hd::IndexOf<int, double, int> == 1);
    static_assert(hd::IndexOf<double, double, int, double> == 0);

    static_assert(!hd::CanRepresentRange<std::uint8_t, std::int8_t>);
    static_assert(!hd::CanRepresentRange<std::uint16_t, std::int8_t>);
    static_assert(hd::CanRepresentRange<std::int16_t, std::uint8_t>);

    static_assert(hd::PackContains<int, double, char, int>);
    static_assert(!hd::PackContains<double, int, char>);

    return 0;
}
