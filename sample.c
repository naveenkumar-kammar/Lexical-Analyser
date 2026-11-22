
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define PI 3.14

int add(int a, int b);

int main()
{
    int num = 10, count = 0;
    float value = 25.5;
    char ch = 'A';
    char str[] = "Hello World";

    int arr[5] = {1, 2, 3, 4, 5};
    int *ptr = arr;

    for(int i = 0; i < 5; i++)
    {
        printf("%d ", *(ptr + i));
        count++;
    }

    if(num >= 10 && count != 0)
    {
        value += 5.5;
    }
    else
    {
        value--;
    }

    while(count > 0)
    {
        count--;
    }

    printf("\n%s %c %.2f", str, ch, value);

    return add(num, MAX);
}

int add(int a, int b)
{
    return a + b;
}
