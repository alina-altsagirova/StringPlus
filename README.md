# StringPlus

Custom implementation of the `string.h` library in C, including advanced formatting functions (`sprintf`, `sscanf`) and additional string processing utilities. This library provides a comprehensive set of functions for string manipulation, developed as a static library `s21_string.a`. The project adheres to strict memory management rules and follows the behavior of the standard POSIX.1-2017 library.

* **Standard Library:** Implementation of all core `string.h` functions (prefixed with `s21_`).
* **Advanced Formatting:** Full support for `s21_sprintf` and `s21_sscanf` with a wide range of specifiers, flags, and modifiers.
* **Special Utilities:** Additional string processing functions inspired by the C# String class (e.g., `to_upper`, `to_lower`, `insert`, `trim`).
* **Custom Error Handling:** Platform-specific error arrays for `s21_strerror`.

* **Language:** C11 (gcc compiler).
* **Standard:** POSIX.1-2017.
* **Code Style:** Google C++ Style Guide.
* **Character Set:** Single-byte ASCII encoding.
* **Architecture:** Structured programming without code duplication.

## Testing & Quality Assurance

* **Unit Testing:** Full coverage using the **Check** library.
* **Verification:** Comparison with the standard `string.h` implementation.
* **Code Coverage:** Minimum **80%** per function, monitored via `gcov`.
* **Stability:** Strict adherence to standard library logic for memory and emergency situations.

 
## Supported Format Modifiers (sprintf/sscanf)

* **Specifiers:** `c`, `d`, `i`, `e`, `E`, `f`, `g`, `G`, `o`, `s`, `u`, `x`, `X`, `p`, `%`, `n`.
* **Flags:** `-`, `+`, `(space)`, `#`, `0`.
* **Width/Precision:** Support for numbers and dynamic arguments (`*`).
* **Length:** `h`, `l`, `L`.


