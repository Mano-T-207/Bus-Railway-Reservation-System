/* cancel.c - MODULE 3: Cancellation, refund, waiting list (Madhumitha M) */
#include <stdio.h>
#include <string.h>
#include "reservation.h"

/* Refund slabs: >=48h 90%, 24-47h 50%, <24h 25% */
float calculateRefund(float fare, int hoursBefore)
{
    auto float percent;
    if      (hoursBefore >= 48) percent = 0.90f;
    else if (hoursBefore >= 24) percent = 0.50f;
    else                        percent = 0.25f;
    return fare * percent;
}

void logCancellation(const Passenger *p, float refund)
{
    FILE *fp = fopen("cancellations.txt", "a");
    if (fp == NULL) { printf("  Could not write cancellation log.\n"); return; }
    fprintf(fp, "Route:%s | PNR:%d | Name:%s | Seat:%d | Fare:%.2f | Refund:%.2f\n",
            routeName, p->pnr, p->name, p->seatNo, p->fare, refund);
    fclose(fp);
}

/* UNIQUE FEATURE: first waiting passenger gets the freed seat automatically */
void promoteWaitlist(int seatNo)
{
    register int i;
    Passenger next;
    if (waitCount == 0) return;
    next = waitlist[0];
    for (i = 1; i < waitCount; i++) waitlist[i - 1] = waitlist[i];
    waitCount--;
    assignSeat(&next, seatNo);
    printf("\n  >> WAITING LIST UPDATE: %s (PNR %d) is now CONFIRMED on seat %d. Fare Rs %.2f\n",
           next.name, next.pnr, seatNo, next.fare);
}

void viewWaitlist(void)
{
    register int i;
    printf("\n=== WAITING LIST (%d) ===\n", waitCount);
    if (waitCount == 0) { printf("  Empty.\n"); return; }
    for (i = 0; i < waitCount; i++)
        printf("  %d. PNR %d - %s (age %d)\n", i + 1, waitlist[i].pnr, waitlist[i].name, waitlist[i].age);
}

void cancelTicket(void)
{
    register int i;
    int pnr, hours, idx = -1;
    float refund;
    Passenger *p;

    printf("\n=== CANCEL TICKET ===\n");
    pnr = readInt("  Enter PNR: ", 1, 999999);
    for (i = 0; i < MAX_SEATS; i++)
        if (passengers[i].active && passengers[i].pnr == pnr) { idx = i; break; }
    if (idx < 0) { printf("  PNR not found.\n"); return; }

    p = &passengers[idx];
    printf("  Found: %s, Seat %d, Fare Rs %.2f\n", p->name, p->seatNo, p->fare);
    hours = readInt("  Hours left before departure: ", 0, 1000);
    if (readInt("  Confirm cancel? (1=Yes, 0=No): ", 0, 1) == 0) return;

    refund = calculateRefund(p->fare, hours);
    logCancellation(p, refund);
    printf("  Ticket cancelled. Refund: Rs %.2f\n", refund);

    p->active = 0;
    seats[idx].booked = 0;
    promoteWaitlist(idx + 1);
    saveData();
}
