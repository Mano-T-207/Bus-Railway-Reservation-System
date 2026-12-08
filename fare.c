/* fare.c - MODULE 4: Fare, reports, union demo (Mano T) */
#include <stdio.h>
#include <string.h>
#include "reservation.h"

/* Dynamic fare: window surcharge, weekend peak, senior/student discount */
float calculateFare(int seatNo, int category, int day)
{
    auto float fare = baseFare;
    if (seats[seatNo - 1].type == 'W') fare += windowSurcharge;
    if (day >= 6)                      fare *= peakMultiplier;
    if (category == 2)                 fare *= (1.0f - seniorDiscount);
    else if (category == 3)            fare *= (1.0f - studentDiscount);
    return fare;
}

void fareEstimator(void)
{
    int seatNo = readInt("\n  Seat number to check (1-40): ", 1, MAX_SEATS);
    int cat    = readInt("  Category (1.Normal 2.Senior 3.Student): ", 1, 3);
    int day    = readInt("  Travel day (1=Mon ... 7=Sun): ", 1, 7);
    printf("  Estimated fare: Rs %.2f\n", calculateFare(seatNo, cat, day));
}

void generateReport(void)
{
    register int i;
    int count = 0, normal = 0, senior = 0, student = 0;
    float total = 0;
    const Passenger *p;
    FILE *fp = fopen("report.txt", "w");

    printf("\n=== RESERVATION REPORT : %s ===\n", routeName);
    printf("  %-6s %-5s %-20s %-4s %-10s\n", "PNR", "Seat", "Name", "Age", "Fare");
    for (i = 0; i < MAX_SEATS; i++) {
        p = &passengers[i];
        if (!p->active) continue;
        printf("  %-6d %-5d %-20s %-4d Rs %.2f\n", p->pnr, p->seatNo, p->name, p->age, p->fare);
        if (fp) fprintf(fp, "%d,%d,%s,%d,%.2f\n", p->pnr, p->seatNo, p->name, p->age, p->fare);
        count++; total += p->fare;
        if (p->category == 1) normal++; else if (p->category == 2) senior++; else student++;
    }
    printf("  ------------------------------------------\n");
    printf("  Booked: %d | Normal: %d  Senior: %d  Student: %d\n", count, normal, senior, student);
    printf("  Total revenue: Rs %.2f | Waiting: %d\n", total, waitCount);
    if (fp) { fprintf(fp, "TOTAL,%d tickets,Rs %.2f\n", count, total); fclose(fp);
              printf("  (Report also saved to report.txt)\n"); }
}

/* Shows that all union members share the same memory */
void unionDemo(void)
{
    IdDetails u;
    memset(&u, 0, sizeof u);
    printf("\n=== UNION DEMO (shared memory) ===\n");
    printf("  sizeof(IdDetails) = %zu bytes (= largest member, not the sum)\n", sizeof(IdDetails));
    strcpy(u.passport, "P1234567");
    printf("  After writing passport : passport = %s\n", u.passport);
    strcpy(u.aadhaar, "123456789012");
    printf("  After writing aadhaar  : aadhaar  = %s\n", u.aadhaar);
    printf("  Now reading passport   : passport = %s  <- overwritten!\n", u.passport);
    printf("  That is why Passenger has the tag 'idType' to know the active member.\n");
}

/* ================= ROUTE MANAGEMENT ================= */

/* make route idx the active one (copies its name and fare into the shared settings) */
void applyRoute(int idx)
{
    currentRoute = idx;
    strcpy(routeName, routes[idx].name);
    baseFare = routes[idx].baseFare;
}

void listRoutes(void)
{
    register int i;
    printf("\n=== AVAILABLE ROUTES ===\n");
    for (i = 0; i < routeCount; i++)
        printf("  %d. %-26s Base fare: Rs %.2f %s\n", i + 1, routes[i].name,
               routes[i].baseFare, (i == currentRoute) ? "<- current" : "");
}

void selectRoute(void)
{
    int pick;
    listRoutes();
    pick = readInt("  Select route number: ", 1, routeCount);
    if (pick - 1 == currentRoute) { printf("  Already on this route.\n"); return; }
    saveData();                      /* save the route we are leaving */
    applyRoute(pick - 1);
    initSeats();
    lastPNR = 1000;
    if (loadData() && countFreeSeats() < MAX_SEATS) printf("  Existing bookings for this route loaded.\n");
    saveRoutes();
    printf("  Route changed to: %s (base fare Rs %.2f)\n", routeName, baseFare);
}

void addRoute(void)
{
    char name[50];
    int fare;
    register int i;

    if (routeCount >= MAX_ROUTES) { printf("  Route list is full (max %d).\n", MAX_ROUTES); return; }
    readString("\n  Enter new route (e.g. Coimbatore - Ooty): ", name, sizeof name);
    if (name[0] == '\0') { printf("  Route name cannot be empty.\n"); return; }
    for (i = 0; i < routeCount; i++)
        if (strcmp(routes[i].name, name) == 0) { printf("  This route already exists.\n"); return; }
    fare = readInt("  Base fare in Rs (100-5000): ", 100, 5000);

    strcpy(routes[routeCount].name, name);
    routes[routeCount].baseFare = (float)fare;
    routeCount++;
    saveRoutes();
    printf("  Route added: %s (Rs %d)\n", name, fare);

    if (readInt("  Switch to this route now? (1=Yes, 0=No): ", 0, 1)) {
        saveData();
        applyRoute(routeCount - 1);
        initSeats();
        lastPNR = 1000;
        loadData();
        saveRoutes();
        printf("  Now on route: %s\n", routeName);
    }
}

void changeRouteFare(void)
{
    int fare = readInt("\n  New base fare for current route in Rs (100-5000): ", 100, 5000);
    baseFare = (float)fare;
    routes[currentRoute].baseFare = baseFare;
    saveRoutes();
    printf("  %s base fare is now Rs %d (already booked tickets keep their old fare)\n", routeName, fare);
}

void routeMenu(void)
{
    int ch;
    do {
        printf("\n--- ROUTE MANAGEMENT (current: %s) ---\n", routeName);
        printf("  1. View routes\n  2. Select route\n  3. Add new route\n  4. Change base fare of current route\n  0. Back\n");
        ch = readInt("  Enter choice: ", 0, 4);
        switch (ch) {
            case 1: listRoutes();       break;
            case 2: selectRoute();      break;
            case 3: addRoute();         break;
            case 4: changeRouteFare();  break;
        }
    } while (ch != 0);
}
