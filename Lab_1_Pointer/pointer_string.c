// pointer_string.c
// char* pointer to string, iterate and modify characters

#include <stdio.h>
#include <ctype.h>  // toupper

void to_upper(char *s)
{
    // s points to first char in the string (array)
    while (*s != '\0') {  // until end of string
        *s = (char)toupper((unsigned char)*s);
        s++;              // move pointer to next char
    }
}

int main(void)
{
    char message[] = "hello pointer world";

    printf("Original string: %s\n", message);
    to_upper(message);
    printf("Uppercase string: %s\n", message);

    // Pointer iteration manually
    char *p = message;
    printf("\nCharacters one by one via pointer:\n");
    while (*p != '\0') {
        printf("  char = %c, address = %p\n", *p, (void*)p);
        p++;
    }

    return 0;
}
