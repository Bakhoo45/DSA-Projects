# Parking Lot Management System - Technical Documentation

## Standard Libraries Used

- **`<iostream>`**: Console I/O for user prompts and status output.
- **`<queue>`**: `std::queue<string>` to maintain arrival order in entry queue (FIFO).
- **`<stack>`**: `std::stack<string>` for each floor to manage cars (LIFO - Last In First Out).
- **`<vector>`**: Dynamic arrays for floors (`vector<stack<string>>`) and car metadata (`vector<Car>`).
- **`<list>`**: `std::list<string>` for overflow waitlist (supports fast front removal with `pop_front()`).
- **`<string>`**: String manipulation for license plates.
- **`<algorithm>`**: Utility functions like `reverse()` and `find_if()`.

---

## Core Data Structures

### `Car` Struct
```cpp
struct Car {
    string licensePlate;    // Car identifier
    int floorNumber;        // Which floor the car is parked (0-indexed)
    int position;           // Position on that floor (0-indexed from bottom)
};
```

### `ParkingLot` Class
Main class encapsulating all parking management logic.

---

## Private Members

| Member | Type | Purpose |
|--------|------|---------|
| `maxCarsPerFloor` | `int` | Maximum capacity per floor |
| `floors` | `vector<stack<string>>` | Dynamic array of stacks, one per floor |
| `entryQueue` | `queue<string>` | FIFO queue tracking arriving cars in order |
| `overflowWaitlist` | `list<string>` | Linked list for cars when all floors are full |
| `carDetails` | `vector<Car>` | Dynamic array maintaining current floor/position for each parked car |

---

## Private Helper Method

### `rebuildCarDetails()`
**Purpose**: Keeps car metadata synchronized with actual floor stacks.

**Logic**:
1. Clear existing car details vector
2. For each floor (0 to `floors.size()-1`):
   - Copy the floor's stack to temporary stack
   - Extract all cars (top to bottom) into vector
   - Reverse vector to get bottom-to-top order
   - Create `Car` entry for each with correct floor and position
3. Called after any parking/removal/expansion to maintain accuracy

**Why needed**: When a car is removed from middle of a stack, positions shift; this method recalculates all positions.

---

## Public Methods

### Constructor: `ParkingLot(int n)`
- **Parameter**: `n` = max cars per floor
- **Logic**: 
  - Sets `maxCarsPerFloor = n`
  - Initializes first empty floor: `floors.push_back(stack<string>())`

---

### `isParkingLotFull() -> bool`
- **Purpose**: Check if all floors are at capacity
- **Logic**: 
  - Iterate all floors
  - If any floor has `size() < maxCarsPerFloor`, return `false`
  - If loop completes, all full → return `true`

---

### `findAvailableFloor() -> int`
- **Purpose**: Locate first floor with space
- **Logic**: 
  - Loop through floors (0 to `size()-1`)
  - Return index of first floor where `size() < maxCarsPerFloor`
  - If none found, return `-1`
- **Use case**: Called before parking a car to decide which floor

---

### `addCar(string licensePlate)`
- **Purpose**: Record a new arriving car
- **Logic**: 
  - Enqueue license plate into `entryQueue`
  - Does NOT auto-park (preserves queue visibility)
- **Note**: Actual parking happens only via `parkCarsFromQueue()` call

---

### `parkCarsFromQueue()`
- **Purpose**: Process entry queue and assign cars to floors
- **Logic**:
  ```
  WHILE entry queue not empty:
    floorNum = findAvailableFloor()
    IF floorNum != -1:
      Dequeue car from entry queue
      Push car onto floors[floorNum] stack
      Print confirmation
    ELSE (parking lot full):
      WHILE entry queue not empty:
        Move remaining queued cars to overflow waitlist
        Print overflow message
  
  After loop: Call rebuildCarDetails() to update metadata
  ```
- **Outcome**: 
  - Cars occupy floors sequentially (fill floor 1, then 2, etc.)
  - Overflow cars go to waitlist
  - Car details updated with new floor/position

---

### `removeCar(string licensePlate)`
- **Purpose**: Remove a specific car (may not be at top of stack)
- **Logic**:
  ```
  FOR each floor i:
    tempStack = empty stack
    WHILE floor[i] not empty:
      Pop car from floor[i]
      IF car == target:
        found = true
        Print removal message
      ELSE:
        Push to tempStack
    
    WHILE tempStack not empty:
      Push back to floor[i] (restores order)
    
    IF found: break from loop

  IF not found:
    Print error, return
  
  IF overflow waitlist not empty:
    Take first car from waitlist
    Enqueue to entry queue
    Call parkCarsFromQueue() to park it
  
  Call rebuildCarDetails() to update metadata
  ```
- **Key insight**: Uses temporary stack to temporarily remove cars, find target, then restore others

---

### `expandFloors(int newFloors = 1)`
- **Purpose**: Dynamically add new floors to parking lot
- **Logic**:
  ```
  FOR i = 0 to newFloors-1:
    Add new empty stack to floors vector
  
  Print expansion confirmation
  
  IF overflow waitlist not empty:
    Move all overflow cars back to entry queue
    Call parkCarsFromQueue() to park them
  ```
- **Effect**: Increases capacity and allows blocked cars to park

---

### `displayStatus()`
- **Purpose**: Show current state of parking lot
- **Output sections**:

  1. **Floors and Parked Cars**:
     - For each floor: show occupancy (current/max) and cars bottom→top
     - Create temp stack copy, extract all cars in reverse order, display as chain

  2. **Entry Queue**:
     - Create temp queue copy
     - Display all queued cars in arrival order (front to back)

  3. **Overflow Waitlist**:
     - Display all cars in overflow (first to last)

  4. **Car Details**:
     - For each car in `carDetails`: print license plate, floor (1-indexed), position (1-indexed)

---

## Main Menu Loop

**File**: `main()` function

**Input Validation**:
- Read choice with `cin >> choice`
- If read fails: `cin.clear()` and `cin.ignore(10000, '\n')` to flush buffer
- Check range: `1 <= choice <= 6`
- Print error on invalid input, loop continues

**Menu Options**:

| Choice | Action |
|--------|--------|
| 1 | Add car: read license plate, call `addCar()` |
| 2 | Remove car: read license plate, call `removeCar()` |
| 3 | Display status: call `displayStatus()` |
| 4 | Expand floors: read number of new floors, call `expandFloors()` |
| 5 | Park waiting cars: call `parkCarsFromQueue()` |
| 6 | Exit: return 0 |

**Error Handling**:
- Try-catch block catches unexpected exceptions
- Input validation prevents crashes from non-integer or out-of-range inputs
- Empty license plate entries rejected

---

## Data Flow Summary

```
Add Car (1)
  ↓
[Car enqueued to entry queue]
  ↓
Park Waiting Cars (5)
  ↓
[Dequeue and assign to first available floor]
  ↓
[Rebuild car details with new floor/position]
  ↓
Display Status (3)
  ↓
[Show all queues, floors, and car metadata]

Remove Car (2)
  ↓
[Search floors, remove via temp stack]
  ↓
[Pull from overflow waitlist if available]
  ↓
[Park pulled car]
  ↓
[Rebuild car details]

Expand Floors (4)
  ↓
[Add new empty stacks]
  ↓
[Drain overflow back to entry queue]
  ↓
[Park them using new capacity]
```

---

## Time Complexities

| Operation | Complexity | Reason |
|-----------|-----------|--------|
| Add car | O(1) | Simple enqueue |
| Find available floor | O(F) | F = number of floors |
| Park from queue | O(Q + F) | Q = queued cars, F = floors |
| Remove car | O(F × C) | F = floors, C = max cars per floor |
| Rebuild car details | O(F × C) | Must scan all floors/positions |
| Display status | O(F × C) | Copy and print all floors |
| Expand floors | O(N + Q) | N = new floors, Q = overflow |

---

## Notes

- **LIFO parking model**: Last parked car must exit first (stack behavior).
- **Sequential filling**: Cars fill floors in order (floor 0, 1, 2...).
- **Queue preservation**: Entry queue maintains exact arrival order.
- **Dynamic resizing**: Both floor array and car details array grow as needed.
- **Rebuild pattern**: `rebuildCarDetails()` is called after every structural change to ensure accuracy.
