/* reservation.h - shared declarations (Team 10)
 * Bus and Railway Reservation Management System */
#ifndef RESERVATION_H
#define RESERVATION_H

#define MAX_SEATS 40
#define MAX_WAIT  10

/* ---------- UNION: alternative passenger ID (needs a tag) ---------- */
typedef enum { ID_PASSPORT = 1, ID_AADHAAR = 2, ID_COLLEGE = 3 } IdType;

typedef union {
    char passport[16];
    char aadhaar[13];
    char collegeId[12];
} IdDetails;

/* ---------- STRUCTURES ---------- */
typedef struct {
    int  seatNo;
    int  booked;      /* 1 = booked, 0 = free */
    char type;        /* 'W' window, 'A' aisle */
} Seat;

typedef struct {
    int       pnr;
    char      name[40];
    int       age;
    int       seatNo;
    int       category;   /* 1 normal, 2 senior, 3 student */
    int       travelDay;  /* 1=Mon ... 7=Sun */
    IdType    idType;     /* TAG: tells which union member is active */
    IdDetails id;
    float     fare;
    int       active;
} Passenger;

/* ---------- Route list (admin can add routes at run time) ---------- */
#define MAX_ROUTES 10
typedef struct {
    char  name[50];
    float baseFare;
} Route;

/* ---------- EXTERN: shared reservation settings (defined in settings.c) ---------- */
extern float baseFare;
extern float peakMultiplier;
extern float seniorDiscount;
extern float studentDiscount;
extern float windowSurcharge;
extern char  routeName[50];     /* currently selected route */
extern Route routes[MAX_ROUTES];
extern int   routeCount;
extern int   currentRoute;

/* ---------- shared data (defined in seats.c) ---------- */
extern Seat      seats[MAX_SEATS];
extern Passenger passengers[MAX_SEATS];
extern Passenger waitlist[MAX_WAIT];
extern int       waitCount;
extern int       lastPNR;

/* ---------- settings.c : input helpers ---------- */
int  readInt(const char *prompt, int min, int max);
void readString(const char *prompt, char *buf, int size);

/* ---------- Module 1 : seats.c (Krithiksha V) ---------- */
void initSeats(void);
void displaySeats(void);
int  countFreeSeats(void);
int  findFreeSeat(char pref);
void saveData(void);
int  loadData(void);
void saveRoutes(void);
void loadRoutes(void);

/* ---------- Module 2 : booking.c (Madhu Sudhanan S) ---------- */
void bookTicket(void);
void getIdDetails(Passenger *p);
void assignSeat(Passenger *p, int seatNo);
int  addToWaitlist(Passenger *p);

/* ---------- Module 3 : cancel.c (Madhumitha M) ---------- */
void  cancelTicket(void);
float calculateRefund(float fare, int hoursBefore);
void  promoteWaitlist(int seatNo);
void  logCancellation(const Passenger *p, float refund);
void  viewWaitlist(void);

/* ---------- Module 4 : fare.c + main.c (Mano T) ---------- */
float calculateFare(int seatNo, int category, int day);
void  fareEstimator(void);
void  generateReport(void);
void  unionDemo(void);
void  applyRoute(int idx);
void  listRoutes(void);
void  selectRoute(void);
void  addRoute(void);
void  changeRouteFare(void);
void  routeMenu(void);

#endif
