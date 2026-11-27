
# Todo

In order of priority:

- Make `TrivialType<T>` be available outside `hd::impl`
- Implement `NonVoid<T>` (for checking if a type is not `void`)
- Implement `NthArgumentType` (for getting the type of function parameters)
- Implement `FullNoexcept<T>` (for checking if a type's five constructors are `noexcept`, if they are available)
- Implement `NonZero<I>` (nonzero integral with sentinel support for `Option<T>`)
- Implement `Result<T, E>` (Rust-like `Result`)
- Implement `Either<L, R>` (Rust-like `Either`, which is the exact same as `Result`)
- Implement `max` as a variadic function accepting many integral types, not necessarily the same
