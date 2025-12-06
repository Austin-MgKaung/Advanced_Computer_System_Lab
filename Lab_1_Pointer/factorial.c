#include <stdio.h>

int factorial(int n) {

    if ( n < 0) 
    {
        return -1; // Error for negative numbers
    }
    if (n <= 1) {
        return 1;
    } 
    else {
        return n * factorial(n - 1);
    }
}

int main() {
    int number = 5;
    if (number < 0) {
        printf("Error: Factorial of negative number is undefined.\n");
    }
    else { 
        int result = factorial(number);
        printf("Factorial of %d is %d\n", number, result);
    }
    return 0;
}