#ifndef HANDY_HPP
#define HANDY_HPP

#include <concepts>
#include <variant>
#include <cstdint>
#include <string_view>
#include <limits> // std::numeric_limits
#include <functional> // std::invoke()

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

#define HANDY_EQ_COMPARABLE(type)                   std::equality_comparable<T>

/// @brief Handy data types for everyday use
namespace hd {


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
///        There are the premade specializations:
///
///        - `SentinelTraits<T*>::sentinel_value = nullptr`
///
///        - `SentinelTraits<T&>::sentinel_value = static_cast<T*>(nullptr)`
///
///        - `SentinelTraits<bool>::sentinel_value = static_cast<std::uint8_t>(2)`
///
///        - `SentinelTraits<float>::sentinel_value = qNaN` (or any floating point type)
template <typename T>
struct SentinelTraits {};

// Premade `SentinelTraits` specializations

/// @brief This premade `SentinelTraits` specialization treats `nullptr` as a sentinel value
template <typename T>
struct SentinelTraits<T*> {
    static constexpr const T* sentinel_value = nullptr;
    static constexpr bool is_sentinel(T* ptr) noexcept { return ptr == nullptr; }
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

/// @brief This premade `SentinelTraits` specialization treats a quiet NaN as a sentinel value
/// @tparam T Any floating point type
template <typename T>
requires (std::is_floating_point_v<T>)
struct SentinelTraits<T> {
    static constexpr const T sentinel_value = std::numeric_limits<T>::quiet_NaN();
    static constexpr bool is_sentinel(T val) noexcept {
        // NaNs are the only values that don't compare equal to themselves
        return val != val; // TODO: must check if it is qNaN too
    }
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
    } -> std::same_as<bool>; // And that it returns bool
};

/// @brief Helper concept for checking if a specialization of `SentinelTraits` has a valid `from_t` static method
/// @tparam T The type that specializes `SentinelTraits`
/// @tparam U The type of the specialization's `sentinel_value` member and optionally of the first parameter of
///           its `is_sentinel` member function
template <typename T, typename U>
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
        (HasFromT<T, std::remove_const_t<decltype(SentinelTraits<T>::sentinel_value)>>) // Check for a valid `from_t` method
        : true // Otherwise we're good
    );
};

/// @brief Helper concept for checking if a value of a type that specializes `SentinelTraits` needs to be converted to
///        match the type of the specialization's `sentinel_value` static member
template <typename T>
concept ShouldConvertSentinel = requires () {
    requires (ValidSentinel<T>);
    requires (
        std::same_as<T, std::remove_const_t<decltype(SentinelTraits<T>::sentinel_value)>> ?
        false : true // If they are the same we don't need to convert
    );
};

/// @brief Helper type for specifying to always use sentinel values when available for `Option`.
///        This is the default behaviour
struct UseSentinel {};
/// @brief Helper type for specifying to never use sentinel values for `Option`
struct NoSentinel {};

/// @brief Helper concept for checking that a type is either `UseSentinel` or `NoSentinel`
template <typename T>
concept SentinelMode = std::same_as<T, UseSentinel> || std::same_as<T, NoSentinel>;

/// @brief Base and fallback implementation of `Option`
/// @tparam T The type the option should hold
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
/// @tparam T 
/// @tparam Mode 
template <typename T, SentinelMode Mode>
requires (std::same_as<Mode, UseSentinel> && ValidSentinel<T>)
class OptionBase<T, Mode> {
protected:

    /// @brief Actual data
    T value;

    /// @brief Type alias for the `T` specialization of `SentinelTraits`
    using Sentinel = SentinelTraits<T>;

public:

    /// @brief Member type alias for referencing this type
    using Self = OptionBase<T, Mode>;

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
                ( ShouldConvertSentinel<T> ? // If we should convert, check if the conversion would throw
                HANDY_NOEXCEPT_IF(Sentinel::from_t(value)) : true )
            )
            requires (HasIsSentinel<T>)
        { return !Sentinel::is_sentinel(ShouldConvertSentinel<T> ? Sentinel::from_t(value) : value); }
    /// @brief Check if this object holds a value by using regular equality comparison. This requires `T` to be equality comparable
    inline constexpr bool is_some()
            const HANDY_NOEXCEPT_IF (
                HANDY_NOEXCEPT_EQ_COMPARABLE(T) &&
                ( ShouldConvertSentinel<T> ? // If we should convert, check if the conversion would throw
                HANDY_NOEXCEPT_IF(Sentinel::from_t(value)) : true )
            )
            requires (!HasIsSentinel<T> && HANDY_EQ_COMPARABLE(T))
        { return !((ShouldConvertSentinel<T> ? Sentinel::from_t(value) : value) == Sentinel::sentinel_value); }
    /// @brief Check if this object doesn't hold a value with the provided `is_sentinel` method from the `SentinelTraits` specialization
    inline constexpr bool is_none()
            const HANDY_NOEXCEPT_IF (
                HANDY_NOEXCEPT_IF(Sentinel::is_sentinel(std::declval<NthParameter<0, decltype(&Sentinel::is_sentinel)>>())) &&
                ShouldConvertSentinel<T> ? // If we should convert, check if the conversion would throw
                HANDY_NOEXCEPT_IF(Sentinel::from_t(value)) : true
            )
            requires (HasIsSentinel<T>)
        { return Sentinel::is_sentinel(ShouldConvertSentinel<T> ? Sentinel::from_t(value) : value); }
    /// @brief Check if this object doesn't hold a value by using regular equality comparison. This requires `T` to be equality comparable
    inline constexpr bool is_none()
            const HANDY_NOEXCEPT_IF (
                HANDY_NOEXCEPT_EQ_COMPARABLE(T) &&
                ( ShouldConvertSentinel<T> ? // If we should convert, check if the conversion would throw
                HANDY_NOEXCEPT_IF(Sentinel::from_t(value)) : true )
            )
            requires (!HasIsSentinel<T> && HANDY_EQ_COMPARABLE(T))
        { return (ShouldConvertSentinel<T> ? Sentinel::from_t(value) : value) == Sentinel::sentinel_value; }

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
/// @tparam Mode This argument is ignored
template <typename T, SentinelMode Mode>
requires (std::same_as<Mode, UseSentinel>)
class OptionBase<T*, Mode> {
protected:

    /// @brief Actual data
    T* value;

    /// @brief Member type alias for the `T` specialization of `SentinelTraits`
    using Sentinel = SentinelTraits<T>;

public:

    /// @brief Member type alias for referencing this type
    using Self = OptionBase<T*, Mode>;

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
template <typename T, SentinelMode Mode>
requires (std::same_as<Mode, UseSentinel>)
class OptionBase<T&, Mode> {
protected:

    /// @brief Actual data
    T* value;

    /// @brief Member type alias for the `T` specialization of `SentinelTraits`
    using Sentinel = SentinelTraits<T>;

public:

    /// @brief Member type alias for referencing this type
    using Self = OptionBase<T&, Mode>;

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
    /// @brief In place `Some()` constructor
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

} // namespace impl

// Public aliases

/// @brief Check if any type is not `void`
template <typename T>
using NonVoid = impl::NonVoid<T>;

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
template <typename T>
using FullNoexcept = impl::FullNoexcept<T>;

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
/// @brief Partial specialization of `Option` for `void` holding a `bool` flag and ignoring the chosen `Mode`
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

} // namespace hd

#endif // HANDY_HPP
