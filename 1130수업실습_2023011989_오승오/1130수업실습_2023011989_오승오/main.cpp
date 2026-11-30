#include <stdio.h>

int main(void)
{
    int num, grade;

        printf("Enter your number : ");
        scanf_s("%d", &num);
        getchar();
        printf("Enter your grade : ");
        grade = getchar();
        printf("Number : %d, Grade : %c", num, grade);

        return 0;

}