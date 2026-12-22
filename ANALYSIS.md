# AI-assisted code review: analysis

Individual analysis of the `_printf` codebase in this repository. The code was not modified. The full write-up is in [POST.md](POST.md).

## 1. Codebase

Analyzed: our own `_printf` implementation, written by a team of two.

| File | Role |
| --- | --- |
| `_printf.c` | `_printf` walks the format string and selects a handler with an if/else chain. Also holds `print_char` and `print_string`. |
| `print_number.c` | `print_int` reads the integer and prints the sign. `print_unsigned_recursive` prints the digits, one per call. |
| `main.h` | Prototypes and includes. |
| `main.c` | Small sample program. |

Supported specifiers: `%c`, `%s`, `%%`, `%d`, `%i`. Output goes directly through `write`, with no buffer and no dynamic allocation.

## 2. Focus area

**Error Handling & Edge Cases.**

The compiler cannot fully check a variadic call, so a NULL pointer, an unfinished `%` or a failed `write` must be handled at run time. The return value is the only way the caller learns that something failed. With no `malloc` and no buffer, most of the risk in this codebase sits in this area.

## 3. Prompt

Exact prompt given to the AI tool:

```
You are acting as a code reviewer for a C project: a custom implementation of
printf called _printf. The entire codebase is provided (_printf.c,
print_number.c, main.h, main.c, README.md).
Review the code and give feedback on:
1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions
For every finding, name the file and function, explain the concrete scenario in
which it matters, and give a severity (high, medium, low).
Do not rewrite the code, do not optimize it, and do not provide fixed versions.
I only want your assessment.
```

## 4. Classification of the findings

| # | Finding | AI severity | Evidence | Category |
| --- | --- | --- | --- | --- |
| 1 | `va_list` passed by value | High | 32-bit build prints `1 1` for `_printf("%d %d", 1, 2)` | Correct and useful |
| 2 | `write` result unchecked | High | With stdout closed, `_printf("abc")` returns -3 | Correct and useful |
| 3 | `INT_MIN` negation | Medium | UBSan reports it on 32-bit only, output still right | Correct, platform-dependent |
| 4 | Trailing `%` returns -1 after output | Medium | glibc also returns -1, but printed nothing | Incomplete |
| 5 | Width not parsed | Medium | `[%5d] [%d]` with 1, 2 prints `[%5d] [1]` | Correct, outside the supported specifiers |
| 6 | One `write` per character | Medium | 38 output characters, 38 calls | Correct, but a design choice |
| 7 | Recursion risks the stack | Low | At most 10 levels of 48 bytes | Misleading |
| 8 | `count` overflow | Low | Needs more than 2 billion characters | Generic |
| 9 | No compiler format checking | Low | Not a defect in behavior | Generic |
| 10 | If/else chain | Low | Only five specifiers | Superficial |
| 11 | Outdated README and binary | Low | The committed binary has no `print_int` | Correct and useful |

## 5. Focus area findings

- **Unchecked `write` (agree).** `_printf` adds every `write` result to `count`, so a failure is added as -1. A caller that tests for `== -1` misses it, and a partial failure can still return a believable positive number.
- **Trailing `%` (partly disagree).** Returning -1 is not the problem, since glibc does the same. The real difference is that `_printf` has already written the text before the `%`.
- **`INT_MIN` (agree, with a limit).** It is undefined behavior only where `long` is 32 bits. It has no visible effect on 64-bit Linux.

## 6. Not verified

- 64-bit Windows, where `long` is 32 bits.
- glibc's trailing `%` behavior on versions other than 2.39.
