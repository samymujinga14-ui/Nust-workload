# Module dependency diagram

```mermaid
flowchart TD
    Main[main.c] --> Employees[employees.c]
    Main --> Suppliers[suppliers.c]
    Main --> Assets[assets.c]
    Main --> Budget[budget.c]
    Main --> Reports[reports.c]
    Main --> Storage[storage.c]
    Main --> Utilities[utilities.c]
    Employees --> Records[records.c / records.h]
    Suppliers --> Records
    Assets --> Records
    Budget --> Records
    Reports --> Records
    Storage --> Records
    Employees --> Utilities
    Suppliers --> Utilities
    Assets --> Utilities
    Budget --> Utilities
```

`records.h` defines the shared record types and declares the application state. `records.c`
owns the arrays. The storage module serializes those arrays but does not own menu behavior.
