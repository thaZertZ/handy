
# Todo

In order of priority:

- Implement `NonZero<I>` (nonzero integral with sentinel support for `Option<T>`)
- Ensure that the floating point specialization of `SentinelTraits` checks for a `qNaN`
  besides only checking for any kind of `NaN`
- Implement `Result<T, E>` (Rust-like `Result`)
- Implement `Either<L, R>` (Rust-like `Either`, which is the exact same as `Result`)
- Implement `max` as a variadic function accepting many integral types, not necessarily the same
- Add `using`s outside the `hd` namespace for things like `Option<T>` and expression structs
  with a macro `HANDY_NO_USING` that turns off these exports
- Write `readme.md`
