
# Todo

- Implement `Result<T, E>` (Rust-like `Result`)
- Implement `Either<L, R>` (Rust-like `Either`, which is the exact same as `Result`)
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
- Make `max` and `min` functions return a type that can safely represent the range of all provided types,
  erroring at compile-time if not possible
- Write `readme.md`
