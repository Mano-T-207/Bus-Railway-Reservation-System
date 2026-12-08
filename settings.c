/* settings.c - shared settings (extern) and input helpers */
#include <stdio.h>
#include <string.h>
#include "reservation.h"

float baseFare        = 500.0f;
float peakMultiplier  = 1.25f;   /* Sat & Sun */
float seniorDiscount  = 0.20f;
float studentDiscount = 0.10f;
float windowSurcharge = 50.0f;
char  routeName[50]   = "Coimbatore - Chennai";

/* default routes; more can be added while the program runs */
Route routes[MAX_ROUTES] = {
    { "Coimbatore - Chennai",   500.0f },
    { "Coimbatore - Bangalore", 650.0f },
    { "Coimbatore - Madurai",   300.0f }
};
int routeCount   = 3;
int currentRoute = 0;

int readInt(const char *prompt, int min, int max)
{
    int v;
    int c;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &v) != 1) {
            while ((c = getchar()) != '\n' && c != EOF) ;
            printf("  Invalid input. Enter a number.\n");
            continue;
        }
        while ((c = getchar()) != '\n' && c != EOF) ;
        if (v < min || v > max) {
            printf("  Enter a value between %d and %d.\n", min, max);
            continue;
        }
        return v;
    }
}

void readString(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\n")] = '\0';
}
