# Parking Lot Management System - Technical Documentation

## Standard Libraries Used

- **`<iostream>`**: Console I/O for user prompts and status output.
- **`<stack>`**: `std::stack<string>` for each floor to manage cars (LIFO - Last In First Out).
- **`<vector>`**: Dynamic arrays for floors, entry/exit records, and car metadata.
- **`<list>`**: `std::list<string>` for overflow waitlist (supports fast front removal).
- **`<string>`**: String manipulation for license plates.
- **`<algorithm>`**: Utility functions like `reverse()`.
- **`<ctime>`**: Time tracking for entry/exit timestamps (`time_t`, `time()`, `localtime()`, `difftime()`).
- **`<iomanip>`** and **`<sstream>`**: Time formatting utilities.

---

## Core Data Structures

### `QueueEntry` Struct
```cpp
struct QueueEntry {
    string licensePlate;    // Car identifier
    time_t entryTime;       // When car entered parking lot
    time_t exitTime;        // When car exited (0 if still parked)
};
```
**Purpose**: Permanent log of all cars that enter the system. Never deleted - tracks complete entry/exit history.

### `Car` Struct
```cpp
struct Car {
    string licensePlate;    // Car identifier
    int floorNumber;        // Which floor the car is parked (0-indexed)
    int position;           // Position on that floor (0-indexed from bottom)
    time_t entryTime;       // When car entered
    time_t exitTime;        // When car exited
};
```
**Purpose**: Tracks currently parked cars with their location and timing information.

### `ParkingLot` Class
Main class encapsulating all parking management logic.

---

## Private Members

| Member | Type | Purpose |
|--------|------|---------|
| `maxCarsPerFloor` | `int` | Maximum capacity per floor |
| `floors` | `vector<stack<string>>` | Dynamic array of stacks, one per floor |
| `entryQueue` | `vector<QueueEntry>` | Permanent log tracking all cars with entry/exit timestamps |
| `overflowWaitlist` | `list<string>` | Linked list for cars when all floors are full |
| `carDetails` | `vector<Car>` | Dynamic array maintaining current floor/position for each parked car |

---

## Private Helper Methods

### `formatTime(time_t t) -> string`
- **Purpose**: Convert Unix timestamp to readable date/time string
- **Logic**:
  ```
  IF t == 0:
    Return "N/A"
  
  Convert to local time using localtime()
  Format as "YYYY-MM-DD HH:MM:SS" using strftime()
  Return formatted string
  ```
- **Use case**: Display entry/exit times in human-readable format

---

### `rebuildCarDetails()`
- **Purpose**: Recalculate car positions and floor numbers after any car removal
- **Logic**:
  ```
  Clear carDetails vector
  
  FOR each floor i:
    Copy floor stack to temporary stack
    Extract all cars into vector (top to bottom)
    Reverse vector to get bottom-to-top order
    
    FOR each position pos:
      Find entry time from entryQueue (where exitTime == 0)
      Add Car(licensePlate, floor, position, entryTime, 0) to carDetails
  ```
- **Why needed**: When a car in the middle of a stack is removed, other cars' positions shift; this method updates all positions accurately
- **Entry time source**: Retrieved from permanent `entryQueue` record instead of being lost

---

## Public Methods

### Constructor: `ParkingLot(int n)`
- **Parameter**: `n` = max cars per floor
- **Logic**: 
  - Sets `maxCarsPerFloor = n`
  - Initializes first empty floor: `floors.push_back(stack<string>())`

---

### `isParkingLotFull() -> bool`
- **Purpose**: Check if all floors are at maximum capacity
- **Logic**: 
  ```
  FOR each floor:
    IF floor.size() < maxCarsPerFloor:
      Return false
  Return true (all floors full)
  ```

---

### `findAvailableFloor() -> int`
- **Purpose**: Locate first floor with available space
- **Logic**: 
  ```
  FOR i = 0 to floors.size()-1:
    IF floors[i].size() < maxCarsPerFloor:
      Return i
  Return -1 (no space available)
  ```
- **Use case**: Called before parking to assign floor sequentially

---

### `addCar(string licensePlate)`
- **Purpose**: Add a new car to the parking lot
- **Logic**:
  ```
  Get current time (entryTime)
  Add QueueEntry(licensePlate, entryTime, 0) to entryQueue (permanent record)
  Print entry confirmation with timestamp
  
  Find available floor
  IF floor available:
    Push car onto floor stack
    Add Car details with floor, position, entryTime
    Print parking confirmation
  ELSE (parking lot full):
    Add car to overflow waitlist
    Print overflow message
  ```
- **Key point**: Entry is logged immediately in permanent `entryQueue` regardless of parking success

---

### `removeCar(string licensePlate)`
- **Purpose**: Remove a car from parking lot and track exit time
- **Logic**:
  ```
  Get current time (exitTime)
  
  // Update permanent entry/exit record
  FOR each entry in entryQueue:
    IF entry.licensePlate == target AND entry.exitTime == 0:
      Set entry.exitTime = exitTime
      Break
  
  // Search and remove from floors
  FOR each floor i:
    Create temporary stack
    WHILE floor not empty:
      Pop car from floor
      IF car == target:
        Mark found = true
        Display removal details (entry time, exit time, duration)
      ELSE:
        Push to temporary stack
    
    Restore temporary stack to floor (maintains order)
    IF found: break
  
  IF not found:
    Print error, return
  
  // Handle overflow waitlist
  IF overflow waitlist not empty:
    Take first car from overflow
    Find available floor
    Park car with new entry time
    Print confirmation
  
  Call rebuildCarDetails() to update positions
  ```
- **Duration calculation**: `difftime(exitTime, entryTime)` converted to hours, minutes, seconds

---

### `expandFloors(int newFloors = 1)`
- **Purpose**: Dynamically add new floors to parking lot
- **Logic**:
  ```
  FOR i = 0 to newFloors-1:
    Add new empty stack to floors vector
  
  Print expansion confirmation
  
  // Move overflow cars to new space
  WHILE overflow waitlist not empty:
    Take first car from overflow
    Find available floor
    Park car with current timestamp
    Add to car details
    Print parking confirmation
  ```
- **Effect**: Increases capacity and automatically parks waiting cars

---

### `displayStatus()`
- **Purpose**: Show complete parking lot state
- **Output sections**:

  1. **Floors and Parked Cars**:
     - For each floor: occupancy (current/max), cars displayed bottom→top
     - Uses temporary stack copy to preserve original order

  2. **Entry/Exit Record (Permanent Log)**:
     - All cars that have ever entered the system
     - For each entry:
       - License plate
       - Entry timestamp (formatted)
       - Exit timestamp (formatted) or "Still parked" if exitTime == 0
       - Duration in hours/minutes for exited cars

  3. **Overflow Waitlist**:
     - Cars waiting for available parking space
     - Displayed in FIFO order

  4. **Car Details (Currently Parked)**:
     - License plate, floor, position
     - Entry timestamp for each parked car

---

## Main Menu Loop

**File**: `main()` function

**Input Validation**:
- Read choice with `cin >> choice`
- If read fails: `cin.clear()` and `cin.ignore(10000, '\n')` to flush buffer
- Check range: `1 <= choice <= 5`
- Print error on invalid input, loop continues

**Menu Options**:

| Choice | Action |
|--------|--------|
| 1 | Add car: read license plate, call `addCar()` |
| 2 | Remove car: read license plate, call `removeCar()` |
| 3 | Display status: call `displayStatus()` |
| 4 | Expand floors: read number, call `expandFloors()` |
| 5 | Exit: return 0 |

**Error Handling**:
- Try-catch block catches unexpected exceptions
- Input validation prevents crashes from non-integer or out-of-range inputs
- Empty license plate entries rejected

---

## Data Flow Summary

```
Add Car (1)
  ↓
Record entry time
  ↓
Add to permanent entryQueue log
  ↓
Try to find available floor
  ↓
[If space available]
  ↓
Park on floor stack
  ↓
Add to carDetails with location & entry time
  ↓
[If parking full]
  ↓
Add to overflow waitlist

Remove Car (2)
  ↓
Record exit time
  ↓
Update exitTime in permanent entryQueue log
  ↓
Search floors with temporary stack
  ↓
Remove car (if found)
  ↓
Display entry time, exit time, duration
  ↓
[If overflow has waiting cars]
  ↓
Move first overflow car to available spot
  ↓
Rebuild carDetails to update positions

Expand Floors (4)
  ↓
Add new empty floor stacks
  ↓
[If overflow has waiting cars]
  ↓
Park overflow cars in new spaces
  ↓
Add to carDetails with new entry times

Display Status (3)
  ↓
Show floors with parked cars
  ↓
Show complete entry/exit record (permanent log)
  ↓
Show overflow waitlist
  ↓
Show currently parked car details with timestamps
```

---

## Time Complexities

| Operation | Complexity | Reason |
|-----------|-----------|--------|
| Add car | O(F) | F = number of floors; find available floor |
| Remove car | O(F × C) | F = floors, C = max cars per floor; search all positions |
| Rebuild car details | O(F × C) | Must scan all floors/positions |
| Display status | O(F × C + E) | F = floors, C = cars, E = entry log size |
| Expand floors | O(N + W) | N = new floors, W = overflow waitlist size |
| Find available floor | O(F) | Linear search through floors |

---

## Key Design Decisions

1. **Permanent Entry/Exit Log**:
   - `entryQueue` is a `vector<QueueEntry>`, not a `queue`
   - Never deleted - maintains complete history
   - Used as source of truth for entry times during rebuild

2. **Timestamp Tracking**:
   - All times stored as `time_t` (Unix timestamp)
   - Formatted for display using `localtime()` and `strftime()`
   - Duration calculated with `difftime()` for accuracy

3. **Overflow Handling**:
   - Cars in overflow automatically park when space becomes available
   - Happens during: car removal, floor expansion
   - Preserves FIFO order from overflow list

4. **Position Tracking**:
   - Positions can change when cars in middle of stack are removed
   - `rebuildCarDetails()` recalculates positions after every removal
   - Entry times preserved by looking up in permanent `entryQueue`

5. **Sequential Floor Assignment**:
   - `findAvailableFloor()` returns first available floor
   - Ensures floors fill in order (floor 1, then 2, etc.)

---

## Entry/Exit Record Behavior

The **Entry/Exit Record** (formerly called "entry queue") is now a **permanent log**:

- ✅ **Never empties** - records persist forever
- ✅ **Entry time** recorded when car enters system
- ✅ **Exit time** recorded when car leaves
- ✅ **Duration** calculated for exited cars
- ✅ **Status** shows "Still parked" for active cars
- ✅ **Complete history** of all vehicles that used the parking lot

This provides a complete audit trail of parking lot usage.

---

## Edge Cases Handled

- Empty parking lot display
- Full parking lot (overflow waitlist)
- Removing car from middle of floor stack
- Expanding parking lot with overflow cars waiting
- Invalid user inputs (non-numeric, out of range, empty strings)
- Time formatting for timestamps (readable format)
- Position recalculation after removals
- Entry time preservation during car movements
