# Can AI review low-level C? Testing an AI code review of my _printf

Published on Medium: https://medium.com/@123lam098/can-ai-review-low-level-c-testing-an-ai-code-review-of-my-printf-eccc969c28e1

## Introduction

`_printf` is a small reimplementation of the C library's `printf`, written by a team of two for Holberton School. This analysis is individual. It supports `%c`, `%s`, `%%`, `%d` and `%i`, and it writes directly with the `write` system call.

I gave the whole codebase to an AI tool (Claude) and asked for a review. I then checked its claims against the code, the C standard and test runs. I did not modify the code. I wanted to know how far the review can be trusted, not how to improve `_printf`.

The implementation has three parts:

- `_printf` in `_printf.c` walks the format string and selects a handler with an if/else chain.
- `print_char`, `print_string` and `print_int` each take the `va_list`, read one argument and print it.
- `print_unsigned_recursive` in `print_number.c` prints the digits of a number, one per call.

There is no buffer and no dynamic allocation.

## Focus area: error handling and edge cases

A `printf` function trusts its format string. The compiler cannot fully check a variadic call, so a NULL pointer, an unfinished `%` or a failed `write` must be handled at run time. The return value is also the only way the caller learns that something failed.

This area suits this codebase because most of its risk sits there. With no `malloc` and no buffer, memory management and buffering offer much less to examine.

## AI prompt

This is the exact prompt:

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

## Summary of AI feedback

The AI returned eleven findings. It rated two as high severity: passing `va_list` by value to the helpers, and ignoring the return value of `write`.

Four were medium: negating `INT_MIN`, a trailing `%`, unparsed width modifiers, and one system call per character. The other five were low: recursion depth, `count` overflow, no format checking by the compiler, the if/else chain, and an outdated README and binary.

It also listed strengths: NULL handling, `va_end` on both exit paths, and no leak risk.

## Critical evaluation

Each finding, with the severity the AI gave it, the evidence and the verdict:

- **`va_list` passed by value (high).** The 32-bit build prints `1 1` for `_printf("%d %d", 1, 2)`. Correct and useful.
- **`write` result unchecked (high).** With stdout closed, `_printf("abc")` returns -3. Correct and useful.
- **`INT_MIN` negation (medium).** UBSan reports it on 32-bit only, and the output is still right. Correct, platform-dependent.
- **Trailing `%` returns -1 after output (medium).** glibc also returns -1, but printed nothing in my test. Incomplete.
- **Width not parsed (medium).** `[%5d] [%d]` with 1, 2 prints `[%5d] [1]`. Correct, outside the supported specifiers.
- **One `write` per character (medium).** 38 output characters, 38 calls. Correct, but a design choice.
- **Recursion risks the stack (low).** At most 10 levels of 48 bytes. Misleading.
- **`count` overflow (low).** Needs more than 2 billion characters. Generic.
- **No compiler format checking (low).** Not a defect in behavior. Generic.
- **If/else chain (low).** Five specifiers. Superficial.
- **Outdated README and binary (low).** The committed binary has no `print_int`. Correct and useful.

### Where the AI was right

**The `write` finding is the most important one in my focus area.** `_printf` adds every `write` result to `count`. When `write` fails it returns -1, and that value is added like a character count. With stdout closed, `_printf("abc")` returned -3 instead of -1.

A caller that tests for `== -1` would miss this failure. A partial failure is worse, because the result can still be a believable positive number.

**The `va_list` finding was invisible in normal testing.** The C standard (C11 7.16) says that once a called function uses `va_arg` on a `va_list`, its value in the caller is indeterminate. On 64-bit Linux, `va_list` is an array type, so the helper changes the caller's copy and everything works. In a 32-bit build it is a plain pointer passed by value:

```
_printf("%d %d", 1, 2)
64-bit: 1 2
32-bit: 1 1
```

With `%s %d %c`, the 32-bit build printed an unrelated number where 7 was expected. The return values also looked normal, so a test that only checks them would not catch the first case.

### Where I disagree

**Recursion is not a stack risk here.** A 32-bit unsigned integer has at most 10 decimal digits, so the depth is at most 10. At 48 bytes per frame in my build, that is under 500 bytes. The AI repeated a general rule about recursion without working out the bound.

**The trailing `%` finding is incomplete.** The AI presented returning -1 as a problem in itself. The C standard leaves an incomplete specifier undefined, and glibc returned -1 as well. The real difference is that `_printf` has already written `abc`, while glibc wrote nothing in my test.

**The system call finding ignores context.** One `write` per character is slow, and the count confirms it. But it also keeps the code simple and free of buffer overflow and flushing bugs. For this stage of the project it is a trade-off, not a defect.

**The overflow, format attribute and if/else comments are generic.** They could be attached to almost any student `printf` and say little about this code.

### What the AI left unclear

The AI did not separate what breaks today from what breaks on another platform. The `va_list` and `INT_MIN` findings have no visible effect on 64-bit Linux. I agree with "high" for `va_list` because the output is wrong elsewhere, but a reader could think the program is broken now.

### What I could not verify

I did not test 64-bit Windows, where `long` is 32 bits and the `INT_MIN` issue should also apply. I also tested glibc's trailing `%` behavior on one version only (2.39).

## Reflection on AI as a reviewer

**Strengths.** The AI knew a rule in the standard that ordinary 64-bit tests would never reveal. It also read across files, linking the helpers' signatures to the loop in `_printf`.

**Limitations.** It gave a bounded recursion and a real portability bug the same confident tone. It did not work out the limits of the values involved, and it did not know which constraints came from the assignment.

**Risks in low-level C.** In C, wrong code can still print the right output. `INT_MIN` printed correctly on 32-bit even while UBSan reported undefined behavior. So neither a confident review nor a passing test is proof on its own.

## Conclusion

AI is worth using on systems code as a source of hypotheses. It pointed to two real defects that the sample `main.c` does not reveal.

It should not be the authority that approves the code. Of eleven findings, four were generic or misleading and one was incomplete. To tell them apart, I needed a 32-bit build, a sanitizer, a system call trace and the C standard. I would trust an AI finding in C only after reproducing it or tracing it to a rule in the standard.
