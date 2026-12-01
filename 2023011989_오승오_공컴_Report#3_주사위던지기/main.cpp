#include <limits.h>  // Gives the largest value an int can hold.
#include <stdio.h>   // Provides the output functions.
#include <stdlib.h>  // Provides rand, srand, and the exit codes.
#include <time.h>    // Provides the time used as the random seed.

#ifndef ROLLS  // Use the default unless the build supplies a value.
#define ROLLS 6000  // Total number of rolls.
#endif
#ifndef FACES  // Use the default unless the build supplies a value.
#define FACES 6  // Number of faces on the die.
#endif
#ifndef STAR_UNIT  // Use the default unless the build supplies a value.
#define STAR_UNIT 50 // Number of rolls represented by one star.
#endif

// A positive roll count keeps the divisors above zero. The cap limits output.
#if (ROLLS) < 1 || (ROLLS) > 1000000L || (ROLLS) > INT_MAX
#error "ROLLS must be a positive integer no greater than 1000000 or INT_MAX."
#endif
#if (FACES) != 6  // This assignment uses a six-sided die.
#error "FACES must be 6."
#endif
#if (STAR_UNIT) < 1 || (STAR_UNIT) > INT_MAX  // The star divisor must be positive.
#error "STAR_UNIT must be a positive integer that fits in an int."
#endif

int main(void)  // Start the simulation.
{
    int rolls = ROLLS;  // Store the checked number of rolls.
    int starUnit = STAR_UNIT;  // Store the checked number of rolls per star.
    int count[FACES] = { 0 };  // Start each face count at zero.

    srand((unsigned)time(NULL));  // Set the random seed once before rolling.

    for (int roll = 0; roll < rolls; roll++)  // Repeat for the requested number of rolls.
    {
        count[rand() % (FACES)]++;  // Use the remainder (0 to 5) as the array index.
    }

    int* p = count;  // Point to the first element of count.
    double expectedCount = (double)rolls / (FACES);  // Keep any fractional part.

    // Print the roll count and the expected count to one decimal place.
    printf("Results for %d die rolls (expected count: %.1f)\n",
        rolls, expectedCount);

    // Print the column headings in the same order as the results.
    printf("%4s %7s %8s %8s   %s\n",
        "Face", "Count", "Ratio(%)", "Error(%)", "Histogram");

    for (int i = 0; i < (FACES); i++)  // Print a row for each face.
    {
        int frequency = *(p + i);  // Move i elements from p and read the count.
        double ratio = (double)frequency / rolls * 100.0;  // Percent of all rolls.

        // Divide the difference by the expected count to get the percent error.
        double error = (frequency - expectedCount) / expectedCount * 100.0;
        int starCount = frequency / starUnit;  // Count only full groups of rolls.

        // Show face i + 1 and print both percentages to two decimal places.
        printf("%4d %7d %8.2f %+8.2f   ", i + 1, frequency, ratio, error);

        for (int star = 0; star < starCount; star++)  // Print the histogram bar.
        {
            putchar('*');  // Print one star per group.
        }
        putchar('\n');  // Finish the row even if there are no stars.
    }

    // Send any buffered text to the output and check for a write error.
    if (fflush(stdout) == EOF || ferror(stdout))
    {
        fprintf(stderr, "Could not write the simulation results.\n");  // Show the error.
        return EXIT_FAILURE;  // End the program with an error status.
    }

    return EXIT_SUCCESS;  // End the program normally.
}
