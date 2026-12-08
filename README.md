# Bus and Railway Reservation Management System

**Course:** C Programming (U25RCSG01) | **Team 10 – Project 10**

**Live page:** https://mano-t-207.github.io/Bus-Railway-Reservation-System/
**Repository:** https://github.com/Mano-T-207/Bus-Railway-Reservation-System

## Team Members and Modules
| Roll No | Name | GitHub | Module |
|---|---|---|---|
| 26CS191 | Krithiksha V | [@Krithiksha13](https://github.com/Krithiksha13) | Module 1: `seats.c` (seat map, file save and load) |
| 26CS198 | Madhu Sudhanan S | [@madhusudhanan392008-web](https://github.com/madhusudhanan392008-web) | Module 2: `booking.c` (booking, ID union, waiting list entry) |
| 26CS200 | Madhumitha M | [@Madhu829829](https://github.com/Madhu829829) | Module 3: `cancel.c` (cancellation, refund, auto-promotion) |
| 26CS207 | Mano T | [@Mano-T-207](https://github.com/Mano-T-207) | Module 4: `fare.c`, `main.c`, `settings.c` (fare, report, menu, routes) |

## Problem Statement
Manual bus and railway ticket booking leads to double-booked seats, wrong fares, unfair refunds and lost records. This console program manages seats, bookings, cancellations, fares and reports from one menu, and stores everything in files.

## Features
- ASCII seat map (window and aisle seats, booked and free)
- Book a ticket with passenger details and ID proof
- Cancel a ticket with refund slabs
- Dynamic fare calculation and a fare estimator
- Reservation report (also saved to `report.txt`)
- Waiting list view
- **Multiple routes** (menu option 8): view the route list, select a route, add your own route and fare, or change a fare. Each route has its own bus and its own saved bookings.
- Data is saved automatically: `routes.dat` (route list), one `routeN.dat` file per route (for example `route0.dat`), and `cancellations.txt` (cancellation log).

## Menu
```
1. Display seats            5. Reservation report
2. Book ticket              6. View waiting list
3. Cancel ticket            7. Union demo
4. Fare estimator           8. Routes (view / select / add / change fare)
0. Save and exit
```

## Unique Features
1. **Waiting list with auto-confirmation:** when a ticket is cancelled, the first waiting passenger gets that seat automatically.
2. **Dynamic fare:** window surcharge, weekend peak pricing, senior (20%) and student (10%) discounts.
3. **Refund slabs:** 90% (48 hours or more), 50% (24 to 47 hours), 25% (under 24 hours).
4. **Multiple routes** with separate buses and fares.

## C Concepts Used
| Concept | Where |
|---|---|
| Arrays | `seats[]`, `passengers[]`, `waitlist[]` |
| Functions | 20+ user-defined functions across 6 source files |
| Pointers | `Passenger *p` in `getIdDetails()` and `assignSeat()`; `const Passenger *` in reports |
| Structures | `Seat`, `Passenger` |
| Union | `IdDetails` (passport, Aadhaar or college ID) with tag `idType`; menu option 7 shows shared memory |
| File pointers | `fopen`, `fread`, `fwrite`, `fprintf`, `fclose` for `routes.dat`, `routeN.dat`, `cancellations.txt`, `report.txt` |
| auto | local variables, for example `auto Passenger p` in `bookTicket()` |
| register | loop counters, for example `register int i` |
| static | `static int bookingCount` in `bookTicket()` |
| extern | `baseFare`, `routeName` and other settings defined in `settings.c`, used in other files |

## Project Structure
```
Bus-Railway-Reservation-System/
├── README.md
├── src/
│   ├── reservation.h
│   ├── main.c
│   ├── seats.c
│   ├── booking.c
│   ├── cancel.c
│   ├── fare.c
│   └── settings.c
├── docs/
│   └── flowchart.md
├── screenshots/
│   ├── seat_map.png
│   ├── Booking.png
│   ├── Cancel.png
│   ├── waiting_list.png
│   └── Union_demo.png
└── presentation/
    └── Team10-PPT.pptx
```

## How to Compile and Run
**GCC (Windows, Linux, Mac):**
```bash
gcc src/*.c -o reservation
./reservation          # Linux / Mac
reservation.exe        # Windows
```
**Dev-C++:** File, New, Project, Console Application (C). Add all `.c` and `.h` files from `src/`, then Execute, Rebuild All, and Run.

## Flowchart and Algorithm
[View the flowchart and algorithm](https://github.com/Mano-T-207/Bus-Railway-Reservation-System/blob/main/docs/flowchart.md)

(The flowchart is drawn with Mermaid, which GitHub shows directly on that page.)

## Screenshots

**Seat map (all 40 seats free)**

![Seat map](screenshots/seat_map.png)

**Booking a ticket (student fare with window seat)**

![Booking](screenshots/Booking.png)

**Cancelling a ticket (50% refund slab)**

![Cancel](screenshots/Cancel.png)

**Waiting list**

![Waiting list](screenshots/waiting_list.png)

**Union demo (shared memory)**

![Union demo](screenshots/Union_demo.png)

## Links
- Repository: https://github.com/Mano-T-207/Bus-Railway-Reservation-System
- GitHub Pages: https://mano-t-207.github.io/Bus-Railway-Reservation-System/
- Flowchart: https://github.com/Mano-T-207/Bus-Railway-Reservation-System/blob/main/docs/flowchart.md
