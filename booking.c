/* booking.c - MODULE 2: Ticket booking (Madhu Sudhanan S) */
#include <stdio.h>
#include <string.h>
#include "reservation.h"

/* Union usage: only the member matching p->idType (the tag) is valid */
void getIdDetails(Passenger *p)
{
    printf("\n  ID type: 1.Passport  2.Aadhaar  3.College ID\n");
    p->idType = (IdType)readInt("  Choose ID type: ", 1, 3);
    memset(&p->id, 0, sizeof(IdDetails));
    switch (p->idType) {
        case ID_PASSPORT: readString("  Passport number (max 15): ", p->id.passport,  sizeof p->id.passport);  break;
        case ID_AADHAAR:  readString("  Aadhaar number (12 digits): ", p->id.aadhaar, sizeof p->id.aadhaar);   break;
        case ID_COLLEGE:  readString("  College ID (max 11): ",       p->id.collegeId, sizeof p->id.collegeId); break;
    }
}

void assignSeat(Passenger *p, int seatNo)
{
    p->seatNo = seatNo;
    p->fare   = calculateFare(seatNo, p->category, p->travelDay);
    p->active = 1;
    passengers[seatNo - 1] = *p;
    seats[seatNo - 1].booked = 1;
}

int addToWaitlist(Passenger *p)
{
    if (waitCount >= MAX_WAIT) return 0;
    waitlist[waitCount++] = *p;
    return 1;
}

void bookTicket(void)
{
    static int bookingCount = 0;      /* static: keeps value between calls */
    auto Passenger p;                 /* auto: ordinary local variable */
    char pref[8];
    int seatNo;

    memset(&p, 0, sizeof p);
    printf("\n=== BOOK TICKET ===\n");
    if (countFreeSeats() == 0) {
        printf("  Bus is FULL. ");
        if (waitCount >= MAX_WAIT) { printf("Waiting list is also full.\n"); return; }
        if (readInt("Join waiting list? (1=Yes, 0=No): ", 0, 1) == 0) return;
    }

    readString("  Passenger name: ", p.name, sizeof p.name);
    if (p.name[0] == '\0') { printf("  Name cannot be empty.\n"); return; }
    p.age       = readInt("  Age: ", 1, 120);
    p.category  = readInt("  Category (1.Normal 2.Senior 3.Student): ", 1, 3);
    p.travelDay = readInt("  Travel day (1=Mon ... 7=Sun): ", 1, 7);
    getIdDetails(&p);
    p.pnr = ++lastPNR;

    if (countFreeSeats() == 0) {
        addToWaitlist(&p);
        printf("\n  Added to WAITING LIST. PNR: %d  Position: %d\n", p.pnr, waitCount);
    } else {
        readString("  Seat preference (W=window, A=aisle): ", pref, sizeof pref);
        seatNo = findFreeSeat((pref[0] == 'a' || pref[0] == 'A') ? 'A' : 'W');
        assignSeat(&p, seatNo);
        printf("\n  TICKET CONFIRMED\n");
        printf("  PNR: %d | Name: %s | Seat: %d (%c) | Fare: Rs %.2f\n",
               p.pnr, p.name, seatNo, seats[seatNo - 1].type, p.fare);
    }
    bookingCount++;
    printf("  Bookings made in this session: %d\n", bookingCount);
    saveData();
}
