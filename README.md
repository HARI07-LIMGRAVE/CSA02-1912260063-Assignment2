# CSA02-1912260063-Assignment2

**Course:** CSA02 – C Programming  
**Assignment:** 2 – Expression Analysis, Decision Engineering and Iterative Control  
**Student:** Hariprashanth B  
**Register Number:** 1912260063  
**Faculty:** Gayathri Gurunathan  
**Slot:** B  

## Repository Structure
```
CSA02-1912260063-Assignment2/
├── README.md                 (this file)
├── Task1/
│   ├── expression_analysis.c
│   ├── output.txt
│   └── README.md
├── Task2/
│   ├── fare_decision.c
│   ├── output.txt
│   └── README.md
├── Task3/
│   ├── shortcircuit_bitwise.c
│   ├── output.txt
│   └── README.md
├── Task4/
│   ├── batch_loop.c
│   ├── output.txt
│   └── README.md
└── Task5/
    ├── measure_control.c
    ├── output.txt
    └── README.md
```

## Compiler & Environment
- Compiler: gcc (Ubuntu 13.3.0 / any ISO C99 compatible)
- Compile any task: `gcc -Wall -Wextra -o <name> <name>.c`
- Run: `./<name>`

## How to Run Each Task
1. `cd Task1 && gcc -Wall -o expression_analysis expression_analysis.c && ./expression_analysis`
2. `cd Task2 && gcc -Wall -o fare_decision fare_decision.c && ./fare_decision`
3. `cd Task3 && gcc -Wall -o shortcircuit_bitwise shortcircuit_bitwise.c && ./shortcircuit_bitwise`
4. `cd Task4 && gcc -Wall -o batch_loop batch_loop.c && ./batch_loop`  (interactive or pipe input)
5. `cd Task5 && gcc -Wall -o measure_control measure_control.c && ./measure_control`

## Progressive Commits
Each Task folder was developed and committed separately with meaningful messages.

## Reflection (150–200 words)

One important design decision was the consistent use of early validation guards and named intermediate variables instead of deeply nested or highly compact expressions. This made every control path easy to follow and instrument.

The most significant defect exposed by testing appeared in Task 4 when malformed non-numeric input was fed to `scanf`. Without proper buffer clearing the loop could misbehave; the addition of an explicit clear-to-newline after a failed conversion fixed the issue and demonstrated why input validation must be defensive.

A future improvement would be to separate the pure business logic (fare calculation, flag operations) into header/source pairs and drive all tests from a non-interactive test harness that records coverage automatically. This would raise confidence when the same modules are later scaled from a single campus route to multiple campuses.

The combination of short-circuit-aware logic, well-ordered decisions, and structured loops with clear break/continue usage prevented the classic classes of defects (unsequenced modifications, fall-through surprises, infinite loops on bad data) that the assignment deliberately targets.
