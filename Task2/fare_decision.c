/*
 * TASK 2 – Design Robust Decision Logic
 * Campus transport fare category assignment
 * Student: Hariprashanth B | Reg: 1912260063
 */

#include <stdio.h>
#include <string.h>

/* Fare categories (simplified) */
typedef enum {
    INVALID = -1,
    SHORT_STUDENT = 0,
    SHORT_NORMAL,
    MEDIUM_STUDENT,
    MEDIUM_NORMAL,
    LONG_STUDENT,
    LONG_NORMAL,
    PEAK_SURCHARGE
} FareCat;

const char *cat_name[] = {
    "SHORT_STUDENT", "SHORT_NORMAL",
    "MEDIUM_STUDENT", "MEDIUM_NORMAL",
    "LONG_STUDENT", "LONG_NORMAL",
    "PEAK_SURCHARGE"
};

/* Distance bands: Short < 5, Medium 5-15, Long > 15 */
/* Time: 1=peak, 0=off-peak */
/* Passenger: 1=student, 0=normal */

FareCat classify_elseif(double dist, int is_student, int is_peak) {
    if (dist < 0.0 || dist > 100.0) return INVALID;   /* reject invalid distance */

    if (dist < 5.0) {
        if (is_student) return SHORT_STUDENT;
        else return SHORT_NORMAL;
    } else if (dist <= 15.0) {
        if (is_student) return MEDIUM_STUDENT;
        else return MEDIUM_NORMAL;
    } else {
        if (is_student) return LONG_STUDENT;
        else return LONG_NORMAL;
    }
    /* peak is handled as modifier later; pure category first */
}

/* Switch version – only useful when the selector is an integer code.
 * For continuous distance ranges switch is NOT a direct replacement.
 * We first map distance to a band code, then switch.
 */
FareCat classify_switch(double dist, int is_student, int is_peak) {
    if (dist < 0.0 || dist > 100.0) return INVALID;

    int band;
    if (dist < 5.0) band = 0;
    else if (dist <= 15.0) band = 1;
    else band = 2;

    /* Now switch on band + student flag (0..5) */
    int key = band * 2 + (is_student ? 0 : 1);

    switch (key) {
        case 0: return SHORT_STUDENT;
        case 1: return SHORT_NORMAL;
        case 2: return MEDIUM_STUDENT;
        case 3: return MEDIUM_NORMAL;
        case 4: return LONG_STUDENT;
        case 5: return LONG_NORMAL;
        default: return INVALID;
    }
}

/* Demonstrate missing break effect */
void demo_missing_break(int band) {
    printf("Switch with missing break (band=%d):\n  ", band);
    switch (band) {
        case 0: printf("Short ");
        case 1: printf("Medium ");   /* falls through */
        case 2: printf("Long ");
        default: printf("(fall-through occurred)\n");
    }
}

int main(void) {
    printf("=== TASK 2: Robust Decision Logic ===\n\n");

    /* Boundary test table */
    struct {
        double dist;
        int student;
        int peak;
        const char *label;
    } tests[] = {
        {-1.0, 1, 0, "negative distance"},
        {0.0, 1, 0, "zero distance"},
        {4.99, 1, 0, "just below short/medium"},
        {5.0, 1, 0, "exactly short/medium boundary"},
        {5.01, 1, 0, "just above short/medium"},
        {15.0, 0, 1, "exactly medium/long boundary"},
        {15.01, 0, 1, "just above medium/long"},
        {100.0, 1, 0, "max valid"},
        {100.01, 1, 0, "out of range"},
        {8.0, 1, 1, "medium student peak"},
        {20.0, 0, 0, "long normal off-peak"}
    };
    int n = sizeof(tests)/sizeof(tests[0]);

    printf("Boundary / Invalid Test Table\n");
    printf("%-25s %8s %8s %8s  %-18s %-18s\n",
           "Label", "Dist", "Student", "Peak", "else-if", "switch");
    printf("-------------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        FareCat c1 = classify_elseif(tests[i].dist, tests[i].student, tests[i].peak);
        FareCat c2 = classify_switch(tests[i].dist, tests[i].student, tests[i].peak);
        printf("%-25s %8.2f %8d %8d  %-18s %-18s\n",
               tests[i].label, tests[i].dist, tests[i].student, tests[i].peak,
               (c1 == INVALID) ? "INVALID" : cat_name[c1],
               (c2 == INVALID) ? "INVALID" : cat_name[c2]);
    }

    printf("\n=== Missing break demonstration ===\n");
    demo_missing_break(0);
    demo_missing_break(1);

    printf("\n=== Design Choice Defence ===\n");
    printf("For combined concession + distance + time rules an else-if ladder\n");
    printf("(or a decision table) is preferred over pure switch because:\n");
    printf("  1. Distance is continuous – ranges cannot be expressed directly in switch.\n");
    printf("  2. Overlapping conditions are easier to order and guard against.\n");
    printf("  3. Clarity for future tariff changes is higher.\n");
    printf("Switch is useful only after mapping ranges to discrete band codes.\n");

    printf("\n=== Alternative: Nested if vs Lookup Table ===\n");
    printf("Nested if / else-if: O(1) time, zero extra memory, easy to read for few bands.\n");
    printf("Lookup table (2-D array indexed by band & student): O(1) time, small memory,\n");
    printf("  excellent when tariffs change frequently – edit numbers, not control flow.\n");
    printf("For the current small rule set, else-if is clearer and sufficient.\n");

    return 0;
}
