
# Todo

In order of priority:

- Implement `Result<T, E>` (Rust-like `Result`)
- Implement `Either<L, R>` (Rust-like `Either`, which is the exact same as `Result`)
- Implement `max` as a variadic function accepting many integral types, not necessarily the
  same, and make a `min` counterpart
- Add `using`s outside the `hd` namespace for things like `Option<T>` and expression structs
  with a macro `HANDY_NO_USING` that turns off these exports
- Add a `float_fmt` function that accepts a floating point type and an enum with options
  on how to format a string that is returned. This function should format the binary fields separately,
  the calculations on how to reconstruct the represented number, hex views of the whole number or
  the separate fields
- Add a `fixp_fmt` function that accepts an integer type and an enum with format options, returning
  a string with a fixed point number represented as the bits in the integer
- Add an `as_base<>` function that returns a string with a given integer represented in a base (1, 2, 3,
  4, 8, 10, 16, 32, 62 and 64) passed as a template parameter with a `static_assert` checking for it to be
  supported
- Add a `SameSizedInt` templated type alias that evaluates to an unsigned integer type of the same size
  of the type, otherwise fail a `static_assert` and explain it with a string
- Write `readme.md`
