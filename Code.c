#include <stdio.h>
#include <string.h>

#define MAX 50
#define BASE_FARE 10.0
#define RATE_PER_KM 5.0

struct Passenger {
    char name[50];
    int distance;
    int category;
    float basicFare;
    float discount;
    float finalFare;
};

void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

int readInteger(char message[], int min, int max) {
    int value;
    char extra;

    while (1) {
        printf("%s", message);

        if (scanf("%d%c", &value, &extra) == 2 &&
            extra == '\n' && value >= min && value <= max) {
            return value;
        }

        printf("Invalid input! Enter a valid number.\n");
        clearInput();
    }
}

void displayMenu() {
    printf("\n====================================\n");
    printf("   CAMPUS BUS SHUTTLE FARE SYSTEM\n");
    printf("====================================\n");
    printf("1. Book Shuttle\n");
    printf("2. Exit\n");
    printf("====================================\n");
}

float getDiscount(int category) {
    if (category == 2)
        return 20.0;
    else if (category == 3)
        return 30.0;
    else
        return 0.0;
}

void calculateFare(struct Passenger *p) {
    p->basicFare = BASE_FARE +
                   (p->distance * RATE_PER_KM);

    float discountPercent = getDiscount(p->category);

    p->discount = p->basicFare *
                  discountPercent / 100.0;

    p->finalFare = p->basicFare - p->discount;
}

void printReceipt(struct Passenger p[], int n) {
    float total = 0;

    printf("\n\n============================================\n");
    printf("           SHUTTLE BOOKING RECEIPT\n");
    printf("============================================\n");

    for (int i = 0; i < n; i++) {

        printf("\nPassenger %d\n", i + 1);
        printf("Name          : %s\n", p[i].name);
        printf("Distance      : %d km\n", p[i].distance);

        printf("Category      : ");

        if (p[i].category == 1)
            printf("General\n");
        else if (p[i].category == 2)
            printf("Student\n");
        else
            printf("Staff\n");

        printf("Basic Fare    : Rs. %.2f\n", p[i].basicFare);
        printf("Discount      : Rs. %.2f\n", p[i].discount);
        printf("Final Fare    : Rs. %.2f\n", p[i].finalFare);

        total += p[i].finalFare;
    }

    printf("\n--------------------------------------------\n");
    printf("TOTAL PASSENGERS : %d\n", n);
    printf("TOTAL AMOUNT     : Rs. %.2f\n", total);
    printf("============================================\n");
    printf("       THANK YOU FOR TRAVELLING!\n");
    printf("============================================\n");
}

void bookShuttle() {
    struct Passenger p[MAX];

    int n = readInteger(
        "\nEnter number of passengers (1-50): ", 1, MAX);

    for (int i = 0; i < n; i++) {

        printf("\n--- Passenger %d Details ---\n", i + 1);

        printf("Enter passenger name: ");
        clearInput();

        if (fgets(p[i].name, sizeof(p[i].name), stdin) == NULL) {
            printf("Name input error.\n");
            return;
        }

        p[i].name[strcspn(p[i].name, "\n")] = '\0';

        while (strlen(p[i].name) == 0) {
            printf("Name cannot be empty. Enter again: ");

            if (fgets(p[i].name, sizeof(p[i].name), stdin) == NULL)
                return;

            p[i].name[strcspn(p[i].name, "\n")] = '\0';
        }

        p[i].distance = readInteger(
            "Enter travel distance (1-500 km): ", 1, 500);

        printf("\nPassenger Category:\n");
        printf("1. General (0%% discount)\n");
        printf("2. Student (20%% discount)\n");
        printf("3. Staff (30%% discount)\n");

        p[i].category = readInteger(
            "Select category (1-3): ", 1, 3);

        calculateFare(&p[i]);
    }

    printReceipt(p, n);
}

int main() {
    int choice;

    do {
        displayMenu();

        choice = readInteger("Enter your choice: ", 1, 2);

        switch (choice) {
            case 1:
                bookShuttle();
                break;

            case 2:
                printf("\nThank you! Exiting program.\n");
                break;
        }

    } while (choice != 2);

    return 0;
}