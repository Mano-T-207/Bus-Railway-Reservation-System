# Flowchart and Algorithm

## Main flow
```mermaid
flowchart TD
    A([Start]) --> B["Load route list and the selected route's data"]
    B --> C[Show main menu]
    C --> D{Choice}
    D -->|1| E[Display seat map]
    D -->|2| F[Book ticket]
    D -->|3| G[Cancel ticket]
    D -->|4| H[Fare estimator]
    D -->|5| I[Reservation report]
    D -->|6| J[View waiting list]
    D -->|7| K[Union demo]
    D -->|8| R["Routes: view, select, add, change fare"]
    D -->|0| L[Save data]
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    R --> C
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
1. Load the route list; if no saved data exists, start with default routes and 40 free seats per route.
2. Show the menu and read a validated choice.
3. **Book:** read details, then if a seat is free assign it by preference and compute the fare; otherwise add the passenger to the waiting list. Save.
4. **Cancel:** find the PNR, refund = fare x slab percentage (90%, 50% or 25%), write the log, free the seat, then confirm the first waiting passenger. Save.
5. **Fare:** base fare (plus window surcharge) x weekend peak x (1 minus discount).
6. **Report:** loop over the seats, count passengers and total revenue, and write `report.txt`.
7. **Routes:** view the list, select a route (loads that route's bus), add a route, or change a fare.
8. On exit, save the data.
