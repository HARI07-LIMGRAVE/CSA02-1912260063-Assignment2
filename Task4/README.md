# Task 4 – Engineer Loops and Control Flow

## Build
```bash
gcc -Wall -o batch_loop batch_loop.c
./batch_loop
```

## Loop Choices Justified
- **do-while**: single-record validation (must attempt read at least once)
- **while**: main batch until sentinel (zero or more records)
- **for**: would be used for fixed-count summary or retry loops

## Evidence
- Interactive / piped input tested with mixed valid, negative, malformed and sentinel.
- break used for clean sentinel exit; continue for skip of bad records.
- Sentinel handles empty batch naturally; known-count alternative discussed.

## Alternative
goto-based control is possible but harder to verify and maintain; structured loops preferred.
