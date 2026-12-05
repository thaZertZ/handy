
# Changelog

- Added feature macros
- Added a `SameSizedInt` type alias that evaluates to the unsigned integer
  type with the same size as the provided type
- Added comparison concepts
- Added `ConditionalType` and `ConditionalValue` helpers
- Added compile-time `Max` and `Min` helpers
- Added runtime `max` and `min` functions
- Added `MaxSized` and `MinSized` type aliases evaluating to the type with the
  largest size in a pack
- Added a `CanRepresentRange` helper to check if an integral can represent the
  range of another integral
- Added a `PackContains` helper to check if a type pack contains a given type
- Added an `IndexOf` helper to retrieve the index of a type in a type pack
- Loosened constraints on `HasIsSentinel`, only requiring the `is_sentinel`
  method to return a type convertible to `bool`
- 
