# Task 3 – Short-Circuit and Bitwise Operations

## Build & Run
```bash
gcc -Wall -o shortcircuit_bitwise shortcircuit_bitwise.c
./shortcircuit_bitwise
```

## Evidence Highlights
- Counter function proves `&&` and `||` skip the second operand when the result is already known.
- Bitwise `&` / `|` always evaluate both sides → side effects always execute.
- Five warning flags implemented with set / clear / toggle / test using `|`, `& ~`, `^`, `&`.
- Predicted register value after sequence matched observed value (0x1A).
- Precedence and signedness warnings documented.

## Alternative
Bit-packed flags are memory-efficient and fast for flag-heavy controllers; a Boolean array is more readable for occasional use.
