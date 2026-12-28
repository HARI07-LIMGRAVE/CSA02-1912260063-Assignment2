/*
 * TASK 4 – Engineer Loops and Control Flow
 * Daily batch of trip records until sentinel
 * Student: Hariprashanth B | 1912260063
 */

#include <stdio.h>
#include <stdlib.h>

#define SENTINEL -1.0

typedef struct {
    double distance;
    int    valid;
} Record;

/* Stage 1: Read and validate a single record (do-while good for “at least once”) */
Record read_one_record(void) {
    Record r;
    do {
        printf("Enter distance (km) or %.0f to end batch: ", SENTINEL);
        if (scanf("%lf", &r.distance) != 1) {
            /* malformed – clear buffer */
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("  [malformed input ignored]\n");
            r.valid = 0;
            continue;
        }
        if (r.distance == SENTINEL) {
            r.valid = 1; /* sentinel is “valid” control */
            break;
        }
        if (r.distance < 0.0 || r.distance > 200.0) {
            printf("  [distance out of range – skipped]\n");
            r.valid = 0;
            continue;
        }
        r.valid = 1;
        break;
    } while (1);
    return r;
}

int main(void) {
    printf("=== TASK 4: Loops & Control Flow ===\n");
    printf("Processing daily trip batch. Sentinel = %.0f\n\n", SENTINEL);

    /* Stage choice justification:
     * 1. Input collection with validation → do-while (must attempt at least one read)
     * 2. Processing valid records until sentinel → while (condition checked before body)
     * 3. Fixed number of summary passes or retries → for (known iteration count)
     */

    double total_distance = 0.0;
    int valid_count = 0;
    int skipped = 0;
    int iterations = 0;

    /* Main processing loop – while because we may have zero records */
    while (1) {
        iterations++;
        Record rec = read_one_record();

        if (rec.distance == SENTINEL) {
            printf("Sentinel received – ending batch.\n");
            break;          /* clear exit */
        }

        if (!rec.valid) {
            skipped++;
            continue;       /* skip malformed / out-of-range */
        }

        /* process valid record */
        total_distance += rec.distance;
        valid_count++;
        printf("  Accepted trip %.2f km (running total %.2f)\n",
               rec.distance, total_distance);
    }

    printf("\n=== Batch Summary ===\n");
    printf("Loop iterations (including sentinel): %d\n", iterations);
    printf("Valid records accepted            : %d\n", valid_count);
    printf("Records skipped                   : %d\n", skipped);
    printf("Total distance                    : %.2f km\n", total_distance);

    printf("\n=== Trace example (representative sequence) ===\n");
    printf("Input sequence: 12.5, -3, 8.0, abc, 15.0, -1\n");
    printf("Expected: accept 12.5, skip -3, accept 8.0, skip abc, accept 15.0, break on -1\n");
    printf("Iterations = 6, valid = 3, skipped = 2\n");

    printf("\n=== Sentinel vs Known Count ===\n");
    printf("Sentinel: handles empty input naturally (immediate -1).\n");
    printf("          Malformed data can be skipped with continue.\n");
    printf("Known count: requires prior knowledge of N; empty batch needs special case.\n");
    printf("             Better when data comes from a fixed-size file or array.\n");

    printf("\n=== goto vs Structured Loops ===\n");
    printf("A goto-based version can implement the same control flow but creates\n");
    printf("spaghetti that is harder to prove correct, harder to test, and\n");
    printf("easy to introduce dangling labels. Structured loops + break/continue\n");
    printf("keep the flow locally visible and are the recommended practice.\n");

    return 0;
}
