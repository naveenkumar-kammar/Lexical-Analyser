
#include <stdio.h>
#include <string.h>
#define MAX 5
#define PI 3.14

int main()
{
    int numbers[MAX] = {10, 20, 30, 40, 50};
    float price = 25.75;
    char grade = 'A';
    char name[20] = "Naveenkumar";
    int i, sum = 0;

    printf("Student Name: %s\n", name);
    printf("Grade: %c\n", grade);
    printf("Price: %.2f\n", price);

    // Calculate sum using for loop
    for(i = 0; i < MAX; i++)
    {
        sum = sum + numbers[i];
    }

    printf("Total Sum = %d\n", sum);

    // Check condition using if-else
    if(sum >= 100)
    {
        printf("Sum is greater than or equal to 100\n");
    }
    else
    {
        printf("Sum is less than 100\n");
    }

    // Demonstrate while loop
    i = 0;
    while(i < 3)
    {
        printf("Count = %d\n", i);
        i++;
    }

    // Demonstrate do-while loop
    do
    {
        i--;
    } while(i > 0);

    // Demonstrate operators
    int a = 10, b = 3;
    int add = a + b;
    int sub = a - b;
    int mul = a * b;
    int div = a / b;
    int mod = a % b;

    printf("Addition: %d\n", add);
    printf("Subtraction: %d\n", sub);
    printf("Multiplication: %d\n", mul);
    printf("Division: %d\n", div);
    printf("Modulus: %d\n", mod);

    // Logical and bitwise operators
    if(a > b && b != 0 || a == 10)
    {
        printf("Logical operators tested\n");
    }

    a += 5;
    b -= 1;

    // Switch-case statement
    switch(grade)
    {
        case 'A':
            printf("Excellent\n");
            break;

        case 'B':
            printf("Good\n");
            break;

        default:
            printf("Average\n");
    }

    return 0;
}
