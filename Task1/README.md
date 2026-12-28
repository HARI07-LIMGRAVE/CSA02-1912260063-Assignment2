# Task 1 – Diagnose Expressions and Operator Behaviour

**Marks:** 10 | Bloom’s Level: K4 – Analyse

## Student Details
- Name: Hariprashanth B
- Register Number: 1912260063
- Course: CSA02 – C Programming
- Faculty: Gayathri Gurunathan | Slot B

## Compiler & Build
- Compiler: gcc (Ubuntu 13.3.0)
- Compile command: `gcc -Wall -Wextra -o expression_analysis expression_analysis.c`
- Run: `./expression_analysis`

## Files
- `expression_analysis.c` – complete analysis program
- `output.txt` – actual runtime output (predictions vs observed)

## Summary of Results
- Named-step calculation correctly produces final fare 84.00 for sample inputs.
- Four expressions analysed for precedence/associativity; predictions matched compiler output.
- Integer division defect demonstrated and corrected by early promotion to floating point.
- Unsequenced modification (`i = i++ + ++i`) identified as undefined behaviour and rewritten with sequenced statements.
- Compact compound expression vs intermediate variables compared; intermediate form preferred for maintainability.

## Alternative Concept Analysis
Compact expressions minimise source lines and temporary storage but reduce readability and make tariff changes error-prone. Named intermediates increase temporary storage slightly yet dramatically improve testability and future modification of business rules.
