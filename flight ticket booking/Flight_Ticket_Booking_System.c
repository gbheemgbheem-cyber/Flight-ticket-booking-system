
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Booking {
    int bookingID;
    char name[50];
    int age;
    int source;
    int destination;
    char date[20];
    int flight;
    int tickets;
    int seats[10];
    float totalFare;
    int active;
};

int main() {
    struct Booking b;
    int choice, i, j;
    int seatNumber;
    int bookingCounter = 1001;

    char cities[5][20] = {
        "Hyderabad", "Delhi", "Mumbai",
        "Chennai", "Bangalore"
    };

    char flights[3][20] = {
        "Morning", "Afternoon", "Evening"
    };

    float flightCharge[3] = {0, 500, 800};

    b.active = 0;

    while(1) {

        printf("\n===== FLIGHT TICKET BOOKING SYSTEM =====\n");
        printf("1. Book Ticket\n");
        printf("2. View Booking Details\n");
        printf("3. Cancel Ticket\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:

                if(b.active == 1) {
                    printf("\nPlease cancel the existing booking first.\n");
                    break;
                }

                printf("\nEnter Passenger Name: ");
                scanf(" %49[^\n]", b.name);

                printf("Enter Passenger Age: ");
                scanf("%d", &b.age);

                if(b.age <= 0 || b.age > 120) {
                    printf("Invalid age!\n");
                    break;
                }

                printf("\nAvailable Cities:\n");
                for(i = 0; i < 5; i++) {
                    printf("%d. %s\n", i + 1, cities[i]);
                }

                printf("Select Source (1-5): ");
                scanf("%d", &b.source);

                printf("Select Destination (1-5): ");
                scanf("%d", &b.destination);

                if(b.source < 1 || b.source > 5 ||
                   b.destination < 1 || b.destination > 5 ||
                   b.source == b.destination) {
                    printf("Invalid source or destination!\n");
                    break;
                }

                printf("\nEnter Travel Date (DD/MM/YYYY): ");
                scanf("%19s", b.date);

                printf("\nAvailable Flights:\n");
                for(i = 0; i < 3; i++) {
                    printf("%d. %s Flight\n", i + 1, flights[i]);
                }

                printf("Select Flight (1-3): ");
                scanf("%d", &b.flight);

                if(b.flight < 1 || b.flight > 3) {
                    printf("Invalid flight choice!\n");
                    break;
                }

                printf("\nEnter Number of Tickets (1-10): ");
                scanf("%d", &b.tickets);

                if(b.tickets < 1 || b.tickets > 10) {
                    printf("Invalid ticket quantity!\n");
                    break;
                }

                printf("\nSelect Seat Numbers (1-50):\n");

                for(i = 0; i < b.tickets; i++) {

                    printf("Enter seat number %d: ", i + 1);
                    scanf("%d", &seatNumber);

                    if(seatNumber < 1 || seatNumber > 50) {
                        printf("Invalid seat number!\n");
                        i--;
                        continue;
                    }

                    int duplicate = 0;

                    for(j = 0; j < i; j++) {
                        if(b.seats[j] == seatNumber) {
                            duplicate = 1;
                            break;
                        }
                    }

                    if(duplicate) {
                        printf("Seat already selected! Choose another.\n");
                        i--;
                        continue;
                    }

                    b.seats[i] = seatNumber;
                }

                // Fare calculation
                b.totalFare =
                    (2500 + abs(b.source - b.destination) * 500
                    + flightCharge[b.flight - 1]) * b.tickets;

                b.bookingID = bookingCounter++;
                b.active = 1;

                printf("\n===== BOOKING SUCCESSFUL =====\n");
                printf("Booking ID: %d\n", b.bookingID);
                printf("Passenger: %s\n", b.name);
                printf("Total Fare: Rs. %.2f\n", b.totalFare);

                break;

            case 2:

                if(b.active == 0) {
                    printf("\nNo active booking found!\n");
                    break;
                }

                printf("\n===== BOOKING DETAILS =====\n");
                printf("Booking ID: %d\n", b.bookingID);
                printf("Passenger Name: %s\n", b.name);
                printf("Age: %d\n", b.age);
                printf("Source: %s\n", cities[b.source - 1]);
                printf("Destination: %s\n", cities[b.destination - 1]);
                printf("Travel Date: %s\n", b.date);
                printf("Flight: %s\n", flights[b.flight - 1]);
                printf("Number of Tickets: %d\n", b.tickets);

                printf("Selected Seats: ");
                for(i = 0; i < b.tickets; i++) {
                    printf("%d ", b.seats[i]);
                }

                printf("\nTotal Fare: Rs. %.2f\n", b.totalFare);

                break;

            case 3:

                if(b.active == 0) {
                    printf("\nNo booking available to cancel!\n");
                    break;
                }

                printf("\nEnter Booking ID to cancel: ");
                scanf("%d", &seatNumber);

                if(seatNumber == b.bookingID) {
                    b.active = 0;
                    printf("\nTicket Cancelled Successfully!\n");
                }
                else {
                    printf("\nInvalid Booking ID!\n");
                }

                break;

            case 4:

                printf("\nThank you for using Flight Booking System!\n");
                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
