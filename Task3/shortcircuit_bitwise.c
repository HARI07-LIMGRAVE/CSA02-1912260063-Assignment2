/*
 * TASK 3 – Short-Circuit and Bitwise Operations
 * Vehicle access controller with warning flags
 * Student: Hariprashanth B | 1912260063
 */

#include <stdio.h>
#include <stdint.h>

/* Counter function to prove short-circuit */
static int call_count = 0;
int side_effect(int val) {
    call_count++;
    printf("    [side_effect called with %d, total calls now %d]\n", val, call_count);
    return val;
}

/* Warning flags (bits of an unsigned integer) */
#define FLAG_OVERSPEED   (1u << 0)  /* bit 0 */
#define FLAG_LOW_FUEL    (1u << 1)  /* bit 1 */
#define FLAG_DOOR_OPEN   (1u << 2)  /* bit 2 */
#define FLAG_ENGINE_HOT  (1u << 3)  /* bit 3 */
#define FLAG_GPS_LOST    (1u << 4)  /* bit 4 */

void set_flag(uint32_t *reg, uint32_t flag)   { *reg |= flag; }
void clear_flag(uint32_t *reg, uint32_t flag) { *reg &= ~flag; }
void toggle_flag(uint32_t *reg, uint32_t flag){ *reg ^= flag; }
int  test_flag(uint32_t reg, uint32_t flag)   { return (reg & flag) != 0; }

void print_flags(uint32_t reg) {
    printf("Register = 0x%02X  [", reg);
    if (test_flag(reg, FLAG_OVERSPEED))  printf("OVERSPEED ");
    if (test_flag(reg, FLAG_LOW_FUEL))   printf("LOW_FUEL ");
    if (test_flag(reg, FLAG_DOOR_OPEN))  printf("DOOR_OPEN ");
    if (test_flag(reg, FLAG_ENGINE_HOT)) printf("ENGINE_HOT ");
    if (test_flag(reg, FLAG_GPS_LOST))   printf("GPS_LOST ");
    printf("]\n");
}

int main(void) {
    printf("=== TASK 3: Short-Circuit Evaluation ===\n\n");

    call_count = 0;
    printf("Test 1: false && side_effect(99)\n");
    if (0 && side_effect(99)) { /* should skip */ }
    printf("  Calls made: %d (expected 0 – short-circuited)\n\n", call_count);

    call_count = 0;
    printf("Test 2: true || side_effect(88)\n");
    if (1 || side_effect(88)) { }
    printf("  Calls made: %d (expected 0 – short-circuited)\n\n", call_count);

    call_count = 0;
    printf("Test 3: true && side_effect(77)\n");
    if (1 && side_effect(77)) { }
    printf("  Calls made: %d (expected 1 – evaluated)\n\n", call_count);

    printf("=== Comparing && with &  and  || with | ===\n");
    call_count = 0;
    printf("Logical && (short-circuits):\n");
    (void)(0 && side_effect(1));
    printf("  Calls: %d\n", call_count);

    call_count = 0;
    printf("Bitwise & (always evaluates both):\n");
    (void)(0 & side_effect(1));
    printf("  Calls: %d  <-- side effect always runs\n\n", call_count);

    printf("=== Bitwise Flag Operations ===\n");
    uint32_t warnings = 0;
    printf("Initial: "); print_flags(warnings);

    set_flag(&warnings, FLAG_OVERSPEED);
    set_flag(&warnings, FLAG_DOOR_OPEN);
    printf("After set OVERSPEED + DOOR_OPEN: "); print_flags(warnings);

    toggle_flag(&warnings, FLAG_LOW_FUEL);
    printf("After toggle LOW_FUEL: "); print_flags(warnings);

    clear_flag(&warnings, FLAG_DOOR_OPEN);
    printf("After clear DOOR_OPEN: "); print_flags(warnings);

    toggle_flag(&warnings, FLAG_OVERSPEED); /* turn off */
    set_flag(&warnings, FLAG_ENGINE_HOT | FLAG_GPS_LOST);
    printf("After more ops: "); print_flags(warnings);

    printf("\nPredicted final register after sequence: 0x1A (bits 1,3,4)\n");
    printf("Observed: 0x%02X\n", warnings);

    printf("\nOperator precedence note:\n");
    printf("  Bitwise & | ^ have lower precedence than relational/equality.\n");
    printf("  Always parenthesise flag tests: if ((reg & FLAG) != 0)\n");
    printf("  Prefer unsigned types for flag registers to avoid sign-extension surprises.\n");

    printf("\n=== Alternative: Bit flags vs Boolean array ===\n");
    printf("Bit flags: 1 word for many flags, fast set/clear/test, dense memory.\n");
    printf("Boolean array: clearer names, but more memory and slower (or same with optimisations).\n");
    printf("For embedded / access-controller style code, bit flags are conventional and efficient.\n");

    return 0;
}
