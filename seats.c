/* seats.c - MODULE 1: Seats and file storage (Krithiksha V) */
#include <stdio.h>
#include <string.h>
#include "reservation.h"

Seat      seats[MAX_SEATS];
Passenger passengers[MAX_SEATS];
Passenger waitlist[MAX_WAIT];
int       waitCount = 0;
int       lastPNR   = 1000;

void initSeats(void)
{
    register int i;
    for (i = 0; i < MAX_SEATS; i++) {
        seats[i].seatNo = i + 1;
        seats[i].booked = 0;
        seats[i].type   = (i % 4 == 0 || i % 4 == 3) ? 'W' : 'A';
        passengers[i].active = 0;
    }
    waitCount = 0;
}

/* ASCII seat map: 2 + 2 layout. [XX] = booked, [nnW]/[nnA] = free */
void displaySeats(void)
{
    register int i;
    Seat *s;
    printf("\n  Route: %s\n", routeName);
    printf("  Legend: [01W] free window, [02A] free aisle, [XXX] booked\n");
    printf("  ------------------------------------------\n");
    for (i = 0; i < MAX_SEATS; i++) {
        s = &seats[i];
        if (i % 4 == 0) printf("   ");
        if (s->booked) printf("[XXX]");
        else           printf("[%02d%c]", s->seatNo, s->type);
        if (i % 4 == 1) printf("    ");      /* aisle */
        if (i % 4 == 3) printf("\n");
        else            printf(" ");
    }
    printf("  ------------------------------------------\n");
    printf("  Free: %d   Booked: %d   Waiting: %d\n",
           countFreeSeats(), MAX_SEATS - countFreeSeats(), waitCount);
}

int countFreeSeats(void)
{
    register int i;
    int free_seats = 0;
    for (i = 0; i < MAX_SEATS; i++)
        if (!seats[i].booked) free_seats++;
    return free_seats;
}

/* returns seat number, preferring 'W' or 'A'; falls back to any; 0 if full */
int findFreeSeat(char pref)
{
    register int i;
    for (i = 0; i < MAX_SEATS; i++)
        if (!seats[i].booked && seats[i].type == pref) return seats[i].seatNo;
    for (i = 0; i < MAX_SEATS; i++)
        if (!seats[i].booked) return seats[i].seatNo;
    return 0;
}

/* each route has its own bus, so its own data file: route0.dat, route1.dat ... */
static void dataFileName(char *buf)
{
    sprintf(buf, "route%d.dat", currentRoute);
}

void saveRoutes(void)
{
    FILE *fp = fopen("routes.dat", "wb");
    if (fp == NULL) return;
    fwrite(&routeCount,   sizeof(int), 1, fp);
    fwrite(&currentRoute, sizeof(int), 1, fp);
    fwrite(routes, sizeof(Route), MAX_ROUTES, fp);
    fclose(fp);
}

void loadRoutes(void)
{
    int rc, cr;
    Route tmp[MAX_ROUTES];
    FILE *fp = fopen("routes.dat", "rb");
    if (fp == NULL) return;                       /* keep default routes */
    if (fread(&rc, sizeof(int), 1, fp) == 1 &&
        fread(&cr, sizeof(int), 1, fp) == 1 &&
        fread(tmp, sizeof(Route), MAX_ROUTES, fp) == MAX_ROUTES &&
        rc >= 1 && rc <= MAX_ROUTES && cr >= 0 && cr < rc) {
        memcpy(routes, tmp, sizeof routes);
        routeCount = rc;
        currentRoute = cr;
    }
    fclose(fp);
}

void saveData(void)
{
    char fname[20];
    FILE *fp;
    dataFileName(fname);
    fp = fopen(fname, "wb");
    if (fp == NULL) { printf("  Error: could not save data.\n"); return; }
    fwrite(&lastPNR,   sizeof(int), 1, fp);
    fwrite(&waitCount, sizeof(int), 1, fp);
    fwrite(passengers, sizeof(Passenger), MAX_SEATS, fp);
    fwrite(waitlist,   sizeof(Passenger), MAX_WAIT, fp);
    fclose(fp);
}

int loadData(void)
{
    register int i;
    char fname[20];
    FILE *fp;
    dataFileName(fname);
    fp = fopen(fname, "rb");
    if (fp == NULL) return 0;
    if (fread(&lastPNR,   sizeof(int), 1, fp) != 1 ||
        fread(&waitCount, sizeof(int), 1, fp) != 1 ||
        fread(passengers, sizeof(Passenger), MAX_SEATS, fp) != MAX_SEATS ||
        fread(waitlist,   sizeof(Passenger), MAX_WAIT, fp)  != MAX_WAIT) {
        fclose(fp);
        initSeats();
        return 0;
    }
    fclose(fp);
    for (i = 0; i < MAX_SEATS; i++)
        seats[i].booked = passengers[i].active;
    return 1;
}
