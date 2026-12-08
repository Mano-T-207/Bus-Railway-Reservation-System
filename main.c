/* main.c - main menu (Mano T) */
#include <stdio.h>
#include "reservation.h"

int main(void)
{
    int choice;
    loadRoutes();
    applyRoute(currentRoute);
    initSeats();
    if (loadData()) printf("Previous data loaded.\n");

    do {
        printf("\n=========================================\n");
        printf("  BUS & RAILWAY RESERVATION SYSTEM\n");
        printf("  Route: %s\n", routeName);
        printf("=========================================\n");
        printf("  1. Display seats\n");
        printf("  2. Book ticket\n");
        printf("  3. Cancel ticket\n");
        printf("  4. Fare estimator\n");
        printf("  5. Reservation report\n");
        printf("  6. View waiting list\n");
        printf("  7. Union demo\n");
        printf("  8. Routes (view / select / add / change fare)\n");
        printf("  0. Save and exit\n");
        choice = readInt("  Enter choice: ", 0, 8);

        switch (choice) {
            case 1: displaySeats();   break;
            case 2: bookTicket();     break;
            case 3: cancelTicket();   break;
            case 4: fareEstimator();  break;
            case 5: generateReport(); break;
            case 6: viewWaitlist();   break;
            case 7: unionDemo();      break;
            case 8: routeMenu();      break;
            case 0: saveData(); saveRoutes(); printf("  Data saved. Goodbye!\n"); break;
        }
    } while (choice != 0);
    return 0;
}
