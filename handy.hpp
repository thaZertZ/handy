#ifndef HANDY_HPP
#define HANDY_HPP

#include <concepts>
#include <variant>
#include <cstdint>
#include <string_view>
#include <limits> // std::numeric_limits
#include <functional> // std::invoke()
#include <bit>

// Available feature macros:
// - `HANDY_NO_USING`: don't define aliases to the global namespace
// - `HANDY_UNDEF`: undefine every `HANDY_*` macro except for this one
// - `HANDY_FMT_UTILS`: define formatting functions for data types
// - `HANDY_IO`: define overloads and specialization for standard library I/O
// - `HANDY_ALL_FEATURES`: include all features of HANDY in the compilation process

// For testing
//#define HANDY_ALL_FEATURES
#ifdef HANDY_ALL_FEATURES

#define HANDY_FMT_UTILS
#define HANDY_IO

#endif // HANDY_ALL_FEATURES

#ifdef HANDY_FMT_UTILS
#include <string> // Unused for now
#endif // HANDY_FMT_UTILS

#ifdef HANDY_IO
#include <iostream> // Also unused for now
#include <format> // Same
#endif // HANDY_IO

// A lot of helpers

#define HANDY_NOEXCEPT_IF(expr) noexcept(expr)
#define HANDY_NOEXCEPT_EXPR(expr) noexcept(noexcept(expr))

#define HANDY_NOEXCEPT_DEFAULT_CONSTRUCTIBLE(type)  std::is_nothrow_default_constructible_v<type>
#define HANDY_NOEXCEPT_CONSTRUCTIBLE(type, ...)     std::is_nothrow_constructible_v<type, __VA_ARGS__>
#define HANDY_NOEXCEPT_DESTRUCTIBLE(type)           std::is_nothrow_destructible_v<type>

#define HANDY_NOEXCEPT_COPY_CONSTRUCTIBLE(type)     std::is_nothrow_copy_constructible_v<type>
#define HANDY_NOEXCEPT_COPY_ASSIGNABLE(type)        std::is_nothrow_copy_assignable_v<type>
#define HANDY_NOEXCEPT_COPYABLE(type)               std::is_nothrow_copy_constructible_v<type> && std::is_nothrow_copy_assignable_v<type>

#define HANDY_NOEXCEPT_MOVE_CONSTRUCTIBLE(type)     std::is_nothrow_move_constructible_v<type>
#define HANDY_NOEXCEPT_MOVE_ASSIGNABLE(type)        std::is_nothrow_move_assignable_v<type>
#define HANDY_NOEXCEPT_MOVABLE(type)                std::is_nothrow_move_constructible_v<type> && std::is_nothrow_move_assignable_v<type>

#define HANDY_NOEXCEPT_EQ_COMPARABLE(type)          noexcept(std::declval<type>() == std::declval<type>())

#define HANDY_CONSTRUCTIBLE(type, ...)              std::is_constructible_v<type, __VA_ARGS__>
#define HANDY_DEFAULT_CONSTRUCTIBLE(type)           std::is_default_constructible_v<type>
#define HANDY_TRIVIALLY_CONSTRUCTIBLE(type, ...)    std::is_trivially_constructible_v<type, __VA_ARGS__>
#define HANDY_TRIVIALLY_DEFAULT_CONSTRUCTIBLE(type) std::is_trivially_default_constructible_v<type>
#define HANDY_DESTRUCTIBLE(type)                    std::is_destructible_v<type>
#define HANDY_TRIVIALLY_DESTRUCTIBLE(type)          std::is_trivially_destructible_v<type>

#define HANDY_COPY_CONSTRUCTIBLE(type)              std::is_copy_constructible_v<type>
#define HANDY_COPY_ASSIGNABLE(type)                 std::is_copy_assignable_v<type>
#define HANDY_COPYABLE(type)                        (std::is_copy_constructible_v<type> && std::is_copy_assignable_v<type>)
#define HANDY_TRIVIALLY_COPY_CONSTRUCTIBLE(type)    std::is_trivially_copy_constructible_v<type>
#define HANDY_TRIVIALLY_COPY_ASSIGNABLE(type)       std::is_trivially_copy_assignable_v<type>
#define HANDY_TRIVIALLY_COPYABLE(type)              std::is_trivially_copyable_v<type>

#define HANDY_MOVE_CONSTRUCTIBLE(type)              std::is_move_constructible_v<type>
#define HANDY_MOVE_ASSIGNABLE(type)                 std::is_move_assignable_v<type>
#define HANDY_MOVABLE(type)                         (std::is_move_constructible_v<type> && std::is_move_assignable_v<type>)
#define HANDY_TRIVIALLY_MOVE_CONSTRUCTIBLE(type)    std::is_trivially_move_constructible_v<type>
#define HANDY_TRIVIALLY_MOVE_ASSIGNABLE(type)       std::is_trivially_move_assignable_v<type>
#define HANDY_TRIVIALLY_MOVABLE(type)               (std::is_trivially_move_constructible_v<type> && std::is_trivially_move_assignable_v<type>)

#define HANDY_TRIVIAL(type)                         ( \
        HANDY_TRIVIALLY_DEFAULT_CONSTRUCTIBLE(type) && HANDY_TRIVIALLY_COPYABLE(type) && HANDY_TRIVIALLY_MOVABLE(type) && HANDY_TRIVIALLY_DESTRUCTIBLE(type) \
    )

#define HANDY_EQ_COMPARABLE(type)                   std::equality_comparable<type>

/// @brief Handy data types for everyday use
namespace hd {


// Forward declarations

template <std::integral T>
class NonZero;

/// @brief Implementation details
namespace impl {

// Expression structs
// These are created when passing the fake variants to `Option`, `Result` and `Either` objects

template <typename T>
struct OkExpr { T value; };
template <>
struct OkExpr<void> {};

template <typename E>
struct ErrExpr { E error; };
template <>
struct ErrExpr<void> {};

template <typename L>
struct LeftExpr { L left; };
template <>
struct LeftExpr<void> {};

template <typename R>
struct RightExpr { R right; };
template <>
struct RightExpr<void> {};

template <typename T>
struct SomeExpr { T value; };
template <>
struct SomeExpr<void> {};

struct NoneType {};

// Deduction guides
// Used for allowing deduction of types when creating expression structs
// The void guides are necessary

template <typename T>
OkExpr(T) -> OkExpr<T>;
OkExpr(void) -> OkExpr<void>;

template <typename E>
ErrExpr(E) -> ErrExpr<E>;
ErrExpr(void) -> ErrExpr<void>;

template <typename L>
LeftExpr(L) -> LeftExpr<L>;
LeftExpr(void) -> LeftExpr<void>;

template <typename R>
RightExpr(R) -> RightExpr<R>;
RightExpr(void) -> RightExpr<void>;

template <typename T>
SomeExpr(T) -> SomeExpr<T>;
SomeExpr(void) -> SomeExpr<void>;

/// @brief Check if any type is not `void`
template <typename T>
concept NonVoid = !std::same_as<void, T>;

/// @brief Implementation of `TrivialType`
template <typename T>
struct TrivialTypeImpl { using Type = const T&; };
template <typename T>
requires (HANDY_TRIVIAL(T))
struct TrivialTypeImpl<T> { using Type = T; }; // Decide the most trivial type to deal with

/// @brief The most trivial type to deal with when accepting a parameter of type `T`.
///        This evaluates to `T` if `T` is trivial, otherwise it evaluates to `const T&`
/// @tparam T Any type
template <typename T>
using TrivialType = typename TrivialTypeImpl<T>::Type;

/// @brief Index into a type pack recursively
/// @tparam Index The index of the type to retrieve
/// @tparam T The first type
/// @tparam ...Us The other types
template <std::size_t Index, typename T, typename... Us>
requires (Index <= 1 + sizeof...(Us)) // We need T or more elements
struct PackIndexer {
    using Type = typename PackIndexer<Index - 1, Us...>::Type;
};
template <typename T, typename... Us>
struct PackIndexer<0, T, Us...> {
    using Type = T; // We finally stop here
};

/// @brief Index into the types of a function's parameters
/// @tparam Index The index of the parameter to retrieve the type of
/// @tparam T The function pointer type
template <std::size_t Index, typename T>
struct NthParameterImpl { using Type = void; };

// Free function specializations

template <std::size_t Index, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(*)(Args...)> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(*)(Args...) noexcept> { using Type = typename PackIndexer<Index, Args...>::Type; };

// Class specializations

template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...)> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) const> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) noexcept> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) const noexcept> { using Type = typename PackIndexer<Index, Args...>::Type; };

// Class by-lvalue-ref specializations

template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) &> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) const &> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) & noexcept> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) const & noexcept> { using Type = typename PackIndexer<Index, Args...>::Type; };

// Class by-rvalue-ref specializations

template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) &&> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) const &&> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) && noexcept> { using Type = typename PackIndexer<Index, Args...>::Type; };
template <std::size_t Index, typename Class, typename Ret, typename... Args>
struct NthParameterImpl<Index, Ret(Class::*)(Args...) const && noexcept> { using Type = typename PackIndexer<Index, Args...>::Type; };

/// @brief Index into the types of a function's parameters
/// @tparam Index The index of the parameter to retrieve the type of
/// @tparam T The function pointer type
template <std::size_t Index, typename T>
using NthParameter = typename NthParameterImpl<Index, T>::Type;

/// @brief Helper concept that checks if a type's five constructors (default constructor, copy,
///        copy assignment, move, move assignment) and default destructor are `noexcept`, if available.
template <typename T>
concept FullNoexcept = requires () {
    HANDY_DEFAULT_CONSTRUCTIBLE(T)  ? HANDY_NOEXCEPT_DEFAULT_CONSTRUCTIBLE(T)   : true;
    HANDY_COPY_CONSTRUCTIBLE(T)     ? HANDY_NOEXCEPT_COPY_CONSTRUCTIBLE(T)      : true;
    HANDY_COPY_ASSIGNABLE(T)        ? HANDY_NOEXCEPT_COPY_ASSIGNABLE(T)         : true;
    HANDY_MOVE_CONSTRUCTIBLE(T)     ? HANDY_NOEXCEPT_MOVE_CONSTRUCTIBLE(T)      : true;
    HANDY_MOVE_ASSIGNABLE(T)        ? HANDY_NOEXCEPT_MOVE_ASSIGNABLE(T)         : true;
    HANDY_DESTRUCTIBLE(T)           ? HANDY_NOEXCEPT_DESTRUCTIBLE(T)            : true;
};

/// @brief Helper concept to check if a floating point type is not padded (unlike 80bit `long double`
///        platform-dependent extensions)
template <typename T>
concept UnpaddedFloat = requires () {
    requires (std::floating_point<T>);
    // Don't require `std::numberic_limits<T>::is_iec556` because `std::bfloat16` isn't
    requires (std::numeric_limits<T>::radix == 2);
    requires (
        (
            1 + ( // Sign bit
                // Exponent bits, we have as many bits as the ones required to represent the maximum exponent
                std::bit_width(
                    // We have to make it unsigned to make it work with `std::bit_width`
                    static_cast<std::make_unsigned_t<decltype(std::numeric_limits<T>::max_exponent)>>(
                        std::numeric_limits<T>::max_exponent
                    )
                )
            ) + (std::numeric_limits<T>::digits - 1) // We need to subtract `1` here because the implicit mantissa bit is counted
        ) == sizeof(T) * CHAR_BIT // Check against the size of this type multiplied by the bits we have in a byte
    );
};

/// @brief Helper type for specifying that a compile-time computation is allowed to fail compilation
struct CanFail {};
/// @brief Helper type for specifying that a compile-time computation is not allowed to fail compilation
struct DontFail {};

/// @brief Helper concept for checking if a type is one of the two used to decide how to deal with compile-time
///        computation errors, being `hd::CanFail` and `hd::DontFail`
template <typename T>
concept FailureMethod = std::same_as<T, CanFail> || std::same_as<T, DontFail>;

template <typename T, FailureMethod Fail>
struct SameSizedInt;
// Forward declaration for early specializations

template <typename T, FailureMethod Fail>
requires (sizeof(T) == sizeof(std::uint8_t))
struct SameSizedInt<T, Fail> { using Type = std::uint8_t; };
template <typename T, FailureMethod Fail>
requires (sizeof(T) == sizeof(std::uint16_t))
struct SameSizedInt<T, Fail> { using Type = std::uint16_t; };
template <typename T, FailureMethod Fail>
requires (sizeof(T) == sizeof(std::uint32_t))
struct SameSizedInt<T, Fail> { using Type = std::uint32_t; };
template <typename T, FailureMethod Fail>
requires (sizeof(T) == sizeof(std::uint64_t))
struct SameSizedInt<T, Fail> { using Type = std::uint64_t; };

/// @brief Find the unsigned integer type with the same size as the provided type. By default,
///        compilation fails if there is no integer type available. To avoid this, specify the second
///        optional template parameter as `hd::DontFail`. When no integer type is available, the member
///        type alias is set to `void`
/// @tparam T The type to match the size of
/// @tparam Fail Set to `hd::CanFail`, by default, if compilation is allowed to fail when an integer type
///              of the same size is found, or set to `hd::DontFail` to avoid failing compilation
template <typename T, FailureMethod Fail = CanFail>
struct SameSizedInt {
    using Type = void;
    static_assert(!std::same_as<Fail, CanFail>, "hd::SameSizedInt: No unsigned integer type matches the size of the provided type");
};

template <typename T>
concept LessComparable = requires () {
    { std::declval<T>() < std::declval<T>() } -> std::convertible_to<bool>;
};
template <typename T, typename U>
concept LessComparableWith = requires () {
    { std::declval<T>() < std::declval<U>() } -> std::convertible_to<bool>;
};

template <typename T>
concept LessEqComparable = requires () {
    { std::declval<T>() <= std::declval<T>() } -> std::convertible_to<bool>;
};
template <typename T, typename U>
concept LessEqComparableWith = requires () {
    { std::declval<T>() <= std::declval<U>() } -> std::convertible_to<bool>;
};

template <typename T>
concept MoreComparable = requires () {
    { std::declval<T>() > std::declval<T>() } -> std::convertible_to<bool>;
};
template <typename T, typename U>
concept MoreComparableWith = requires () {
    { std::declval<T>() > std::declval<U>() } -> std::convertible_to<bool>;
};

template <typename T>
concept MoreEqComparable = requires () {
    { std::declval<T>() >= std::declval<T>() } -> std::convertible_to<bool>;
};
template <typename T, typename U>
concept MoreEqComparableWith = requires () {
    { std::declval<T>() >= std::declval<U>() } -> std::convertible_to<bool>;
};

/// @brief Evaluate to a type if a condition is true or to another if the condition is false
/// @tparam Cond The condition
/// @tparam T The type to evaluate to if the condition is true
/// @tparam U The type to evaluate to if the condition is false
template <bool Cond, typename T, typename F>
struct ConditionalType { using Type = T; };
template <typename T, typename F>
struct ConditionalType<false, T, F> { using Type = F; };

template <bool Cond, auto T, auto F>
struct ConditionalValue { static constexpr const auto value = T; };
template <auto T, auto F>
struct ConditionalValue<false, T, F> { static constexpr const auto value = F; };

/// @brief Create a static member containing the maximum of two comparable values
/// @tparam T The first value
/// @tparam U The second value
template <auto X, auto Y>
requires (MoreEqComparableWith<decltype(X), decltype(Y)>)
struct Max { static constexpr const auto value = X >= Y ? X : Y; };

/// @brief Create a member type alias referencing the type with the largest size in
///        the provided set of types
/// @tparam T The first type
/// @tparam ...Us All other types
template <typename T, typename... Us>
struct MaxSized {
    using Type = typename
        ConditionalType<sizeof(T) >= sizeof(typename MaxSized<Us...>::Type),
            T,
            typename MaxSized<Us...>::Type
        >::Type;
};
template <typename T>
struct MaxSized<T> { using Type = T; };

/// @brief Create a static member containing the minimum of two comparable values
/// @tparam T The first value
/// @tparam U The second value
template <auto X, auto Y>
requires (LessEqComparableWith<decltype(X), decltype(Y)>)
struct Min { static constexpr const auto value = X <= Y ? X : Y; };

/// @brief Create a member type alias referencing the type with the smallest size in
///        the provided set of types
/// @tparam T The first type
/// @tparam ...Us All other types
template <typename T, typename... Us>
struct MinSized {
    using Type = typename
        ConditionalType<sizeof(T) <= sizeof(typename MinSized<Us...>::Type),
            T,
            typename MinSized<Us...>::Type
        >::Type;
};
template <typename T>
struct MinSized<T> { using Type = T; };

/// @brief Helper concept to check if an integral type can represent the range of another one
/// @tparam T The first type
/// @tparam U The second type
template <typename T, typename U>
concept CanRepresentRange = requires () {
    requires (std::integral<T> && std::integral<U>);
    requires (
        std::is_signed_v<T> == std::is_signed_v<U> ? (
            std::numeric_limits<T>::digits >= std::numeric_limits<U>::digits
        ) : (
            std::is_signed_v<T> ? (
                // A signed type needs an extra bit to represent the range of an unsigned type
                std::numeric_limits<T>::digits > std::numeric_limits<U>::digits
            ) : false // An unsigned type cannot represent the range of a signed type
        )
    );
};

/// @brief Helper concept to check if a type pack contains another type
/// @tparam T The type to search for
/// @tparam ...Us The type pack to search in
template <typename T, typename... Us>
concept PackContains = requires () {
    requires (sizeof...(Us) != 0);
    requires (std::same_as<T, Us> || ...);
};

/// @brief Retrieve the index of a type in a type pack, evaluating to `~0ULL` if the type
///        is not contained in the pack
/// @tparam T The type to get the index of
/// @tparam ...Us The pack to search in
template <typename T, typename... Us>
struct IndexOfImpl;

template <typename T, typename U, typename... Us>
requires (std::same_as<T, U>)
struct IndexOfImpl<T, U, Us...> {
    static constexpr const std::size_t index = 0;
}; // This is the case that breaks

template <typename T>
struct IndexOfImpl<T> {
    static constexpr const std::size_t index = ~0ULL;
}; // This is the case in which we have no more elements left

template <typename T, typename U, typename... Us>
struct IndexOfImpl<T, U, Us...> {
    static constexpr const std::size_t next = IndexOfImpl<T, Us...>::index;
    static constexpr const std::size_t index = ConditionalValue<
        next == ~0ULL, // If the next one is invalid
        ~0ULL, // We are also invalid
        next + 1 // Otherwise this is what we do
    >::value;
};

template <typename T, typename... Us>
static constexpr const std::size_t IndexOf = IndexOfImpl<T, Us...>::index;

// SentinelTraits implementation

/// @brief A struct that can be specialized to provide sentinel value support for `Option`.
///        
///        A specialized instance must provide a `sentinel_value` `static` `constexpr` member
///        of type `T` with a default value that will be the chosen sentinel value.
///        Optionally, a `static` `constexpr` method called `is_sentinel`, accepting a `T`
///        or `const U&` parameter and returning `bool` may be defined to provide a custom check
///        function for a value of `T` to be a sentinel value.
///        If `sentinel_value` needs to be of a different type `U` or `is_sentinel` needs to
///        accept that same type, a static conversion member function must be provided in the
///        specialization, called `from_t`, accepting a `T` or `const T&` value and returning `U`.
///        The type of `sentinel_value` and of the only parameter of `is_sentinel` must be the same.
///        
///        These are the premade specializations:
///
///        - `SentinelTraits<T*>::sentinel_value = nullptr`
///
///        - `SentinelTraits<T&>::sentinel_value = static_cast<T*>(nullptr)`
///
///        - `SentinelTraits<bool>::sentinel_value = static_cast<std::uint8_t>(2)`
///
///        - `SentinelTraits<float>::sentinel_value = qNaN` (or any floating point type)
///
///        - `SentinelTraits<NonZero<T>>::sentinel_value = 0`
template <typename T>
struct SentinelTraits {};

// Premade `SentinelTraits` specializations

/// @brief This premade `SentinelTraits` specialization treats `nullptr` as a sentinel value
template <typename T>
struct SentinelTraits<T*> {
    static constexpr const T* sentinel_value = nullptr;
    static constexpr bool is_sentinel(const T* const ptr) noexcept { return ptr == nullptr; }
};

/// @brief This premade `SentinelTraits` specialization treats `nullptr` as a sentinel value
template <typename T>
struct SentinelTraits<T&> {
    static constexpr const T* sentinel_value = nullptr;
    static constexpr bool is_sentinel(T* ptr) noexcept { return ptr == nullptr; }
    static constexpr T* from_t(const T& ref) noexcept { return std::addressof(ref); }
};

/// @brief This premade `SentinelTraits` specialization treats the bit pattern `2` as a sentinel value
template <>
struct SentinelTraits<bool> {
    static constexpr const std::uint8_t sentinel_value = 2;
    static constexpr bool is_sentinel(std::uint8_t val) noexcept { return val == 2; }
    static constexpr std::uint8_t from_t(bool val) noexcept { return val ? 1 : 0; }
};

/// @brief Helper struct to `bit_cast` to an array instead of a type
/// @tparam T The type contained by the array
/// @tparam N The number of elements
template <typename T, std::size_t N>
struct DummyArray { T data[N] = {}; };

/// @brief This premade `SentinelTraits` specialization treats a quiet NaN as a sentinel value
/// @tparam T Any unpadded floating point type
template <UnpaddedFloat T>
struct SentinelTraits<T> {
    static constexpr const T sentinel_value = std::numeric_limits<T>::quiet_NaN();
    static constexpr bool is_sentinel(T val) noexcept {
        using Bytes = DummyArray<std::byte, sizeof(T)>;
        // We have a byte array with the qNaN ready
        // We use a qNaN as the byte array because, when we AND the two values, we want to discard
        // the sign and any payload bits that are not the signaling bit, which the qNaN already has active
        // for us so we can use it as a bitmask
        constexpr Bytes qnan = std::bit_cast<Bytes>(sentinel_value);
        Bytes v = std::bit_cast<Bytes>(val);

        // Check and return at the first mismatch
        for (std::size_t i = 0; i < sizeof(T); ++i)
            // AND the two so we only check the bits we care about
            if ((v.data[i] & qnan.data[i]) != qnan.data[i]) return false;

        return true;
    }
};

/// @brief This premade `SentinelTraits` specialization treats the value `0` in any `NonZero<T>`
///        type as a sentinel value
/// @tparam T The integral type contained in the `NonZero<T>` object
template <std::integral T>
struct SentinelTraits<NonZero<T>> {
    static constexpr const T sentinel_value = 0;
    static constexpr bool is_sentinel(T val) noexcept { return sentinel_value == val; }
    static constexpr T from_t(NonZero<T> val) noexcept { return val; }
};

/// @brief Helper concept for checking if a type specializes `SentinelTraits` with a `sentinel_value`
///        member
template <typename T>
concept HasSentinel = requires () {
    // This is the minimum we can do
    SentinelTraits<T>::sentinel_value; // Require a static member
};

/// @brief Helper concept for checking if a type that specializes `SentinelTraits` also provides a
///        valid `is_sentinel` method
template <typename T>
concept HasIsSentinel = requires () {
    requires (HasSentinel<T>);
    {
        SentinelTraits<T>::is_sentinel(
            // Require that we can call a static member function by passing
            // an object of the same type as the sentinel value or a const
            // reference to it (implicit)
            std::declval<std::remove_const_t<decltype(SentinelTraits<T>::sentinel_value)>>()
        )
    } -> std::convertible_to<bool>; // And that it returns some kind of truthiness value
};

/// @brief Helper concept for checking if a specialization of `SentinelTraits` has a valid `from_t` static method
/// @tparam T The type that specializes `SentinelTraits`
/// @tparam U The type of the specialization's `sentinel_value` member and optionally of the first parameter of
///           its `is_sentinel` member function
template <typename T>
concept HasFromT = requires () {
    requires (HasSentinel<T>);
    requires (
        HasIsSentinel<T> ?
        std::same_as< // Check if the types of `sentinel_value` and the first parameter of `is_sentinel` are the same
            std::add_const_t<decltype(SentinelTraits<T>::sentinel_value)>,
            NthParameter<0, decltype(&SentinelTraits<T>::is_sentinel)>>
        : true // We're good for now
    );
    {
        // Check if we can call a `from_t` static method that accepts a value of `T` and returns the type
        // of `sentinel_value`. We don't check for the type of `is_sentinel`'s first parameter because we already
        // checked if it and `sentinel_value` are of the same type
        SentinelTraits<T>::from_t(
            std::declval<T>()
        )
    } -> std::same_as<std::remove_const_t<decltype(SentinelTraits<T>::sentinel_value)>>; // Check the return type
};

/// @brief Helper concept for checking if a specialization of `SentinelTraits` can be used be `Option`
template <typename T>
concept ValidSentinel = requires () {
    requires (HasSentinel<T>);
    requires (HasIsSentinel<T> || std::equality_comparable<T>); // We need either a premade method or equality comparison
    requires (!std::same_as<std::remove_const_t<decltype(SentinelTraits<T>::sentinel_value)>, T> ? // If `sentinel_value` is not `T`
        HasFromT<T> // Check for a valid `from_t` method
        : true // Otherwise we're good
    );
};

/// @brief Helper concept for checking if a value of a type that specializes `SentinelTraits` needs to be converted to
///        match the type of the specialization's `sentinel_value` static member
template <typename T>
concept ShouldConvertSentinel = ValidSentinel<T> &&
    !std::same_as<T, std::remove_const_t<decltype(SentinelTraits<T>::sentinel_value)>>;

/// @brief Helper type for specifying to always use sentinel values when available for `Option`.
///        This is the default behaviour
struct UseSentinel {};
/// @brief Helper type for specifying to never use sentinel values for `Option`
struct NoSentinel {};

/// @brief Helper concept for checking that a type is either `UseSentinel` or `NoSentinel`
template <typename T>
concept SentinelMode = std::same_as<T, UseSentinel> || std::same_as<T, NoSentinel>;

/// @brief Base and fallback implementation of `Option`
/// @tparam T The type the `Option` should hold
/// @tparam Mode `UseSentinel` by default. Set to `NoSentinel` to never use `SentinelTraits` specializations
template <typename T, SentinelMode Mode = UseSentinel>
class OptionBase {
protected:

    /// @brief Member union for optional storage
    union {
        /// @brief Dummy member
        char dummy;
        /// @brief Actual data
        T value;
    };
    /// @brief Flag to know if the object holds a value
    bool valid;

    using Sentinel = SentinelTraits<T>; // Useless here

public:

    /// @brief Member type alias for referring to this type
    using Self = OptionBase<T, Mode>;

    /// @brief Default constructor initializing to `None`
    OptionBase() noexcept : dummy(0), valid(false) {}
    /// @brief `None` constructor 
    OptionBase(NoneType) noexcept : dummy(0), valid(false) {}
    /// @brief `Some(T)` constructor. This requires `T` being movable from the `Some(T)` expression to the internal storage
    /// @param val A `Some(T)` expression
    OptionBase(SomeExpr<T>&& val) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_MOVE_CONSTRUCTIBLE(T))
        : value(std::move(val.value)), valid(true) {}
    /// @brief Construct a `T` value in place
    /// @tparam ...Args Constructor argument types
    /// @param args Constructor arguments
    template <typename... Args>
    OptionBase(std::in_place_t, Args&&... args) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_CONSTRUCTIBLE(T, Args...)) {
        // Could all of this be put in member initializer lists?
        std::construct_at(&value, std::forward<Args>(args)...);
        valid = true; // Set after construction in case it throws
    }

    /// @brief Destructor
    ~OptionBase() HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_DESTRUCTIBLE(T)) {
        if (valid) std::destroy_at(&value);
    }

    /// @brief `None` assignment
    inline constexpr Self& operator=(NoneType) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_DESTRUCTIBLE(T)) { return this->reset(); }
    /// @brief `Some(T)` assignment. This requires `T` to be movable from the `Some(T)` expression to the internal storage
    inline constexpr Self& operator=(SomeExpr<T>&& val) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_MOVE_CONSTRUCTIBLE(T) && HANDY_NOEXCEPT_DESTRUCTIBLE(T))
            requires (HANDY_MOVE_CONSTRUCTIBLE(T)) {
        this->emplace(std::move(val.value));
        return *this;
    }

    /// @brief Check if this object holds a value
    inline constexpr bool is_some() const noexcept { return valid; }
    /// @brief Check if this object doesn't hold a value
    inline constexpr bool is_none() const noexcept { return !valid; }

    /// @brief Construct in place an object of type `T`, destroying the currently live object if present
    /// @tparam ...Args Constructor argument types
    /// @param args Constructor arguments
    template <typename... Args>
    requires (std::constructible_from<T, Args...>)
    inline constexpr T& emplace(Args&&... args) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_CONSTRUCTIBLE(T, Args...) && HANDY_NOEXCEPT_DESTRUCTIBLE(T)) {
        if (valid) {
            valid = false; // Reset before anything so that if destruction or construction throw we're safe
            std::destroy_at(&value);
        }
        std::construct_at(&value, std::forward<Args>(args)...);
        valid = true;
        return value;
    }

    /// @brief Set this object to `None` and destroy the currently live object if present
    inline constexpr Self& reset() HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_DESTRUCTIBLE(T)) {
        bool old = valid;
        valid = false; // Put ourselves in an empty state to prevent corruption if the destructor throws
        if (old) std::destroy_at(&value);
        return *this;
    }
};
/// @brief Base implementation of `Option` relying on `SentinelTraits` specializations
/// @tparam T The type the `Option` should hold
template <typename T>
requires (ValidSentinel<T>)
class OptionBase<T, UseSentinel> {
protected:

    /// @brief Actual data
    T value;

    /// @brief Type alias for the `T` specialization of `SentinelTraits`
    using Sentinel = SentinelTraits<T>;

public:

    /// @brief Member type alias for referencing this type
    using Self = OptionBase<T, UseSentinel>;

    /// @brief Default constructor initializing to `None`
    OptionBase() HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_COPY_CONSTRUCTIBLE(T))
        : value(Sentinel::sentinel_value) {}
    /// @brief `None` constructor
    OptionBase(NoneType) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_COPY_CONSTRUCTIBLE(T))
        : value(Sentinel::sentinel_value) {}
    /// @brief `Some(T)` constructor. This requires `T` being movable from the `Some(T)` expression to the internal storage
    /// @param val A `Some(T)` expression
    OptionBase(SomeExpr<T>&& val) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_MOVE_CONSTRUCTIBLE(T))
        : value(std::move(val.value)) {}
    /// @brief Construct a `T` value in place
    /// @tparam ...Args Constructor argument types
    /// @param args Constructor arguments
    template <typename... Args>
    OptionBase(std::in_place_t, Args&&... args) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_MOVE_CONSTRUCTIBLE(T))
        : value(std::forward<Args>(args)...) {}

    /// @brief Default destructor
    ~OptionBase() HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_DESTRUCTIBLE(T)) = default;

    /// @brief `None` assignment
    inline constexpr Self& operator=(NoneType) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_COPY_CONSTRUCTIBLE(T) && HANDY_NOEXCEPT_DESTRUCTIBLE(T)) {
        return this->reset();
    }
    /// @brief `Some(T)` assignment. This requires `T` being movable from the `Some(T)` expression to the internal storage
    /// @param val A `Some(T)` expression
    inline constexpr Self& operator=(SomeExpr<T>&& val) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_MOVE_CONSTRUCTIBLE(T) && HANDY_NOEXCEPT_DESTRUCTIBLE(T))
            requires (HANDY_MOVE_CONSTRUCTIBLE(T)) {
        this->emplace(std::move(val.value));
        return *this;
    }

    /// @brief Check if this object holds a value with the provided `is_sentinel` method from the `SentinelTraits` specialization
    inline constexpr bool is_some()
            const HANDY_NOEXCEPT_IF (
                HANDY_NOEXCEPT_IF(!Sentinel::is_sentinel(std::declval<NthParameter<0, decltype(&Sentinel::is_sentinel)>>())) &&
                HANDY_NOEXCEPT_IF(Sentinel::from_t(value)) // Check if the conversion would throw
            ) requires (ShouldConvertSentinel<T> && HasIsSentinel<T>) // Here we need to convert
        { return !Sentinel::is_sentinel(Sentinel::from_t(value)); }
    inline constexpr bool is_some()
            const HANDY_NOEXCEPT_EXPR(!Sentinel::is_sentinel(std::declval<NthParameter<0, decltype(&Sentinel::is_sentinel)>>()))
            requires (!ShouldConvertSentinel<T> && HasIsSentinel<T>) // Here we don't
        { return !Sentinel::is_sentinel(value); }

    /// @brief Check if this object holds a value by using regular equality comparison. This requires `T` to be equality comparable
    inline constexpr bool is_some()
            const HANDY_NOEXCEPT_IF (
                HANDY_NOEXCEPT_EQ_COMPARABLE(decltype(Sentinel::sentinel_value)) &&
                HANDY_NOEXCEPT_IF(Sentinel::from_t(value)) // Check if the conversion would throw
            )
            // Here we need to convert. We also use `decltype(Sentinel::sentinel_value)` because we need to convert
            requires (ShouldConvertSentinel<T> && !HasIsSentinel<T> && HANDY_EQ_COMPARABLE(decltype(Sentinel::sentinel_value)))
        { return !(Sentinel::from_t(value) == Sentinel::sentinel_value); }
    inline constexpr bool is_some()
            const HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_EQ_COMPARABLE(T)) // Here we don't need to convert
            requires (!ShouldConvertSentinel<T> && !HasIsSentinel<T> && HANDY_EQ_COMPARABLE(T))
        { return !(value == Sentinel::sentinel_value); }

    /// @brief Check if this object doesn't hold a value with the provided `is_sentinel` method from the `SentinelTraits` specialization
    inline constexpr bool is_none()
            const HANDY_NOEXCEPT_IF (
                HANDY_NOEXCEPT_IF(Sentinel::is_sentinel(std::declval<NthParameter<0, decltype(&Sentinel::is_sentinel)>>)) &&
                HANDY_NOEXCEPT_IF(Sentinel::from_t(value)) // Check if the conversion would throw
            ) requires (ShouldConvertSentinel<T> && HasIsSentinel<T>) // Here we need to convert
        { return Sentinel::is_sentinel(Sentinel::from_t(value)); }
    inline constexpr bool is_none()
            const HANDY_NOEXCEPT_EXPR(Sentinel::is_sentinel(std::declval<NthParameter<0, decltype(&Sentinel::is_sentinel)>>))
            requires (!ShouldConvertSentinel<T> && HasIsSentinel<T>) // Here we don't
        { return Sentinel::is_sentinel(value); }

    /// @brief Check if this object doesn't hold a value by using regular equality comparison. This requires `T` to be equality comparable
    inline constexpr bool is_none()
            const HANDY_NOEXCEPT_IF (
                HANDY_NOEXCEPT_EQ_COMPARABLE(decltype(Sentinel::sentinel_value)) &&
                HANDY_NOEXCEPT_IF(Sentinel::from_t(value)) // Check if the conversion would throw
            )
            // Here we need to convert. We also use `decltype(Sentinel::sentinel_value)` because we need to convert
            requires (ShouldConvertSentinel<T> && !HasIsSentinel<T> && HANDY_EQ_COMPARABLE(decltype(Sentinel::sentinel_value)))
        { return Sentinel::from_t(value) == Sentinel::sentinel_value; }
    inline constexpr bool is_none()
            const HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_EQ_COMPARABLE(T)) // Here we don't need to convert
            requires (!ShouldConvertSentinel<T> && !HasIsSentinel<T> && HANDY_EQ_COMPARABLE(T))
        { return value == Sentinel::sentinel_value; }

    /// @brief Construct in place an object of type `T`, destroying the currently live object if present
    /// @tparam ...Args Constructor argument types
    /// @param args Constructor arguments
    template <typename... Args>
    inline constexpr T& emplace(Args&&... args) HANDY_NOEXCEPT_IF(
            HANDY_NOEXCEPT_CONSTRUCTIBLE(T, Args...) && HANDY_NOEXCEPT_DESTRUCTIBLE(T) && HANDY_NOEXCEPT_IF(this->is_some())) {
        if (this->is_some())
            std::destroy_at(&value);
        std::construct_at(&value, std::forward<Args>(args)...);
        return value;
    }

    /// @brief Set this object to `None` and destroy the currently live object if present
    inline constexpr Self& reset() HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_COPY_CONSTRUCTIBLE(T) && HANDY_NOEXCEPT_DESTRUCTIBLE(T)) {
        this->emplace(Sentinel::sentinel_value);
        return *this;
    }
};
/// @brief Base implementation of `Option`. This is a partial specialization for `bool` that uses the
///        premade `SentinelTraits` specialization if requested
template <>
class OptionBase<bool, UseSentinel> {
protected:

    /// @brief Same-sized storage
    std::uint8_t value;

    using Sentinel = SentinelTraits<bool>; // We actually don't care about Mode

    /// @brief Proxy class that allows treating the contents of this object as a `bool`
    class BoolProxy {
    private:

        OptionBase<bool, UseSentinel>& base; // Provide a few workarounds for us not actually storing a bool
        
    public:

        /// @brief Default constructor
        BoolProxy() noexcept = delete;
        /// @brief Constructor providing a parent
        /// @param b The parent object
        BoolProxy(OptionBase<bool, UseSentinel>& b) noexcept : base(b) {}

        /// @brief Implicit conversion to `bool`
        inline constexpr operator bool() const noexcept { return base.value == 1; }
        /// @brief Assignment of a `bool` value
        inline constexpr BoolProxy& operator=(bool val) noexcept { base.value = val ? 1 : 0; return *this; }

        // Note:
        // This class may be very unsafe, but it is no better than regular references since this code:
        // ```
        // Option<bool> b;
        // auto r = b.emplace(true);
        // b = None;
        // r = true;
        // ```
        // would be as unsafe as its non-`bool`-T counterpart:
        // ```
        // Option<int> i;
        // auto r = i.emplace(123);
        // i = None;
        // r = 123;
        // ```
    };

public:

    /// @brief Member type alias for referencing this type
    using Self = OptionBase<bool, UseSentinel>;

    /// @brief Default constructor initializing to `None`
    OptionBase() noexcept : value(Sentinel::sentinel_value) {}
    /// @brief `None` constructor
    OptionBase(NoneType) noexcept : value(Sentinel::sentinel_value) {}
    /// @brief `Some(bool)` constructor
    OptionBase(std::in_place_t, SomeExpr<bool>&& val) noexcept : value(val.value) {}

    /// @brief Default destructor
    ~OptionBase() noexcept = default;

    /// @brief `None` assignment
    inline constexpr Self& operator=(NoneType) noexcept { return this->reset(); }
    /// @brief `Some(T)` assignment
    inline constexpr Self& operator=(SomeExpr<bool>&& val) noexcept { value = val.value; return *this; }

    /// @brief Check if this object holds a value
    inline constexpr bool is_some() const noexcept { return !Sentinel::is_sentinel(static_cast<std::uint8_t>(value)); }
    /// @brief Check if this object doesn't hold a value
    inline constexpr bool is_none() const noexcept { return Sentinel::is_sentinel(static_cast<std::uint8_t>(value)); }

    /// @brief Set the internal storage to a `bool` value and return a proxy object to it
    inline constexpr BoolProxy emplace(bool val) noexcept { value = val; return BoolProxy(*this); }

    /// @brief Set this object to `None`
    inline constexpr Self& reset() noexcept { value = Sentinel::sentinel_value; return *this; }
};
/// @brief Base implementation of `Option`. This is a partial specialization for `T*` that uses the
///        premade `SentinelTraits` specialization if specified
/// @tparam T A pointer type
template <typename T>
class OptionBase<T*, UseSentinel> {
protected:

    /// @brief Actual data
    T* value;

    /// @brief Member type alias for the `T` specialization of `SentinelTraits`
    using Sentinel = SentinelTraits<T>;

public:

    /// @brief Member type alias for referencing this type
    using Self = OptionBase<T*, UseSentinel>;

    /// @brief Default constructor initializing to `None`
    OptionBase() noexcept : value(Sentinel::sentinel_value) {}
    /// @brief `None` constructor
    OptionBase(NoneType) noexcept : value(Sentinel::sentinel_value) {}
    /// @brief `Some(T*)` constructor
    OptionBase(std::in_place_t, SomeExpr<T*>&& ptr) noexcept : value(ptr) {}

    /// @brief Default destructor
    ~OptionBase() noexcept = default;

    /// @brief `None` assignment
    inline constexpr Self& operator=(NoneType) noexcept { return this->reset(); }
    /// @brief `Some(T*)` assignment
    inline constexpr Self& operator=(SomeExpr<T*>&& val) noexcept { value = val.value; return *this; }

    /// @brief Check if this object holds a value
    inline constexpr bool is_some() const noexcept { return !Sentinel::is_sentinel(value); }
    /// @brief Check if this object doesn't hold a value
    inline constexpr bool is_none() const noexcept { return Sentinel::is_sentinel(value); }

    /// @brief Set the internal storage to a value and return a copy of it
    inline constexpr T* emplace(T* ptr) noexcept { return value = ptr; }

    /// @brief Set this object to `None`
    inline constexpr Self& reset() noexcept { value = Sentinel::sentinel_value; return *this; }
};
/// @brief Base implementation of `Option`. This is a partial specialization for `T&` that uses the
///        premade `SentinelTraits` specialization if specified
/// @tparam T An lvalue reference type
template <typename T>
class OptionBase<T&, UseSentinel> {
protected:

    /// @brief Actual data
    T* value;

    /// @brief Member type alias for the `T` specialization of `SentinelTraits`
    using Sentinel = SentinelTraits<T>;

public:

    /// @brief Member type alias for referencing this type
    using Self = OptionBase<T&, UseSentinel>;

    /// @brief Default constructor initializing to `None`
    OptionBase() noexcept : value(Sentinel::sentinel_value) {}
    /// @brief `None` constructor
    OptionBase(NoneType) noexcept : value(Sentinel::sentinel_value) {}
    /// @brief `Some(T&)` constructor
    OptionBase(std::in_place_t, SomeExpr<T&>&& val) noexcept : value(std::addressof(val.value)) {}

    /// @brief Default destructor
    ~OptionBase() noexcept = default;

    /// @brief `None` assignment
    inline constexpr Self& operator=(NoneType) noexcept { return this->reset(); }
    /// @brief `Some(T&)` assignment
    inline constexpr Self& operator=(SomeExpr<T&>&& val) noexcept { value = std::addressof(val.value); return *this; }

    /// @brief Check if this object holds a value
    inline constexpr bool is_some() const noexcept { return !Sentinel::is_sentinel(value); }
    /// @brief Check if this object doesn't hold a value
    inline constexpr bool is_none() const noexcept { return Sentinel::is_sentinel(value); }

    /// @brief Set the internal storage to a value and return a reference to it
    inline constexpr T& emplace(T& val) noexcept { return value = std::addressof(val); }

    /// @brief Set this object to `None`
    inline constexpr Self& reset() noexcept { value = Sentinel::sentinel_value; return *this; }
};
/// @brief Base implementation of `Option`. This is a partial specialization for `void` that just holds
///        a `bool` flag. The chosen `Mode` is ignored.
///
///        If you are reading this, then why did you need to use an `Option<void>` when you could have used a `bool`
/// @tparam Mode This parameter is ignored
template <SentinelMode Mode>
class OptionBase<void, Mode> {
protected:

    /// @brief Dumb flag
    bool valid;

public:

    /// @brief Member type alias for referencing this type
    using Self = OptionBase<void, Mode>;

    /// @brief Default constructor initializing to `None`
    OptionBase() noexcept : valid(false) {}
    /// @brief `None` constructor
    OptionBase(NoneType) noexcept : valid(false) {}
    /// @brief `Some()` constructor
    OptionBase(SomeExpr<void>&&) noexcept : valid(true) {}
    /// @brief In-place `Some()` constructor
    OptionBase(std::in_place_t, SomeExpr<void>&&) noexcept : valid(true) {}

    /// @brief Default destructor
    ~OptionBase() noexcept = default;

    /// @brief `None` assignment
    inline constexpr Self& operator=(NoneType) noexcept { valid = false; return *this; }
    /// @brief `Some()` assignment
    inline constexpr Self& operator=(SomeExpr<void>&&) noexcept { valid = true; return *this; }

    /// @brief Check if this object holds a value
    inline constexpr bool is_some() const noexcept { return valid; }
    /// @brief Check if this object doesn't hold a value
    inline constexpr bool is_none() const noexcept { return !valid; }

    /// @brief Set this object to hold a value
    inline constexpr void emplace(void) noexcept { valid = true; }

    /// @brief Set this object to `None`
    inline constexpr Self& reset() noexcept { valid = false; return *this; }
};
/// @brief Base implementation of `Option`. This is a partial specialization for `NonZero<T>` types
/// @tparam T The type held by the `NonZero` object
template <std::integral T>
class OptionBase<NonZero<T>, UseSentinel> {
protected:

    /// @brief Integral value
    T value;

    /// @brief Member type alias for the `T` specialization of `SentinelTraits`
    using Sentinel = SentinelTraits<NonZero<T>>;

public:

    /// @brief Member type alias for referencing this type
    using Self = OptionBase<NonZero<T>, UseSentinel>;

    /// @brief Default constructor initializing to `None`
    OptionBase() noexcept : value(Sentinel::sentinel_value) {}
    /// @brief `None` constructor
    OptionBase(NoneType) noexcept : value(Sentinel::sentinel_value) {}
    /// @brief `Some(T)` constructor
    OptionBase(SomeExpr<NonZero<T>>&& val) noexcept : value(Sentinel::from_t(val.value)) {}
    /// @brief In-place constructor
    OptionBase(std::in_place_t, NonZero<T>&& val) noexcept : value(Sentinel::from_t(val)) {}

    /// @brief Default destructor
    ~OptionBase() noexcept = default;

    /// @brief `None` assignment
    inline constexpr Self& operator=(NoneType) noexcept { value = Sentinel::sentinel_value; return *this; }
    /// @brief `Some(T)` assignment
    inline constexpr Self& operator=(SomeExpr<NonZero<T>>&& val) noexcept { value = Sentinel::from_t(val.value); return *this; }

    /// @brief Check if this object contains a value
    inline constexpr bool is_some() const noexcept { return !Sentinel::is_sentinel(value); }
    /// @brief Check if this object doesn't contain a value
    inline constexpr bool is_none() const noexcept { return Sentinel::is_sentinel(value); }

    /// @brief Set the internal storage to a value and return a reference to it
    /// @param val The new value
    inline constexpr T& emplace(NonZero<T> val) noexcept { value = Sentinel::from_t(val); return value; }

    /// @brief Set this object to `None`
    inline constexpr Self& reset() noexcept { value = Sentinel::sentinel_value; }
};

} // namespace impl


// Public aliases

/// @brief Check if any type is not `void`
using impl::NonVoid;

/// @brief The most trivial type to deal with when accepting a parameter of type `T`.
///        This evaluates to `T` if `T` is trivial, otherwise it evaluates to `const T&`
/// @tparam T Any type
template <typename T>
using TrivialType = impl::TrivialType<T>;

/// @brief Index into a type pack
/// @tparam Index The index of the type to retrieve
/// @tparam T The first type
/// @tparam ...Us The other types
template <std::size_t Index, typename T, typename... Us>
using NthType = typename impl::PackIndexer<Index, T, Us...>::Type;

/// @brief Retrieve the type of a function's parameter
/// @tparam Index The index of the parameter to retrieve the type of
/// @tparam T The function pointer type
template <std::size_t Index, typename T>
using NthParameter = impl::NthParameter<Index, T>;

/// @brief Helper concept that checks if a type's five constructors (default constructor,
///        copy, copy assignment, move, move assignment) and default destructor are
///        `noexcept`, if available.
using impl::FullNoexcept;

/// @brief Helper concept to check if a floating point type is not padded (unlike 80bit
///        `long double` platform-dependent extensions)
using impl::UnpaddedFloat;

/// @brief Helper type for specifying that a compile-time computation is allowed to fail compilation
using impl::CanFail;
/// @brief Helper type for specifying that a compile-time computation is not allowed to fail compilation
using impl::DontFail;

/// @brief Helper concept for checking if a type is one of the two used to decide how to deal with compile-time
///        computation errors, being `hd::CanFail` and `hd::DontFail`
using impl::FailureMethod;

/// @brief Find the unsigned integer type with the same size as the provided type. By default,
///        compilation fails if there is no integer type available. To avoid this, specify the second
///        optional template parameter as `hd::DontFail`. When no integer type is available,
///        this will evaluate to `void`
/// @tparam T The type to match the size of
/// @tparam Fail Set to `hd::CanFail`, by default, if compilation is allowed to fail when an integer type
///              of the same size is found, or set to `hd::DontFail` to avoid failing compilation
template <typename T, FailureMethod Fail = CanFail>
using SameSizedInt = typename impl::SameSizedInt<T, Fail>::Type;

/// @brief Helper concept to check if a value of any type can be compared with the "less-than" operator
///        against another value of the same type
using impl::LessComparable;
/// @brief Helper concept to check if a value of any type can be compared with the "less-than" operator
///        against a value of another type
using impl::LessComparableWith;
/// @brief Helper concept to check if a value of any type can be compared with the "less-than-or-equal" operator
///        against another value of the same type
using impl::LessEqComparable;
/// @brief Helper concept to check if a value of any type can be compared with the "less-than-or-equal" operator
///        against a value of another type
using impl::LessEqComparableWith;
/// @brief Helper concept to check if a value of any type can be compared with the "more-than" operator
///        against another value of the same type
using impl::MoreComparable;
/// @brief Helper concept to check if a value of any type can be compared with the "more-than" operator
///        against a value of another type
using impl::MoreComparableWith;
/// @brief Helper concept to check if a value of any type can be compared with the "more-than-or-equal" operator
///        against another value of the same type
using impl::MoreEqComparable;
/// @brief Helper concept to check if a value of any type can be compared with the "more-than-or-equal" operator
///        against a value of another type
using impl::MoreEqComparableWith;

/// @brief Evaluate to a type if a condition is true or to another if the condition is false
/// @tparam Cond The condition
/// @tparam T The type to evaluate to if the condition is true
/// @tparam U The type to evaluate to if the condition is false
template <bool Cond, typename T, typename F>
using ConditionalType = typename impl::ConditionalType<Cond, T, F>::Type;

/// @brief Evaluate to the maximum of two comparable values
/// @tparam T The first value
/// @tparam U The second value
template <auto X, auto Y>
requires (MoreEqComparableWith<decltype(X), decltype(Y)>)
static constexpr const auto Max = impl::Max<X, Y>::value;

/// @brief Evaluate to the type with the largest size in the provided set of types
/// @tparam T The first type
/// @tparam ...Us All other types
template <typename T, typename... Us>
using MaxSized = typename impl::MaxSized<T, Us...>::Type;

/// @brief Evaluate to the minimum of two comparable values
/// @tparam T The first value
/// @tparam U The second value
template <auto X, auto Y>
requires (LessEqComparableWith<decltype(X), decltype(Y)>)
static constexpr const auto Min = impl::Min<X, Y>::value;

/// @brief Evaluate to the type with the smallest size in the provided set of types
/// @tparam T The first type
/// @tparam ...Us All other types
template <typename T, typename... Us>
using MinSized = typename impl::MinSized<T, Us...>::Type;

/// @brief Helper concept to check if an integral type can represent the range of another one
/// @tparam T The first type
/// @tparam U The second type
using impl::CanRepresentRange;
/// @brief Helper concept to check if a type pack contains another type
/// @tparam T The type to search for
/// @tparam ...Us The type pack to search in
using impl::PackContains;
/// @brief Retrieve the index of a type in a type pack, evaluating to `~0ULL` if the type
///        is not contained in the pack
/// @tparam T The type to get the index of
/// @tparam ...Us The pack to search in
using impl::IndexOf;

/// @brief Specify that `SentinelTraits` specializations should be used
using impl::UseSentinel;
/// @brief Specify that `SentinelTraits` specializations should not be used
using impl::NoSentinel;

/// @brief Alias for an `Ok(T)` expression
template <typename T>
using Ok = impl::OkExpr<T>;
/// @brief Alias for an `Err(E)` expression
template <typename E>
using Err = impl::ErrExpr<E>;

/// @brief Alias for a `Left(L)` expression
template <typename L>
using Left = impl::LeftExpr<L>;
/// @brief Alias for a `Right(R)` expression
template <typename R>
using Right = impl::RightExpr<R>;

/// @brief Alias for a `Some(T)` expression
template <typename T>
using Some = impl::SomeExpr<T>;

/// @brief Global `None`
inline constexpr impl::NoneType None {};

/// @brief A struct that can be specialized to provide sentinel value support for `Option`.
///
///        A specialized instance must provide a `sentinel_value` `static` `constexpr` member
///        of type `T` with a default value that will be the chosen sentinel value.
///        Optionally, a `static` `constexpr` method called `is_sentinel`, accepting a `T`
///        or `const U&` parameter and returning `bool` may be defined to provide a custom check
///        function for a value of `T` to be a sentinel value.
///        If `sentinel_value` needs to be of a different type `U` or `is_sentinel` needs to
///        accept that same type, a static conversion member function must be provided in the
///        specialization, called `from_t`, accepting a `T` or `const T&` value and returning `U`.
///        The type of `sentinel_value` and of the only parameter of `is_sentinel` must be the same.
///
///        These are the premade specializations:
///
///        - `SentinelTraits<T*>::sentinel_value = nullptr`
///
///        - `SentinelTraits<T&>::sentinel_value = static_cast<T*>(nullptr)`
///
///        - `SentinelTraits<bool>::sentinel_value = static_cast<std::uint8_t>(2)`
///
///        - `SentinelTraits<float>::sentinel_value = qNaN` (or any floating point type)
///
///        - `SentinelTraits<NonZero<T>>::sentinel_value = 0`
using impl::SentinelTraits;

/// @brief Rust-like `Option` type with support for sentinel values
/// @tparam T The type the `Option` should hold
/// @tparam Mode Set to `UseSentinel` to use sentinel values when available (see `SentinelTraits`),
///              or to `NoSentinel` to avoid using them. `UseSentinel` is the default behaviour
template <typename T, impl::SentinelMode Mode = impl::UseSentinel>
class Option : private impl::OptionBase<T, Mode> {
private:

    using Base = impl::OptionBase<T, Mode>; // Simple alias
    using Base::value; // Super dumb

public:

    using Base::Base; // Constructors
    using Base::is_some; // All the other methods
    using Base::is_none;
    using Base::emplace;
    using Base::reset;
    using Base::operator=; // Assignments

    /// @brief Member type alias for referencing this type
    using Self = Option<T, Mode>;

    /// @brief Default constructor initializing to `None`
    Option() HANDY_NOEXCEPT_EXPR(Base()) : Base() {}
    /// @brief `None` constructor
    Option(impl::NoneType) HANDY_NOEXCEPT_EXPR(Base()) : Base() {}
    /// @brief `Some(T)` constructor. This requires `T` being movable from the `Some(T)` expression to the internal storage
    /// @param val A `Some(T)` expression
    Option(Some<T>&& val) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_MOVE_CONSTRUCTIBLE(T))
        : Base(std::in_place, std::move(val.value)) {}
    /// @brief Construct an object out of a type convertible to `T`
    /// @tparam U The type convertible to `T`
    /// @param val A `Some(U)` expression
    template <typename U>
    requires (!std::same_as<T, std::remove_cvref_t<U>> && std::convertible_to<U, T>)
    Option(Some<U>&& val) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_CONSTRUCTIBLE(T, U))
        : Base(std::in_place, std::move(val.value)) {} // This allows implicit conversion for constructors

    /// @brief Assign this object to an object of a type convertible to `T`
    /// @tparam U The type convertible to `T`
    /// @param val A `Some(U)` expression
    template <typename U>
    requires (!std::same_as<T, std::remove_cvref_t<U>> && std::convertible_to<U, T>)
    inline constexpr Self& operator=(Some<U>&& val) HANDY_NOEXCEPT_IF(HANDY_NOEXCEPT_CONSTRUCTIBLE(T, U) && HANDY_NOEXCEPT_DESTRUCTIBLE(T)) {
        this->emplace(std::move(val.value));
        return *this;
    }

    /// @brief Return the value stored by this object, if `None`, an `std::runtime_error` exception is thrown
    inline constexpr T& unwrap() & {
        if (this->is_none()) throw std::runtime_error("hd::Option.unwrap(): Option is None");
        return value;
    }
    /// @brief Return the value stored by this object, if `None`, an `std::runtime_error` exception is thrown
    inline constexpr const T& unwrap() const& {
        if (this->is_none()) throw std::runtime_error("hd::Option.unwrap(): Option is None");
        return value;
    }
    /// @brief Return and move out the value stored by this object, if `None`, an `std::runtime_error` exception is thrown
    inline constexpr T&& unwrap() && {
        if (this->is_none()) throw std::runtime_error("hd::Option.unwrap(): Option is None");
        return std::move(value); // Move it out
    }

    /// @brief Operator overload for unwrap
    inline constexpr T& operator*() & { return this->unwrap(); }
    /// @brief Operator overload for unwrap
    inline constexpr const T& operator*() const& { return this->unwrap(); }
    /// @brief Operator overload for unwrap
    inline constexpr T&& operator*() && { return this->unwrap(); }

    /// @brief Return the value stored by this object, if `None`, return the specified value
    /// @param fallback The value to return if this object is `None`
    inline constexpr T unwrap_or(impl::TrivialType<T> fallback) & HANDY_NOEXCEPT_EXPR(this->is_none()) {
        return this->is_none() ? fallback /* should this be moved? */ : value;
    }
    /// @brief Return and move out the value stored by this object, if `None`, return the specified value
    /// @param fallback The value to return if this object is `None`
    inline constexpr T unwrap_or(impl::TrivialType<T> fallback) && HANDY_NOEXCEPT_EXPR(this->is_none()) {
        return this->is_none() ? fallback /* same here? */ : std::move(value);
    }

    /// @brief Return the value stored by this object, if `None`, an `std::runtime_error` exception is thrown with a custom message
    /// @param msg The custom message
    inline constexpr T& expect(std::string_view msg) & {
        if (this->is_none()) throw std::runtime_error(msg.data());
        return value;
    }
    /// @brief Return the value stored by this object, if `None`, an `std::runtime_error` exception is thrown with a custom message
    /// @param msg The custom message
    inline constexpr const T& expect(std::string_view msg) const& {
        if (this->is_none()) throw std::runtime_error(msg.data());
        return value;
    }
    /// @brief Return and move out the value stored by this object, if `None`, an `std::runtime_error` exception is thrown with a custom message
    /// @param msg The custom message
    inline constexpr T&& expect(std::string_view msg) && {
        if (this->is_none()) throw std::runtime_error(msg.data());
        return std::move(value);
    }

    /// @brief Transform the value stored by this object, if not `None`, by passing it to a callable
    ///        object that returns an `Option` containing any type
    /// @tparam Fn The type of the callable object
    /// @param fn The callable object
    template <typename Fn>
    inline constexpr auto map(Fn&& fn) && HANDY_NOEXCEPT_IF(
            HANDY_NOEXCEPT_IF(this->is_some()) && HANDY_NOEXCEPT_IF(std::invoke(std::forward<Fn>(fn), std::move(value))))
            requires (HANDY_MOVE_CONSTRUCTIBLE(T)) {
        using U = std::invoke_result_t<Fn, T>;
        if (this->is_some()) return Option<U>(Some(std::invoke(std::forward<Fn>(fn), std::move(value))));
        return Option<U>(None);
    }

    /// @brief Transform the value stored by this object by passing it to a callable object that returns an `Option` of any type.
    ///        If this object is `None`, this function returns the same `Option` type that would be returned by the callable, holding `None`
    /// @tparam Fn The type of the callable object
    /// @param fn The callable object
    template <typename Fn>
    inline constexpr auto and_then(Fn&& fn) && HANDY_NOEXCEPT_IF(
            HANDY_NOEXCEPT_IF(this->is_some()) && HANDY_NOEXCEPT_IF(std::invoke(std::forward<Fn>(fn), std::move(value))))
            requires (HANDY_MOVE_CONSTRUCTIBLE(T)) {
        using Ret = std::invoke_result_t<Fn, T>;
        if (this->is_some()) return std::invoke(std::forward<Fn>(fn), std::move(value));
        return Ret(None); // How can we enforce that fn must return an Option with some kind of type we don't know?
    }

    /// @brief Return and move out this object, if `None`, return the object returned by a callable object
    /// @tparam Fn The type of the callable object
    /// @param fn The callable object
    template <typename Fn>
    inline constexpr Self&& or_else(Fn&& fn) && HANDY_NOEXCEPT_IF(
            HANDY_NOEXCEPT_IF(this->is_some()) && HANDY_NOEXCEPT_IF(std::invoke(std::forward<Fn>(fn))))
            requires (HANDY_MOVE_CONSTRUCTIBLE(T)) {
        if (this->is_some()) return std::move(*this);
        return std::move(std::invoke(std::forward<Fn>(fn)));
    }

    /// @brief Compare two objects for equality. This requires `T` to be equality comparable
    /// @param other The other object to compare
    inline constexpr bool operator==(const Self& other) const HANDY_NOEXCEPT_EXPR(this->is_none()) requires (HANDY_EQ_COMPARABLE(T)) {
        if (this->is_none() || other.is_none()) return false;
        return value == other.value;
    }
    /// @brief Compare two objects for inequality. This requires `T` to be equality comparable
    /// @param other The other object to compare
    inline constexpr bool operator!=(const Self& other) const HANDY_NOEXCEPT_EXPR(this->is_none()) requires (HANDY_EQ_COMPARABLE(T)) {
        return !(*this == other);
    }
    /// @brief Implicitly cast this object to `bool` checking if it holds a value
    inline constexpr operator bool() const HANDY_NOEXCEPT_EXPR(this->is_some()) { return this->is_some(); }
};
/// @brief Partial specialization of `Option` for `void` holding a `bool` flag and ignoring the chosen `Mode`.
///
///        If you are reading this, then why did you need to use an `Option<void>` when you could have used a `bool`
/// @tparam Mode This parameter is ignored
template <impl::SentinelMode Mode>
class Option<void, Mode> : private impl::OptionBase<void, Mode> {
private:

    using Base = impl::OptionBase<void, Mode>; // Alias for simplicity
    using Base::valid; // Must use this too

public:

    /// @brief Member type alias for referencing this type
    using Self = Option<void, Mode>;

    using Base::Base; // Constructors
    using Base::is_some; // All the other methods
    using Base::is_none;
    using Base::emplace;
    using Base::reset;
    using Base::operator=; // Assignments

    /// @brief Default constructor initializing to `None`
    Option() noexcept : Base() {}
    /// @brief `None` constructor
    Option(impl::NoneType) noexcept : Base() {}
    /// @brief `Some()` constructor
    Option(Some<void>&&) noexcept : Base(Some()) {}

    /// @brief If `None`, an `std::runtime_error` exception is thrown
    inline constexpr void unwrap() const {
        if (this->is_none()) throw std::runtime_error("hd::Option.unwrap(): Option is None");
        // We have nothing to do lol
    }

    /// @brief If `None`, an `std::runtime_error` exception is thrown with a custom message
    inline constexpr void expect(std::string_view msg) const {
        if (this->is_none()) throw std::runtime_error(msg.data());
    }

    /// @brief Return and move out this object, if `None`, return the object returned by a callable object
    /// @tparam Fn The type of the callable object
    /// @param fn The callable object
    template <typename Fn>
    inline constexpr Self&& or_else(Fn&& fn) && HANDY_NOEXCEPT_EXPR(std::invoke(std::forward<Fn>(fn))) {
        if (this->is_some()) return std::move(*this);
        return std::invoke(std::forward<Fn>(fn));
    }

    /// @brief Compare two objects for equality
    /// @param other The other object to compare
    inline constexpr bool operator==(const Self& other) const noexcept { return valid == other.valid; }
    /// @brief Compare two objects for inequality
    /// @param other The other object to compare
    inline constexpr bool operator!=(const Self& other) const noexcept { return !(*this == other); }
    /// @brief Implicitly cast this object to `bool` checking if it holds a value
    inline constexpr operator bool() const noexcept { return this->is_some(); }
};

/// @brief Integral type wrapper used to enforce that the contained value is not zero
/// @tparam T The contained integral type
template <std::integral T>
class NonZero {
private:

    /// @brief Actual value
    T value;

public:

    /// @brief Member type alias for referencing this type
    using Self = NonZero<T>;

    /// @brief Default constructor
    NonZero() noexcept = delete;
    /// @brief Checked constructor. This will throw `std::logic_error` if the provided value is zero
    /// @param val The value to construct the wrapper with
    NonZero(T val) {
        if (val == 0) throw std::logic_error("hd::NonZero: Trying to set integral to zero");
        value = val;
    }
    template <typename U>
    requires (!std::same_as<std::remove_cvref_t<T>, U> && std::convertible_to<U, T>)
    NonZero(TrivialType<U> val) {
        T v = val; // Convert
        if (v == 0) throw std::logic_error("hd::NonZero: Trying to set integral to zero");
        value = v;
    }
    /// @brief Default destructor
    ~NonZero() noexcept = default;

    /// @brief Checked assignment. This will throw `std::logic_error` if the provided value is zero
    /// @param val The value to assign
    inline constexpr Self& operator=(T val) {
        if (val == 0) throw std::logic_error("hd::NonZero: Trying to set integral to zero");
        value = val;
        return *this;
    }
    /// @brief Checked implicitly-converted assignment. This will throw `std::logic_error` if the
    ///        provided value is zero
    /// @tparam U The type to convert from
    /// @param val The value to assign
    template <typename U>
    requires (!std::same_as<std::remove_cvref_t<T>, U> && std::convertible_to<U, T>)
    inline constexpr Self& operator=(TrivialType<U> val) {
        T v = val;
        if (v == 0) throw std::logic_error("hd::NonZero: Trying to set integral to zero");
        value = v;
        return *this;
    }

    /// @brief Create an object, returning an `Option` that may hold it if the value wasn't zero,
    ///        or that may not if the value was zero. Therefore this function won't throw
    /// @param val The value to construct the wrapper with
    static constexpr Option<Self> create(T val) noexcept {
        if (val == 0) return None;
        return Some(Self::create_unchecked(val)); // No double checks
    }
    /// @brief Create an object, implicitly converting from another type, returning an `Option`
    ///        that may hold it if the value wasn't zero, or that may not if the value was zero.
    ///        Therefore this function won't throw
    /// @tparam U The type to convert from
    /// @param val The value to construct the wrapper with
    template <typename U>
    requires (!std::same_as<std::remove_cvref_t<T>, U> && std::convertible_to<U, T>)
    static constexpr Option<Self> create(TrivialType<U> val) noexcept {
        T v = val;
        return Self::create(v); // DRY
    }

    /// @brief Create an object without ANY checks on the provided value. It is FULL responsibility of the
    ///        CALLER to guarantee that the value isn't zero or that it will be handled properly if it is
    /// @param val The value to construct the wrapper with
    static constexpr Self create_unchecked(T val) noexcept { Self self = { .value = val }; return self; }
    /// @brief Create an object, implicitly converting from another type, without ANY checks on the provided
    ///        value. It is FULL responsibility of the CALLER to guarantee that the value isn't zero or that
    ///        it will be handled properly if it is
    /// @tparam U The type to convert from
    /// @param val The value to construct the wrapper with
    template <typename U>
    requires (!std::same_as<std::remove_cvref_t<T>, U> && std::convertible_to<U, T>)
    static constexpr Self create_unchecked(TrivialType<U> val) noexcept { Self self = { .value = val }; return self; }

    /// @brief Assign a value of the contained integral type without ANY checks on the provided value.
    ///        It is FULL responsibility of the CALLER to guarantee that the value isn't zero or that it
    ///        will be handled properly if it is
    /// @param val The value to assign
    inline constexpr Self& set_unchecked(T val) noexcept { value = val; return *this; }
    /// @brief Assign a value of the contained integral type, implicitly converting from another type,
    ///        without ANY checks on the provided value. It is FULL responsibility of the CALLER to guarantee
    ///        that the value isn't zero or that it
    /// @tparam U The type to convert from
    /// @param val The value to assign
    template <typename U>
    requires (!std::same_as<std::remove_cvref_t<T>, U> && std::convertible_to<U, T>)
    inline constexpr Self& set_unchecked(TrivialType<U> val) noexcept { T v = val; return this->set_unchecked(v); }

    /// @brief Implicitly convert this wrapper object back to the contained integral type for full
    ///        expression support
    inline constexpr operator T() const noexcept { return value; }
    /// @brief Implicitly convert this wrapper object to another compatible type
    /// @tparam U The type to convert to
    template <typename U>
    requires (!std::same_as<std::remove_cvref_t<T>, U> && std::convertible_to<T, U>)
    inline constexpr operator U() const noexcept { return value; }
};


// Utility functions

template <std::integral T, std::integral... Us>
inline constexpr MaxSized<T, Us...> max(T t, Us... us) noexcept {
    // Stopping condition
    if constexpr (sizeof...(Us) == 0) return t;
    else {
        MaxSized<T, Us...> m = max<>(us...); // We upcast here
        return t >= m ? t : m;
    }
}

template <std::integral T, std::integral... Us>
inline constexpr MaxSized<T, Us...> min(T t, Us... us) noexcept {
    // Stopping condition
    if constexpr (sizeof...(Us) == 0) return t;
    else {
        MaxSized<T, Us...> m = min<>(us...); // We upcast here
        return t <= m ? t : m;
    }
}

} // namespace hd

#endif // HANDY_HPP
