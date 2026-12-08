# Flowchart and Algorithm

## Main flow
```mermaid
flowchart TD
    A([Start]) --> B[Load data from passengers.dat]
    B --> C[Show main menu]
    C --> D{Choice}
    D -->|1| E[Display seat map]
    D -->|2| F[Book ticket]
    D -->|3| G[Cancel ticket]
    D -->|4| H[Fare estimator]
    D -->|5| I[Reservation report]
    D -->|6| J[View waiting list]
    D -->|7| K[Union demo]
    D -->|0| L[Save data]
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> M([End])
```

## Booking flow
```mermaid
flowchart TD
    A([Book ticket]) --> B{Free seats?}
    B -->|No| C{Waiting list space?}
    C -->|No| Z([Reject])
    C -->|Yes| D[Read details and ID]
    B -->|Yes| D
    D --> E{Seat available?}
    E -->|Yes| F[Find seat by preference]
    F --> G[Calculate fare]
    G --> H[Confirm ticket and save]
    E -->|No| I[Add to waiting list and save]
```

## Cancellation flow
```mermaid
flowchart TD
    A([Cancel ticket]) --> B[Enter PNR]
    B --> C{PNR found?}
    C -->|No| Z([Show error])
    C -->|Yes| D[Enter hours before departure]
    D --> E[Calculate refund by slab]
    E --> F[Write cancellation log]
    F --> G[Free the seat]
    G --> H{Waiting list empty?}
    H -->|No| I[Confirm first waiting passenger on the seat]
    H -->|Yes| J[Save]
    I --> J
```

## Algorithm (summary)
1. Load saved data; if none, initialise 40 seats.
2. Show menu, read choice (validated).
3. **Book:** read details → if seat free, assign by preference and compute fare; else add to waiting list. Save.
4. **Cancel:** find PNR → refund = fare × slab % → log → free seat → promote first waiting passenger. Save.
5. **Fare:** base (+window surcharge) × weekend peak × (1 − discount).
6. **Report:** loop over seats, count passengers, total revenue, write `report.txt`.
7. On exit, save data.
