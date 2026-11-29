
# Changelog

- Implemented `NonZero<T>` (nonzero integral with sentinel support for `Option<T>`)
- Ensured that the floating point specialization of `SentinelTraits` checks for a `qNaN`
  besides only checking for any kind of `NaN`
- Added an `UnpaddedFloat` concept to check if it is compatible with the `SentinelTraits`
  specialization for floats
- Fixed comment typos
- Added a `DummyArray` struct to allow calling `std::bit_cast` on an array-like type
- Simplified specialization constraints on `OptionBase`
- Fixed constraints on the `is_some` and `is_none` methods of the specialization of `OptionBase`
  that used `SentinelTraits` not being exhaustive enough
- Documented every new change
