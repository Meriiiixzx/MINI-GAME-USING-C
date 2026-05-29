
#include <stdio.h>

int main() {

    printf("Name:Rayan Abigail Santos\n");
    printf("ACTIVITY 1 - 1D ARRAY\n\n");

    int numbers[10];
    int numElements;
    int sum = 0;

    do {
        printf("Enter the number of elements (1-10): ");
        scanf("%d", &numElements);

        if (numElements < 1 || numElements > 10) {
            printf("Invalid input. Please enter a number between 1 and 10.\n");
        }

    } while (numElements < 1 || numElements > 10);

    for (int i = 0; i < numElements; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &numbers[i]);
        sum += numbers[i];
    }

    printf("\nNumber\tSquare\tCube\tHalf\n");
    printf("-------------------------------\n");

    for (int i = 0; i < numElements; i++) {

        int square = numbers[i] * numbers[i];
        int cube = numbers[i] * numbers[i] * numbers[i];
        double half = numbers[i] / 2.0;

        printf("%d\t%d\t%d\t%.2f\n", numbers[i], square, cube, half);
    }

    return 0;
}