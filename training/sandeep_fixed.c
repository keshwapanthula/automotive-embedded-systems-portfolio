/*
 * Simple C Program - Interview Practice
 * Fixed for MinGW compilation issues
 */

#include <stdio.h>
#include <stdint.h>

/* Function to reverse digits of a number */
void func(int x) 
{
    int temp[10];
    int count = 0;
    
    if (x == 0) {
        printf("0");
        return;
    }
    
    while (x > 0 && count < 10) {
        temp[count] = x % 10;
        x = x / 10;
        count++;
    }
    
    for (int i = 0; i < count; i++) {
        printf("%d", temp[i]);
    }
}

/* Main function - explicit int return and void parameters */
int main(void) 
{
    printf("Embedded Interview Practice\n");
    printf("Original number: 255\n");
    printf("Reversed digits: ");
    
    int x = 255;
    func(x);
    
    printf("\nProgram completed successfully!\n");
    
    return 0;
}