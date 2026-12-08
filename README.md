# Bus and Railway Reservation Management System

**Course:** C Programming (U25RCSG01) | **Team 10 – Project 10**

## Team Members and Modules
| Roll No | Name | GitHub Username | Module |
|---|---|---|---|
| 26CS191 | Krithiksha V | @Krithiksha13| Module 1 – `seats.c` (seat map, file save/load) |
| 26CS198 | Madhu Sudhanan S | @madhusudhanan392008-web | Module 2 – `booking.c` (booking, ID union, waiting list entry) |
| 26CS200 | Madhumitha M | @Madhu829829 | Module 3 – `cancel.c` (cancellation, refund, auto-promotion) |
| 26CS207 | Mano T | @Mano-T-207| Module 4 – `fare.c`, `main.c` (fare, report, menu) |

## Problem Statement
Manual bus/railway ticket booking leads to double-booked seats, wrong fares, unfair refunds and lost records. This console program manages seats, bookings, cancellations, fares and reports, and stores everything in files.

## Features
- ASCII seat map (window/aisle seats, booked/free)
- Book ticket with passenger details and ID proof
- Cancel ticket with refund slabs
- Dynamic fare calculation
- Reservation report (also saved to `report.txt`)
- Data saved automatically (`route0.dat` (one data file per route) and `routes.dat`) and cancellation log (`cancellations.txt`)

- **Multiple routes:** choose from a route list, add your own routes and fares while the program runs (menu option 8). Each route has its own bus and its own saved bookings.

## Unique Features
1. **Waiting list with auto-confirmation** – when a ticket is cancelled, the first waiting passenger gets the seat automatically.
2. **Dynamic fare** – window surcharge, weekend peak pricing, senior (20%) and student (10%) discounts.
3. **Refund slabs** – 90% (48h+), 50% (24–47h), 25% (under 24h).

## C Concepts Used
| Concept | Where |
|---|---|
| Arrays | `seats[]`, `passengers[]`, `waitlist[]` |
| Functions | 20+ user-defined functions across 5 files |
| Pointers | `Passenger *p` in `getIdDetails()`, `assignSeat()`; `const Passenger *` in reports |
| Structures | `Seat`, `Passenger` |
| Union | `IdDetails` (passport / Aadhaar / college ID) with tag `idType`; Menu option 7 demonstrates shared memory |
| File pointers | `fopen/fread/fwrite/fprintf/fclose` for `route0.dat` (one data file per route) and `routes.dat`, `cancellations.txt`, `report.txt` |
| auto | local variables, e.g. `auto Passenger p` in `bookTicket()` |
| register | loop counters, e.g. `register int i` |
| static | `static int bookingCount` in `bookTicket()` |
| extern | `baseFare`, `routeName`, etc. defined in `settings.c`, used in other files |

## Project Structure
```
bus-railway-reservation/
├── README.md
├── .gitignore
├── src/
│   ├── reservation.h
│   ├── main.c
│   ├── seats.c
│   ├── booking.c
│   ├── cancel.c
│   ├── fare.c
│   └── settings.c
├── docs/flowchart.md
├── screenshots/
└── presentation/
```

## How to Compile and Run
**GCC (Windows/Linux/Mac):**
```bash
gcc src/*.c -o reservation
./reservation          # Linux / Mac
reservation.exe        # Windows
```
**Dev-C++:** File → New → Project → Console Application (C), add all `.c` and `.h` files from `src/`, then Execute → Compile & Run.

## Flowchart
See [docs/flowchart.md](docs/flowchart.md).

## Screenshots
![Seat map](screenshots/01-seat-map.png)
![Booking](screenshots/02-booking.png)
![Cancel and waiting list](screenshots/03-cancel-waitlist.png)
![Union demo](screenshots/04-union-demo.png)

## Links
- Repository:https://github.com/Mano-T-207/Bus-Railway-Reservation-System 
- GitHub Pages: https://your-username.github.io/bus-railway-reservation/
