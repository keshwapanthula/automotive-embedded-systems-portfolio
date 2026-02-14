// Automotive Door Control System
#include <stdio.h>

void openLeftDoor() {
    printf("Opened Left Door\n");
}

void openRightDoor() {
    printf("Opened Right Door\n");
}

int main()
{
    char val;
    printf("Enter door control value (1=Left, 2=Right, other=Default): ");
    scanf("%c", &val);
    
    switch (val)
    {
    case 'a':
        openLeftDoor();
        break;
    case 'b':
        openRightDoor();
        break;
    default:
        printf("Closed Both Doors\n");
        break;
    }
    return 0;
}

