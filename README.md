# Sensor Logger Project


## Key Concepts Used

### Pointers
- Used in `updateValue(double* valuePtr, double newValue)` to modify the value directly through a pointer.

### Const Correctness and References
- Functions like for exaample the `addReading` use const references to avoid unnecessary copying while preventing modification.


- `printReading` function uses const references to safely read data without copying.
- Ensures efficient and safe access to parameters.

### Casting
- `static_cast<int>(doubleValue)` is used to round floating-point aggregate results (average, min, max) to integers before printing.


### Exceptions
- `throw std::string("Full")` when adding readings beyond capacity.
- `throw std::string("Empty")` when computing aggregates on empty arrays.
- `throw std::string("Bad index")` for invalid update indices.
- `try/catch` blocks in `main()` catch exceptions and print user-friendly error messages.

### Control Flow
- `switch` statements in the menu-driven `main()` function manage user choices.
- `if/else` structures handle input validation and submenu choices.
- Loops iterate through arrays for printing and aggregate calculations.
