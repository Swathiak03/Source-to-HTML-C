#include <stdio.h>
#include <string.h>

#define MAX 50

// Calculate the average of array elements
float calculate_average(int arr[], int size)
{
    int sum = 0;
    int i;

    for (i = 0; i < size; i++)
    {
        sum += arr[i];
    }

    return (float)sum / size;
}

/*
 * Find the largest element
 * in the given array.
 */
int find_max(int arr[], int size)
{
    int max = arr[0];
    int i;

    for (i = 1; i < size; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    return max;
}

int main(void)
{
    int numbers[MAX] = {10, 25, 15, 40, 35};
    int size = 5;
    int max;
    float average;

    char grade = 'A';
    char name[30] = "Swathi";

    printf("Student Name: %s\n", name);
    printf("Grade: %c\n", grade);

    max = find_max(numbers, size);
    average = calculate_average(numbers, size);

    printf("Maximum = %d\n", max);
    printf("Average = %.2f\n", average);

    if (max >= 40 && average > 20.0)
    {
        printf("Good performance!\n");
    }
    else
    {
        printf("Need improvement.\n");
    }

    // Operator testing
    int a = 10;
    int b = 20;
    int result;

    result = a + b;
    result = b - a;
    result = a * b;
    result = b / a;
    result = b % a;

    a += 5;
    b -= 5;

    if (a == b)
        printf("Equal\n");

    if (a != b)
        printf("Not equal\n");

    if (a < b)
        printf("a is smaller\n");

    if (a > b)
        printf("a is greater\n");

    /* Special numeric constants */
    int decimal = 1234;
    int hexadecimal = 0x2A;
    int octal = 0755;
    float value = 12.345;

    printf("Decimal: %d\n", decimal);
    printf("Hexadecimal: %x\n", hexadecimal);
    printf("Octal: %o\n", octal);
    printf("Float: %.3f\n", value);

    return 0;
}