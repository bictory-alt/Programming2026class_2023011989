#include <ctype.h>   // Checks for spaces after the number.
#include <errno.h>   // Helps detect numbers outside the range of long.
#include <stdio.h>   // Reads input and prints the results.
#include <stdlib.h>  // Provides rand, srand, strtol, and exit codes.
#include <time.h>    // Provides the time for the random seed.

#define LOTTO_SIZE 6    // Number of winning numbers and user choices.
#define MAX_NUMBER 45   // Largest number that can be chosen.
#define INPUT_SIZE 128  // Room for one input line and its ending character.

// Tell main why an input line could or could not be used.
enum InputResult
{
    INPUT_OK,
    INPUT_BAD_FORMAT,
    INPUT_OUT_OF_RANGE,
    INPUT_END,
    INPUT_READ_ERROR
};

static int containsNumber(const int numbers[], int count, int target)
{
    for (int i = 0; i < count; i++)  // Check only the numbers already stored.
    {
        if (numbers[i] == target)   // Stop as soon as the number is found.
        {
            return 1;
        }
    }
    return 0;  // The number was not found.
}

static enum InputResult readNumber(int* number)
{
    char line[INPUT_SIZE];  // Keep a copy of the current input line.
    char ch;                // Read one character at a time.
    int length = 0;         // Number of characters saved in line.
    int badLine = 0;        // Remember if the line cannot be used.
    int readResult;         // Check whether the character was read.

    // Read the whole line, even if it becomes too long to keep.
    for (;;)
    {
#ifdef _MSC_VER
        readResult = scanf_s("%c", &ch, 1u);  
#else
        readResult = scanf("%c", &ch);        // Read one character on other compilers.
#endif
        if (readResult != 1 || ch == '\n')   // Stop at the end of the line or input.
        {
            break;
        }
        if (ch == '\0' || length == INPUT_SIZE - 1)
        {
            badLine = 1;  // Reject an embedded zero byte or an overlong line.
        }
        else
        {
            line[length] = ch;  // Save the character in the buffer.
            length++;           // Move to the next buffer position.
        }
    }

    if (readResult != 1)
    {
        if (readResult != EOF || ferror(stdin))
        {
            return INPUT_READ_ERROR;  // Stop if the input stream failed.
        }
        if (length == 0 && !badLine)
        {
            return INPUT_END;  // No line is left to check.
        }
        // A last line without a newline can still contain a valid number.
    }
    if (badLine)
    {
        return INPUT_BAD_FORMAT;
    }
    line[length] = '\0';  // Mark the end of the string for strtol.

    char* end;  // Points to the first character after the number.
    errno = 0;  // Clear any earlier conversion error.
    long value = strtol(line, &end, 10);  // Read a base-10 integer.
    int outsideLongRange = (errno == ERANGE);  // Check for conversion overflow.

    if (end == line)
    {
        return INPUT_BAD_FORMAT;  // There were no digits to convert.
    }
    while (isspace((unsigned char)*end))
    {
        end++;  // Allow spaces after the number.
    }
    if (*end != '\0')
    {
        return INPUT_BAD_FORMAT;  // Reject decimals, extra numbers, and other text.
    }
    if (outsideLongRange || value < 1 || value > MAX_NUMBER)
    {
        return INPUT_OUT_OF_RANGE;  // Check the value before converting it to int.
    }

    *number = (int)value;  // Pass back the checked number.
    return INPUT_OK;
}

int main(void)
{
    int lotto[LOTTO_SIZE];  // Stores the six winning numbers.
    int user[LOTTO_SIZE];   // Stores the six user numbers.
    int bonus;              // Stores the bonus number separately.

    srand((unsigned)time(NULL));  // Set the random seed once.

    for (int i = 0; i < LOTTO_SIZE; i++)  // Fill all six winning positions.
    {
        int number;  // Hold the current candidate until it passes the check.
        do
        {
            number = rand() % MAX_NUMBER + 1;  // Generate a number from 1 to 45.
        } while (containsNumber(lotto, i, number));  // Draw again if it is a duplicate.
        lotto[i] = number;  // Save the unique number.
    }

    do
    {
        bonus = rand() % MAX_NUMBER + 1;  // Draw the bonus in the same range.
    } while (containsNumber(lotto, LOTTO_SIZE, bonus));  // Keep it out of the main numbers.

    for (int i = 0; i < LOTTO_SIZE - 1; i++)  // Repeat the bubble sort passes.
    {
        for (int j = 0; j < LOTTO_SIZE - 1 - i; j++)  // Skip the sorted end.
        {
            int* pa = &lotto[j], * pb = &lotto[j + 1];  // Point to two neighbors.
            if (*pa > *pb)  // Swap only if the left number is larger.
            {
                int temp = *pa;  // Save the left value.
                *pa = *pb;       // Move the right value to the left position.
                *pb = temp;      // Put the saved value in the right position.
            }
        }
    }

    printf("Enter %d different numbers from 1 to %d, one per line.\n",
        LOTTO_SIZE, MAX_NUMBER);  // Show the input instructions once.

    for (int i = 0; i < LOTTO_SIZE;)  // Advance only after accepting a number.
    {
        if (printf("Number %d: ", i + 1) < 0 || fflush(stdout) == EOF)
        {
            fprintf(stderr, "Could not display the input prompt.\n");
            return EXIT_FAILURE;  // Stop if the user cannot see the prompt.
        }

        int number;  // Hold one checked input before saving it.
        enum InputResult status = readNumber(&number);  // Check a full line.

        if (status == INPUT_END)
        {
            fprintf(stderr, "\nInput ended before all numbers were entered.\n");
            return EXIT_FAILURE;
        }
        if (status == INPUT_READ_ERROR)
        {
            fprintf(stderr, "\nCould not read the input.\n");
            return EXIT_FAILURE;
        }
        if (status == INPUT_BAD_FORMAT)
        {
            printf("Invalid input. Enter one whole number. Try again.\n");
            continue;  // Ask for the same position again.
        }
        if (status == INPUT_OUT_OF_RANGE)
        {
            printf("Out of range. Enter a number from 1 to %d. Try again.\n",
                MAX_NUMBER);
            continue;  // Keep the position until a valid number is entered.
        }
        if (containsNumber(user, i, number))
        {
            printf("You already entered that number. Try again.\n");
            continue;  // Do not store a duplicate.
        }

        user[i] = number;  // Store the valid user number.
        i++;               // Move to the next position.
    }

    int matches = 0;  // Count matches with the six winning numbers.
    for (int i = 0; i < LOTTO_SIZE; i++)
    {
        if (containsNumber(lotto, LOTTO_SIZE, user[i]))
        {
            matches++;  // Count each matching user number once.
        }
    }
    int bonusMatched = containsNumber(user, LOTTO_SIZE, bonus);  // Check the bonus separately.
    const char* result = "No prize";  // Use this result when fewer than three match.

    if (matches == LOTTO_SIZE)
    {
        result = "1st prize";  // All six winning numbers match.
    }
    else if (matches == 5 && bonusMatched)
    {
        result = "2nd prize";  // Five winning numbers and the bonus match.
    }
    else if (matches == 5)
    {
        result = "3rd prize";  // Five winning numbers match.
    }
    else if (matches == 4)
    {
        result = "4th prize";  // Four winning numbers match.
    }
    else if (matches == 3)
    {
        result = "5th prize";  // Three winning numbers match.
    }

    int* p;  // Use this pointer to move through the winning numbers.
    printf("\nWinning numbers:");  // Print the sorted winning numbers first.
    for (p = lotto; p < lotto + LOTTO_SIZE; p++)  // Stop before passing the array.
    {
        printf(" %2d", *p);  // Print the number at the current address.
    }
    printf("  + Bonus: %d\n", bonus);  // Show the bonus after the six main numbers.
    printf("Matches: %d\n", matches);  // The bonus is counted separately.
    printf("Result: %s\n", result);    // Show the final prize.

    if (fflush(stdout) == EOF || ferror(stdout))
    {
        fprintf(stderr, "Could not write the results.\n");
        return EXIT_FAILURE;  // Report a failure while writing the results.
    }
    return EXIT_SUCCESS;  // Finish after displaying the results.
}