# Task 2 – Design Robust Decision Logic

**Marks:** 10 | Bloom’s: K4 / K5

## Build
```bash
gcc -Wall -o fare_decision fare_decision.c
./fare_decision
```

## Key Evidence
- else-if ladder and switch-based (after band mapping) implementations provided.
- Boundary tests cover: negative, zero, just-below, exact, just-above every threshold, max valid, out-of-range.
- Missing-break fall-through demonstrated.
- Switch is **not** a direct replacement for relational ranges; a discrete mapping step is required first.
- Design defended: else-if preferred for clarity and continuous ranges.

## Alternative Analysis
Lookup table wins when tariffs change often (edit data, not code). Nested/else-if wins for small static rule sets on clarity.
