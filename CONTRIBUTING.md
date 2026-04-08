# Development Guide

## Project Structure

```
src/
  functions/            # one function per .c file
    memchr.c
    memcmp.c
    memcpy.c
    ...
  functions/            # unit tests next to implementations
    memchr_test.c
    memcmp_test.c
    ...
  utils/                # helper code not part of string.h
    parser.c
    parser.h
    ...
  include/
    s21_string.h        # library header
  Makefile              # builds lib, tests, and gcov report
  tests.c               # collects all *_test.c and runs Check
```

---

## Git Flow

We use **Git Flow** workflow
It helps to keep development organized when several people work on the same codebase

### Main branches

* **main** — stable production-ready version
* **develop** — main working branch for integration
* **feature/*** — short-lived branches for specific tasks

### Example: adding a button

1. Create `feature/add-button` from `develop`
2. Make your changes and commit them
3. Merge `develop` back into your feature branch
4. Fix conflicts if any appear
5. When ready, merge your feature into `develop`

### Why merge develop into your feature

Since multiple developers can work in parallel, conflicts might appear in `develop`
Each cotnributor resolves them locally first — this keep `develop` clean

**Important**
Don’t push directly to `develop`
All work should go through feature branches

---

## Commit Rules

We use **Conventional Commits** format for keep messages clear and consistent
It also makes changelog generation much easier

### Commit message format

```
type(scope): description
```

* Only english
* Max 98 characters
* Use imperative mood (`add`, not `added`)

### Types

* **feat** — new feature
* **fix** — bug fix
* **docs** — docs only
* **style** — formatting, no logic changes
* **refactor** — refactoring without new features or fixes
* **perf** — performance improvement
* **test** — new or updated tests
* **build** — build system or dependencies
* **ci** — CI/CD configuration
* **chore** — maintenance or small updates
* **revert** — revert previous commit

### Scope

Use affected module or file name (for example `button`, `auth`, `api`)

### Examples

```
feat(button): add primary button
fix(auth): handle invalid token error
style(app): adjust header spacing
```

---

## Code Layout

### functions/

This folder holds:

* Implementations of `string.h` functions (one per file)
* Their tests (`*_test.c`) right next to sources

The header file located in `include/s21_string.h`
When compiling, include it with `-Iinclude`

### utils/

Contains helper code that is not part of `string.h`
but can be reused across the library

---

## Naming Guidelines

* Names should describe what code actually does
  Avoid abbreviations unless they are standard (e.g. original string.h names)
  Examples: `parse_format_string();` `calculate_padding();` `copy_bytes();`

* Boolean variables or functions start with `is_`,
  like `is_valid_char` or `is_empty`

* Use `const` for evrything that should not change,
  unless the assignment explicitly forbids it (for example, to match `string.h` behavior)

* Short local names are fine: `i` `j` `k` `idx` `len` `ch` `ptr` `tmp` `buf`, `res`

* In nested loops, avoid `ijk` if it reduces clarity
  For instance, `options_i` and `args_i` are clearer than just `i` and `j`
