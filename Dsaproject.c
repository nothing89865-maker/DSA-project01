
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_SEATS 10
#define MAX_WAITING 5
// Passenger structure
struct Passenger {
    int pnr;
    int seatNo;
    char name[50];
    struct Passenger *next;
};
// Waiting list node
struct WaitNode {
    int pnr;
    char name[50];
    struct WaitNode *next;
};
// Confirmed passenger linked list
struct Passenger *head = NULL;
// Waiting queue
struct WaitNode *front = NULL;
struct WaitNode *rear = NULL;
int waitingCount = 0;
// Circular queue for available seats
int seats[TOTAL_SEATS];
int cFront = 0, cRear = -1, seatCount = 0;
int nextPNR = 1001;
// Circular Queue Enqueue
void seatEnqueue(int seat) {
    if (seatCount == TOTAL_SEATS)
        return;

    cRear = (cRear + 1) % TOTAL_SEATS;
    seats[cRear] = seat;
    seatCount++;
}
// Circular Queue Dequeue
int seatDequeue() {
    if (seatCount == 0)
        return -1;

    int seat = seats[cFront];
    cFront = (cFront + 1) % TOTAL_SEATS;
    seatCount--;

    return seat;
}
// Add confirmed passenger
void addPassenger(int pnr, char name[], int seat) {
    struct Passenger *newNode;
    struct Passenger *temp;

    newNode = (struct Passenger *)
              malloc(sizeof(struct Passenger));

    newNode->pnr = pnr;
    newNode->seatNo = seat;
    strcpy(newNode->name, name);
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }
}
// Add passenger to waiting queue
void addWaiting(int pnr, char name[]) {
    struct WaitNode *newNode;

    newNode = (struct WaitNode *)
              malloc(sizeof(struct WaitNode));

    newNode->pnr = pnr;
    strcpy(newNode->name, name);
    newNode->next = NULL;

    if (rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    waitingCount++;
}
// Remove first waiting passenger
struct WaitNode* removeWaiting() {
    if (front == NULL)
        return NULL;

    struct WaitNode *temp = front;
    front = front->next;

    if (front == NULL)
        rear = NULL;

    waitingCount--;
    return temp;
}
// Book ticket
void bookTicket() {
    char name[50];
    int pnr = nextPNR++;

    printf("\nEnter passenger name: ");
    scanf(" %49[^\n]", name);

    if (seatCount > 0) {
        int seat = seatDequeue();

        addPassenger(pnr, name, seat);

        printf("\nTicket Confirmed!");
        printf("\nPNR Number: %d", pnr);
        printf("\nSeat Number: %d\n", seat);
    }
    else if (waitingCount < MAX_WAITING) {
        addWaiting(pnr, name);

        printf("\nAdded to Waiting List!");
        printf("\nPNR Number: %d\n", pnr);
    }
    else {
        printf("\nTrain and waiting list are full!\n");
    }
}
// Cancel confirmed ticket
void cancelTicket() {
    int pnr;
    printf("\nEnter PNR to cancel: ");
    scanf("%d", &pnr);

    struct Passenger *temp = head;
    struct Passenger *prev = NULL;

    while (temp != NULL && temp->pnr != pnr) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nConfirmed ticket not found!\n");
        return;
    }

    int seat = temp->seatNo;

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    printf("\nTicket Cancelled Successfully!\n");

    // Return seat to circular queue
    seatEnqueue(seat);

    // Promote first waiting passenger
    if (front != NULL) {
        struct WaitNode *w = removeWaiting();

        int newSeat = seatDequeue();

        addPassenger(w->pnr, w->name, newSeat);

        printf("\nWaiting passenger promoted!");
        printf("\nName: %s", w->name);
        printf("\nPNR: %d", w->pnr);
        printf("\nNew Seat Number: %d\n", newSeat);

        free(w);
    }
}
// Display confirmed passengers
void displayConfirmed() {
    struct Passenger *temp = head;

    printf("\n--- CONFIRMED PASSENGERS ---\n");

    if (temp == NULL) {
        printf("No confirmed passengers.\n");
        return;
    }

    while (temp != NULL) {
        printf("\nPNR: %d", temp->pnr);
        printf("\nName: %s", temp->name);
        printf("\nSeat Number: %d\n", temp->seatNo);

        temp = temp->next;
    }
}
// Display waiting list
void displayWaiting() {
    struct WaitNode *temp = front;

    printf("\n--- WAITING LIST ---\n");

    if (temp == NULL) {
        printf("No passengers in waiting list.\n");
        return;
    }

    while (temp != NULL) {
        printf("\nPNR: %d", temp->pnr);
        printf("\nName: %s\n", temp->name);

        temp = temp->next;
    }
}
// Display available seats
void displayAvailableSeats() {
    printf("\nAvailable Seats: %d\n", seatCount);
}
// Main function
int main() {
    int choice, i;

    // Initialize circular queue
    for (i = 1; i <= TOTAL_SEATS; i++) {
        seatEnqueue(i);
    }

    while (1) {
        printf("\n\n================================");
        printf("\n RAILWAY RESERVATION SYSTEM");
        printf("\n================================");
        printf("\n1. Book Ticket");
        printf("\n2. Cancel Ticket");
        printf("\n3. Display Confirmed Passengers");
        printf("\n4. Display Waiting List");
        printf("\n5. Display Available Seats");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input!\n");
            break;
        }

        switch (choice) {
            case 1:
                bookTicket();
                break;

            case 2:
                cancelTicket();
                break;

            case 3:
                displayConfirmed();
                break;

            case 4:
                displayWaiting();
                break;

            case 5:
                displayAvailableSeats();
                break;

            case 6:
                printf("\nThank you for using Railway System!\n");
                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
