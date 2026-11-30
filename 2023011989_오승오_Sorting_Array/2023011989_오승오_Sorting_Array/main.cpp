#include <stdio.h>  
#include <stdlib.h> 
#include <time.h>   

#define SIZE 10       // Number of values in the array
#define ASCENDING 1   // Smallest value first
#define DESCENDING 2  // Largest value first

void CalcSortArray(int* arr, int size, int order); // Sort the original array.
void PrintArray(int arr[], int size);             // Print the array values.

int main(void)
{
    int arr[SIZE]; 
    int i;         // Index used to fill the array.
    int order;     // Stores the selected sort order.

    srand((unsigned)time(NULL)); // Set the random seed once.

	for (i = 0; i < SIZE; i++) // Shift 0 to 200 into the range -100 to 100
    {
        arr[i] = rand() % 201 - 100; 

    }

    printf("Original array:\n"); 
    PrintArray(arr, SIZE); // Print the values before sorting.

    printf("Enter 1 for ascending or 2 for descending: "); 
    if (scanf_s("%d", &order) != 1) // Check that an integer was read.
    {
        printf("Please enter a number.\n");
        return 1; // End the program after an input error.
    }

    if (order != ASCENDING && order != DESCENDING) // Accept only 1 or 2.
    {
        printf("Please enter 1 or 2.\n");
        return 1;
    }

    CalcSortArray(arr, SIZE, order); // Pass the starting address, size, and order.
    printf("Sorted array:\n"); 
    PrintArray(arr, SIZE); // Print the same array after sorting.

    return 0; 
}

void CalcSortArray(int* arr, int size, int order)
{
    int i;     
    int j;     // Index of the left element in each pair.
    int temp;  // the left value during a swap.
    int* left; 
    int* right; 

    for (i = 0; i < size - 1; i++) // At most size - 1 passes are needed.
    {
        // Skip the last i elements because they are already sorted.
        for (j = 0; j < size - 1 - i; j++)
        {
            left = &arr[j];        // Address of the element at index j.
            right = arr + (j + 1); // Same as &arr[j + 1].

            // For ascending order, swap if the left value is larger 
            // For descending order, swap if the left value is smaller.
            if ((order == ASCENDING && *left > *right) ||
                (order == DESCENDING && *left < *right))
            {
                temp = *left;   
                *left = *right; // Sorting....
                *right = temp;  
            }
        }
    }
}

void PrintArray(int arr[], int size)
{
    int i; 

    for (i = 0; i < size; i++) // Read each element from beginning to end.
    {
        printf("%5d", arr[i]); // Print the value in a field at least five characters wide.
    }

    printf("\n"); // Move to the next line after printing the array.
}