
# Changelog

- Made `TrivialType<T>` available outside `hd::impl`
- Implemented `NonVoid<T>` (for checking if a type is not `void`)
- Implemented `NthArgumentType` (for getting the type of function parameters)
- Implemented `FullNoexcept<T>` (for checking if a type's five constructors and destructor are `noexcept`, if they are available)
