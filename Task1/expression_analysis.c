/*
 * TASK 1 – Diagnose Expressions and Operator Behaviour
 * Course: CSA02 - C Programming
 * Student: Hariprashanth B
 * Register Number: 1912260063
 * Faculty: Gayathri Gurunathan | Slot B
 *
 * Context: Campus transport fare calculation
 * Fare formula (intended):
 *   base_rate depends on vehicle category
 *   distance_charge = distance * base_rate
 *   peak_surcharge  = distance_charge * 0.20 (if peak)
 *   subtotal        = distance_charge + peak_surcharge
 *   final_fare      = subtotal * 0.70   (30% student concession)
 */

#include <stdio.h>

/* Helper to print expression evaluation steps */
void print_separator(const char *title) {
    printf("\n========== %s ==========\n", title);
}

int main(void) {
    /* ============================================================
     * PART A: Intended calculation as named steps + operators used
     * ============================================================ */
    print_separator("PART A: Intended Named-Step Calculation");

    double distance = 12.5;          /* km */
    int vehicle_cat = 2;             /* 1=Bike, 2=Car, 3=Bus */
    int is_peak = 1;                 /* 1 = peak hour */
    int is_student = 1;              /* 1 = student */

    double base_rate;                /* assignment */
    if (vehicle_cat == 1) base_rate = 4.0;       /* relational + assignment */
    else if (vehicle_cat == 2) base_rate = 8.0;
    else base_rate = 3.0;

    double distance_charge = distance * base_rate;           /* arithmetic * */
    double peak_surcharge  = is_peak ? distance_charge * 0.20 : 0.0; /* conditional ?: and * */
    double subtotal        = distance_charge + peak_surcharge; /* arithmetic + */
    double final_fare      = is_student ? subtotal * 0.70 : subtotal; /* conditional and * */

    printf("Distance          : %.2f km\n", distance);
    printf("Vehicle category  : %d\n", vehicle_cat);
    printf("Peak hour?        : %d\n", is_peak);
    printf("Student?          : %d\n", is_student);
    printf("Base rate         : %.2f\n", base_rate);
    printf("Distance charge   : %.2f\n", distance_charge);
    printf("Peak surcharge    : %.2f\n", peak_surcharge);
    printf("Subtotal          : %.2f\n", subtotal);
    printf("Final fare        : %.2f\n", final_fare);

    printf("\nOperators used:\n");
    printf("  Arithmetic : * +\n");
    printf("  Relational : ==\n");
    printf("  Logical    : (none in this path; could use && for combined conditions)\n");
    printf("  Conditional: ? :\n");
    printf("  Assignment : =\n");

    /* ============================================================
     * PART B: Four expressions – predict then verify
     * ============================================================ */
    print_separator("PART B: Precedence & Associativity Analysis");

    int a = 10, b = 4, c = 2, d = 3;

    /* Expression 1: a + b * c / d   (left-to-right for * / of same precedence) */
    printf("\nExpression 1: a + b * c / d\n");
    printf("  Values: a=%d, b=%d, c=%d, d=%d\n", a, b, c, d);
    printf("  Prediction: * and / have higher precedence than +\n");
    printf("              b*c = 8, then 8/d = 8/3 = 2 (integer), then 10+2 = 12\n");
    int r1 = a + b * c / d;
    printf("  Actual result: %d\n", r1);
    printf("  Match: %s\n", (r1 == 12) ? "YES" : "NO");

    /* Expression 2: a > b && c < d || a == 10   (&& higher than ||) */
    printf("\nExpression 2: a > b && c < d || a == 10\n");
    printf("  Prediction: (a>b && c<d) || (a==10)\n");
    printf("              (10>4 && 2<3) || true  => (true && true) || true => true\n");
    int r2 = a > b && c < d || a == 10;
    printf("  Actual result: %d (1=true)\n", r2);

    /* Expression 3: a = b = c = 5   (right-associative assignment) */
    printf("\nExpression 3: a = b = c = 5\n");
    printf("  Prediction: right-associative => a = (b = (c = 5))\n");
    a = b = c = 5;
    printf("  After: a=%d, b=%d, c=%d\n", a, b, c);

    /* Expression 4: ~a & b | c     (bitwise, ~ highest, then & then |) */
    a = 10; b = 4; c = 2;   /* restore */
    printf("\nExpression 4: ~a & b | c   (a=10, b=4, c=2)\n");
    printf("  Prediction: ~ has highest precedence, then & higher than |\n");
    printf("              ~10 = -11 (two's complement), -11 & 4 = 4, 4 | 2 = 6\n");
    int r4 = ~a & b | c;
    printf("  Actual result: %d\n", r4);

    /* ============================================================
     * PART C: Integer division & implicit conversion
     * ============================================================ */
    print_separator("PART C: Integer Division & Type Conversion");

    int dist_int = 15;
    int rate_int = 8;
    /* Wrong: integer division loses fraction */
    int wrong_charge = dist_int * rate_int / 100 * 20;  /* intended 20% but order wrong */
    printf("Wrong (integer-heavy): dist*rate/100*20 = %d  (lost precision)\n", wrong_charge);

    /* Corrected without changing business rule (20% of distance*rate) */
    double correct_charge = dist_int * rate_int * 0.20;
    printf("Corrected (promote early): dist * rate * 0.20 = %.2f\n", correct_charge);

    /* Another classic: (5/2)*3.0 vs 5/2.0*3 */
    printf("\nFurther demo:\n");
    printf("  (5/2)*3.0 = %.1f   (integer division first)\n", (5/2)*3.0);
    printf("  5/2.0*3   = %.1f   (floating division)\n", 5/2.0*3);

    /* ============================================================
     * PART D: Undefined / unsequenced behaviour
     * ============================================================ */
    print_separator("PART D: Undefined / Unsequenced Behaviour");

    printf("Example of unsequenced modification: i = i++ + ++i;\n");
    printf("This has undefined behaviour in C because i is modified more than once\n");
    printf("between sequence points without intervening sequence point.\n");
    printf("MUST be rewritten using temporary variables or sequenced statements.\n\n");

    int i = 5;
    /* Safe rewrite */
    int temp1 = i;          /* old value */
    i = i + 1;              /* ++i effect first in original intent is unclear, so we choose clear steps */
    int temp2 = i;
    i = temp1 + temp2;      /* just an illustration of forcing sequence */
    printf("Safe sequential version starting from 5 ends with i = %d\n", i);
    printf("(Exact original intent is undefined; never write such expressions.)\n");

    /* ============================================================
     * PART E: Compact vs intermediate variables (complexity analysis)
     * ============================================================ */
    print_separator("PART E: Compact Expression vs Intermediate Variables");

    printf("Compact form:\n");
    printf("  final = (is_student) ? ((is_peak ? dist*rate*1.2 : dist*rate)*0.7) : (is_peak ? dist*rate*1.2 : dist*rate);\n");
    printf("  Operation count: roughly 5-7 arithmetic + 2-3 conditionals\n");
    printf("  Temporary storage: compiler may use registers\n");
    printf("  Maintainability: LOW – hard to debug, change rates, or add logging\n\n");

    printf("Named intermediate form (recommended):\n");
    printf("  base = dist * rate;\n");
    printf("  with_peak = is_peak ? base * 1.2 : base;\n");
    printf("  final = is_student ? with_peak * 0.7 : with_peak;\n");
    printf("  Operation count: similar, but clearer\n");
    printf("  Temporary storage: 2-3 named doubles (readable)\n");
    printf("  Maintainability: HIGH – easy to insert validation, logging, unit tests\n");

    return 0;
}
