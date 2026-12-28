/*
 * TASK 5 – Measure, Test and Recommend Control Strategy
 * Student: Hariprashanth B | 1912260063
 */

#include <stdio.h>
#include <stdint.h>

/* Instrumentation counters */
static int cond_evals = 0;
static int loop_iters = 0;
static int validate_calls = 0;

int validate(double d) {
    validate_calls++;
    cond_evals++;          /* the range check itself */
    return (d >= 0.0 && d <= 200.0);
}

/* Design A: nested if / else-if ladder */
double process_A(double dist, int student, int peak) {
    loop_iters++;
    if (!validate(dist)) return -1.0;
    double rate = 8.0;
    double charge = dist * rate;
    if (peak) { cond_evals++; charge *= 1.20; }
    if (student) { cond_evals++; charge *= 0.70; }
    return charge;
}

/* Design B: early-exit + flatter decisions */
double process_B(double dist, int student, int peak) {
    loop_iters++;
    if (!validate(dist)) return -1.0;
    double charge = dist * 8.0;
    /* cheaper / more likely condition first if profiling shows benefit */
    if (student) { cond_evals++; charge *= 0.70; }
    if (peak)    { cond_evals++; charge *= 1.20; }
    return charge;
}

int main(void) {
    printf("=== TASK 5: Measurement & Recommendation ===\n\n");

    /* Test suite covering branches */
    struct { double d; int s; int p; const char *desc; } suite[] = {
        {-5, 1, 0, "invalid negative"},
        {0, 1, 0, "zero distance"},
        {3, 1, 0, "short student off-peak"},
        {3, 0, 1, "short normal peak"},
        {10, 1, 1, "medium student peak"},
        {20, 0, 0, "long normal off-peak"},
        {250, 1, 1, "out-of-range"}
    };
    int n = sizeof(suite)/sizeof(suite[0]);

    printf("Branch-oriented Test Matrix (Design A)\n");
    printf("%-25s %8s %6s %6s %10s\n", "Case", "Dist", "Stud", "Peak", "Result");
    for (int i = 0; i < n; i++) {
        double r = process_A(suite[i].d, suite[i].s, suite[i].p);
        printf("%-25s %8.1f %6d %6d %10.2f\n",
               suite[i].desc, suite[i].d, suite[i].s, suite[i].p, r);
    }

    printf("\n--- Measurements Design A ---\n");
    printf("Condition evaluations : %d\n", cond_evals);
    printf("Loop / call iterations: %d\n", loop_iters);
    printf("validate() calls      : %d\n", validate_calls);

    /* Reset and run Design B on same workload */
    cond_evals = loop_iters = validate_calls = 0;
    for (int i = 0; i < n; i++) {
        (void)process_B(suite[i].d, suite[i].s, suite[i].p);
    }

    printf("\n--- Measurements Design B ---\n");
    printf("Condition evaluations : %d\n", cond_evals);
    printf("Loop / call iterations: %d\n", loop_iters);
    printf("validate() calls      : %d\n", validate_calls);

    printf("\n=== Recommendation ===\n");
    printf("Both designs produce identical results and similar measurement counts\n");
    printf("on this small workload. Design B (flatter, early validation) is preferred\n");
    printf("because:\n");
    printf("  - Validation is performed once at the entry point.\n");
    printf("  - Order of student/peak can be adjusted if profiling shows one is cheaper.\n");
    printf("  - Easier to extend with additional independent modifiers.\n");
    printf("  - Clearer for audit-logging side effects (place logging after the guard).\n");

    printf("\nCondition ordering note:\n");
    printf("When one condition is inexpensive or has a side-effect (audit log),\n");
    printf("place the cheap / side-effect-free test first so short-circuit or early\n");
    printf("exit avoids unnecessary work. For pure Boolean decisions without side\n");
    printf("effects the order mainly affects readability.\n");

    return 0;
}
