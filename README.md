# holbertonschool-printf

`_printf` is a small custom implementation of the C standard library function `printf`, written as a team project for Holberton School. It writes formatted output to standard output and returns the number of characters printed.

## Prototype

```c
int _printf(const char *format, ...);
```

Returns the number of characters printed, or `-1` if `format` is `NULL` or ends with a single `%`.

## Supported specifiers

| Specifier | Output |
| --- | --- |
| `%c` | A single character |
| `%s` | A string (`(null)` if the pointer is `NULL`) |
| `%%` | A percent sign |
| `%d`, `%i` | A signed decimal integer |

An unknown specifier is printed as it is, for example `%y` prints `%y`.

## Files

| File | Role |
| --- | --- |
| `_printf.c` | `_printf`, `print_char` and `print_string` |
| `print_number.c` | `print_int` and `print_unsigned_recursive` |
| `main.h` | Includes and prototypes |
| `main.c` | Sample program |

## Requirements and constraints

- Linux, compiled with `gcc` using the `gnu89` standard
- Output uses the `write` system call only, with no buffer and no dynamic allocation
- Flags, width, precision and length modifiers are not supported

## Compilation and usage

```sh
git clone https://github.com/OutOfScript/holbertonschool-printf.git
cd holbertonschool-printf
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c -o printf
./printf
```

Output of the sample program:

```
Hello Lama
Character: A
Percentage: %
```

## Examples

```c
#include "main.h"

int main(void)
{
	int len;

	len = _printf("%s has %d files\n", "Project", 4);
	_printf("Length: %i\n", len);
	_printf("%s\n", (char *)NULL);
	return (0);
}
```

```
Project has 4 files
Length: 20
(null)
```

## Testing notes

Cases to check when testing:

- `_printf(NULL)` returns `-1`
- `_printf("abc%")` prints `abc` and returns `-1`
- `%d` with `INT_MIN` and `INT_MAX`
- `%s` with a `NULL` pointer

## Known limitations

- The return value of `write` is not checked, so a failed write gives a wrong count.
- The `va_list` is passed by value to the helpers. This works on 64-bit Linux, but a 32-bit build prints wrong values when there is more than one argument.

## AI code review

- [ANALYSIS.md](ANALYSIS.md): classification of the review findings
- [POST.md](POST.md): full write-up
