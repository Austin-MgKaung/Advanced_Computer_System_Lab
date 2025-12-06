#include <stdio.h>
int factorial(int n) {
    if (n <= 1) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}   
int fibonacci(int n) {
    if (n <= 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}
int main() {
    int number = 5;
    int fact_result = factorial(number);
    int fib_result = fibonacci(number);
    printf("Factorial of %d is %d\n", number, fact_result);
    printf("Fibonacci of %d is %d\n", number, fib_result);
    return 0;
}   