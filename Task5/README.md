# Task 5 – Measure, Test and Recommend

## Build
```bash
gcc -Wall -o measure_control measure_control.c
./measure_control
```

## Evidence
- Branch-covering test matrix for both designs.
- Instrumented counters for condition evaluations, iterations and validation calls.
- Same workload measured on two control-flow designs.
- Recommendation: flatter design with early validation (Design B) for clarity, extensibility and side-effect safety.

## Alternative Concept
Condition ordering matters when evaluation has cost or side effects (e.g. audit logging). Place inexpensive or pure tests first.
