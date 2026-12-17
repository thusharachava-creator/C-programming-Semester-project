/* Bus Ticket Booking System
   Project in C using structures and file handling */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_SEATS 20

/* structure to store bus details */
struct Bus {
    int busNo;
    char from[20];
    char to[20];
    char time[10];
    float fare;
};

/* structure to store ticket details */
struct Ticket {
    int ticketId;
    int busNo;
    int seatNo;
    char name[30];
    int age;
    char gender;
    float fare;
};

/* 4 buses are stored in this array */
struct Bus bus[4];

/* store the bus details in the array */
void setBuses()
{
    bus[0].busNo = 101;
    strcpy(bus[0].from, "Vijayawada");
    strcpy(bus[0].to, "Hyderabad");
    strcpy(bus[0].time, "06:00");
    bus[0].fare = 650;

    bus[1].busNo = 102;
    strcpy(bus[1].from, "Vijayawada");
    strcpy(bus[1].to, "Chennai");
    strcpy(bus[1].time, "08:30");
    bus[1].fare = 700;

    bus[2].busNo = 103;
    strcpy(bus[2].from, "Vijayawada");
    strcpy(bus[2].to, "Bengaluru");
    strcpy(bus[2].time, "21:00");
    bus[2].fare = 950;

    bus[3].busNo = 104;
    strcpy(bus[3].from, "Vijayawada");
    strcpy(bus[3].to, "Vizag");
    strcpy(bus[3].time, "22:15");
    bus[3].fare = 550;
}

/* returns the position of the bus in the array, -1 if not found */
int findBus(int no)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (bus[i].busNo == no)
            return i;
    }
    return -1;
}

/* checks the file and tells whether the seat is already booked */
int isBooked(int busNo, int seatNo)
{
    FILE *fp;
    struct Ticket t;

    fp = fopen("tickets.txt", "r");
    if (fp == NULL)
        return 0;     /* file not there means no tickets yet */

    while (fscanf(fp, "%d %d %d %d %c %f %[^\n]", &t.ticketId, &t.busNo,
                  &t.seatNo, &t.age, &t.gender, &t.fare, t.name) == 7) {
        if (t.busNo == busNo && t.seatNo == seatNo) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* gives a new ticket id by reading the last ticket in file */
int newTicketId()
{
    FILE *fp;
    struct Ticket t;
    int id = 1000;

    fp = fopen("tickets.txt", "r");
    if (fp == NULL)
        return id + 1;

    while (fscanf(fp, "%d %d %d %d %c %f %[^\n]", &t.ticketId, &t.busNo,
                  &t.seatNo, &t.age, &t.gender, &t.fare, t.name) == 7) {
        id = t.ticketId;
    }
    fclose(fp);
    return id + 1;
}

void showBuses()
{
    int i, s, free;

    printf("\nBus No   From         To           Time    Fare   Free Seats\n");
    printf("-----------------------------------------------------------\n");
    for (i = 0; i < 4; i++) {
        free = 0;
        for (s = 1; s <= TOTAL_SEATS; s++) {
            if (isBooked(bus[i].busNo, s) == 0)
                free++;
        }
        printf("%-8d %-12s %-12s %-7s %-6.0f %d\n", bus[i].busNo,
               bus[i].from, bus[i].to, bus[i].time, bus[i].fare, free);
    }
}

void showSeats()
{
    int no, s;

    printf("Enter bus number: ");
    scanf("%d", &no);

    if (findBus(no) == -1) {
        printf("Wrong bus number!\n");
        return;
    }

    printf("\nSeat status of bus %d  (X = booked)\n\n", no);
    for (s = 1; s <= TOTAL_SEATS; s++) {
        if (isBooked(no, s) == 1)
            printf("[%2d X] ", s);
        else
            printf("[%2d  ] ", s);

        if (s % 4 == 0)
            printf("\n");
    }
}

void printTicket(struct Ticket t)
{
    int pos = findBus(t.busNo);

    printf("\n--------------- BUS TICKET ---------------\n");
    printf("Ticket ID  : %d\n", t.ticketId);
    printf("Name       : %s\n", t.name);
    printf("Age        : %d\n", t.age);
    printf("Gender     : %c\n", t.gender);
    printf("Bus No     : %d\n", t.busNo);
    printf("Route      : %s to %s\n", bus[pos].from, bus[pos].to);
    printf("Time       : %s\n", bus[pos].time);
    printf("Seat No    : %d\n", t.seatNo);
    printf("Fare       : Rs. %.2f\n", t.fare);
    printf("------------------------------------------\n");
}

void bookTicket()
{
    struct Ticket t;
    FILE *fp;
    int pos;

    showBuses();

    printf("\nEnter bus number: ");
    scanf("%d", &t.busNo);

    pos = findBus(t.busNo);
    if (pos == -1) {
        printf("Wrong bus number!\n");
        return;
    }

    printf("Enter seat number (1 to %d): ", TOTAL_SEATS);
    scanf("%d", &t.seatNo);

    if (t.seatNo < 1 || t.seatNo > TOTAL_SEATS) {
        printf("Seat number is not valid!\n");
        return;
    }

    if (isBooked(t.busNo, t.seatNo) == 1) {
        printf("Sorry, this seat is already booked.\n");
        return;
    }

    printf("Enter passenger name: ");
    scanf(" %[^\n]", t.name);
    printf("Enter age: ");
    scanf("%d", &t.age);
    printf("Enter gender (M/F): ");
    scanf(" %c", &t.gender);

    /* half fare for children below 12 and senior citizens */
    t.fare = bus[pos].fare;
    if (t.age < 12 || t.age >= 60) {
        t.fare = t.fare / 2;
        printf("Half ticket applied.\n");
    }

    t.ticketId = newTicketId();

    /* add the ticket at the end of the file */
    fp = fopen("tickets.txt", "a");
    if (fp == NULL) {
        printf("File cannot be opened!\n");
        return;
    }
    fprintf(fp, "%d %d %d %d %c %.2f %s\n", t.ticketId, t.busNo, t.seatNo,
            t.age, t.gender, t.fare, t.name);
    fclose(fp);

    printf("\nTicket booked successfully!\n");
    printTicket(t);
}

void cancelTicket()
{
    FILE *fp, *temp;
    struct Ticket t;
    int id, found = 0;

    printf("Enter ticket id to cancel: ");
    scanf("%d", &id);

    fp = fopen("tickets.txt", "r");
    if (fp == NULL) {
        printf("No tickets booked yet.\n");
        return;
    }
    temp = fopen("temp.txt", "w");

    /* copy all tickets to temp file except the one to be cancelled */
    while (fscanf(fp, "%d %d %d %d %c %f %[^\n]", &t.ticketId, &t.busNo,
                  &t.seatNo, &t.age, &t.gender, &t.fare, t.name) == 7) {
        if (t.ticketId == id) {
            found = 1;
            printf("Ticket %d of %s is cancelled.\n", t.ticketId, t.name);
            printf("Refund amount = Rs. %.2f\n", t.fare * 0.8);
        } else {
            fprintf(temp, "%d %d %d %d %c %.2f %s\n", t.ticketId, t.busNo,
                    t.seatNo, t.age, t.gender, t.fare, t.name);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("tickets.txt");
    rename("temp.txt", "tickets.txt");

    if (found == 0)
        printf("Ticket id not found!\n");
}

void searchTicket()
{
    FILE *fp;
    struct Ticket t;
    int id, found = 0;

    printf("Enter ticket id: ");
    scanf("%d", &id);

    fp = fopen("tickets.txt", "r");
    if (fp == NULL) {
        printf("No tickets booked yet.\n");
        return;
    }

    while (fscanf(fp, "%d %d %d %d %c %f %[^\n]", &t.ticketId, &t.busNo,
                  &t.seatNo, &t.age, &t.gender, &t.fare, t.name) == 7) {
        if (t.ticketId == id) {
            printTicket(t);
            found = 1;
        }
    }
    fclose(fp);

    if (found == 0)
        printf("Ticket id not found!\n");
}

void showAllTickets()
{
    FILE *fp;
    struct Ticket t;
    int count = 0;

    fp = fopen("tickets.txt", "r");
    if (fp == NULL) {
        printf("No tickets booked yet.\n");
        return;
    }

    printf("\nID     Name                 Age Sex Bus  Seat Fare\n");
    printf("--------------------------------------------------------\n");
    while (fscanf(fp, "%d %d %d %d %c %f %[^\n]", &t.ticketId, &t.busNo,
                  &t.seatNo, &t.age, &t.gender, &t.fare, t.name) == 7) {
        printf("%-6d %-20s %-3d %-3c %-4d %-4d %.2f\n", t.ticketId, t.name,
               t.age, t.gender, t.busNo, t.seatNo, t.fare);
        count++;
    }
    fclose(fp);

    printf("\nTotal tickets = %d\n", count);
}

int main()
{
    int choice;

    setBuses();

    while (1) {
        printf("\n******** BUS TICKET BOOKING SYSTEM ********\n");
        printf("1. Show buses\n");
        printf("2. Show seats of a bus\n");
        printf("3. Book ticket\n");
        printf("4. Cancel ticket\n");
        printf("5. Search ticket\n");
        printf("6. Show all tickets\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: showBuses(); break;
        case 2: showSeats(); break;
        case 3: bookTicket(); break;
        case 4: cancelTicket(); break;
        case 5: searchTicket(); break;
        case 6: showAllTickets(); break;
        case 7:
            printf("Thank you!\n");
            exit(0);
        default:
            printf("Wrong choice, try again.\n");
        }
    }
    return 0;
}