#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include <list>
#include <string>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

struct QueueEntry {
    string licensePlate;
    time_t entryTime;
    time_t exitTime;
    
    QueueEntry(string plate = "", time_t entry = 0, time_t exit = 0)
        : licensePlate(plate), entryTime(entry), exitTime(exit) {}
};

struct Car {
    string licensePlate;
    int floorNumber;
    int position;
    time_t entryTime;
    time_t exitTime;
    
    Car(string plate = "", int floor = -1, int pos = -1, time_t entry = 0, time_t exit = 0)
        : licensePlate(plate), floorNumber(floor), position(pos), entryTime(entry), exitTime(exit) {}
};

class ParkingLot {
private:
    int maxCarsPerFloor;
    vector<stack<string>> floors;  // Dynamic array of stacks for each floor
    vector<QueueEntry> entryQueue;      // Record of all cars with entry/exit time (permanent log)
    list<string> overflowWaitlist; // Linked list for overflow
    vector<Car> carDetails;        // Dynamic array maintaining car details
    
    // Format a time value into a human-readable string.
    string formatTime(time_t t) {
        if (t == 0) return "N/A";
        char buffer[80];
        struct tm* timeinfo = localtime(&t);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
        return string(buffer);
    }

    // Recompute all car details to keep floor/position accurate after moves.
    void rebuildCarDetails() {
        carDetails.clear();
        for (int i = 0; i < floors.size(); i++) {
            vector<string> cars;
            stack<string> temp = floors[i];
            while (!temp.empty()) {
                cars.push_back(temp.top());
                temp.pop();
            }
            reverse(cars.begin(), cars.end()); // bottom to top
            for (int pos = 0; pos < cars.size(); pos++) {
                // Find entry time from permanent entry queue record
                time_t entryTime = 0;
                for (const auto& entry : entryQueue) {
                    if (entry.licensePlate == cars[pos] && entry.exitTime == 0) {
                        entryTime = entry.entryTime;
                        break;
                    }
                }
                carDetails.push_back(Car(cars[pos], i, pos, entryTime, 0));
            }
        }
    }
    
public:
    ParkingLot(int n) : maxCarsPerFloor(n) {
        floors.push_back(stack<string>()); // Initialize first floor
    }
    
    // Check whether every floor has reached capacity.
    bool isParkingLotFull() {
        for (const auto& floor : floors) {
            if (floor.size() < maxCarsPerFloor) {
                return false;
            }
        }
        return true;
    }
    
    // Locate the first floor with an open spot; return -1 if none.
    int findAvailableFloor() {
        for (int i = 0; i < floors.size(); i++) {
            if (floors[i].size() < maxCarsPerFloor) {
                return i;
            }
        }
        return -1; // No floor available
    }
    
    // Log a car's arrival, park it if space exists, otherwise queue it in overflow.
    void addCar(string licensePlate) {
        time_t entryTime = time(nullptr);
        entryQueue.push_back(QueueEntry(licensePlate, entryTime, 0));
        cout << "Car " << licensePlate << " entered queue at " << formatTime(entryTime) << endl;
        
        // Try to park immediately
        int floorNum = findAvailableFloor();
        if (floorNum != -1) {
            floors[floorNum].push(licensePlate);
            carDetails.push_back(Car(licensePlate, floorNum, floors[floorNum].size() - 1, entryTime, 0));
            cout << "Car " << licensePlate << " parked on Floor " << (floorNum + 1) << endl;
        } else {
            overflowWaitlist.push_back(licensePlate);
            cout << "Car " << licensePlate << " added to overflow waitlist (parking full)." << endl;
        }
    }
    
    // Remove a specific car, log exit time, reshuffle stacks, and backfill from overflow.
    void removeCar(string licensePlate) {
        bool found = false;
        time_t exitTime = time(nullptr);
        
        // Update exit time in entry queue record
        for (auto& entry : entryQueue) {
            if (entry.licensePlate == licensePlate && entry.exitTime == 0) {
                entry.exitTime = exitTime;
                break;
            }
        }
        
        // Search for car in floors
        for (int i = 0; i < floors.size(); i++) {
            stack<string> tempStack;
            
            while (!floors[i].empty()) {
                string car = floors[i].top();
                floors[i].pop();
                
                if (car == licensePlate) {
                    found = true;
                    
                    // Find car details to show entry/exit times
                    for (auto& carDetail : carDetails) {
                        if (carDetail.licensePlate == licensePlate) {
                            carDetail.exitTime = exitTime;
                            cout << "Car " << licensePlate << " removed from Floor " << (i + 1) << endl;
                            cout << "  Entry Time: " << formatTime(carDetail.entryTime) << endl;
                            cout << "  Exit Time:  " << formatTime(exitTime) << endl;
                            
                            // Calculate duration
                            if (carDetail.entryTime > 0) {
                                double duration = difftime(exitTime, carDetail.entryTime);
                                int hours = (int)duration / 3600;
                                int minutes = ((int)duration % 3600) / 60;
                                int seconds = (int)duration % 60;
                                cout << "  Duration: " << hours << "h " << minutes << "m " << seconds << "s" << endl;
                            }
                            break;
                        }
                    }
                } else {
                    tempStack.push(car);
                }
            }
            
            // Put cars back (in reverse order due to stack nature)
            while (!tempStack.empty()) {
                floors[i].push(tempStack.top());
                tempStack.pop();
            }
            
            if (found) break;
        }
        
        if (!found) {
            cout << "Car " << licensePlate << " not found in parking lot." << endl;
            return;
        }
        
        // Move car from overflow waitlist if available
        if (!overflowWaitlist.empty()) {
            string waitingCar = overflowWaitlist.front();
            overflowWaitlist.pop_front();
            
            int floorNum = findAvailableFloor();
            if (floorNum != -1) {
                time_t newEntryTime = time(nullptr);
                floors[floorNum].push(waitingCar);
                carDetails.push_back(Car(waitingCar, floorNum, floors[floorNum].size() - 1, newEntryTime, 0));
                cout << "Car " << waitingCar << " moved from overflow and parked on Floor " << (floorNum + 1) << endl;
            }
        }

        // Refresh car details after removal (and any subsequent parking).
        rebuildCarDetails();
    }
    
    // Add new empty floors and attempt to park waiting cars.
    void expandFloors(int newFloors = 1) {
        for (int i = 0; i < newFloors; i++) {
            floors.push_back(stack<string>());
        }
        cout << "Parking lot expanded! Total floors now: " << floors.size() << endl;
        
        // Try to park cars from overflow waitlist
        if (!overflowWaitlist.empty()) {
            while (!overflowWaitlist.empty()) {
                string car = overflowWaitlist.front();
                overflowWaitlist.pop_front();
                
                int floorNum = findAvailableFloor();
                if (floorNum != -1) {
                    time_t parkTime = time(nullptr);
                    floors[floorNum].push(car);
                    carDetails.push_back(Car(car, floorNum, floors[floorNum].size() - 1, parkTime, 0));
                    cout << "Car " << car << " moved from overflow and parked on Floor " << (floorNum + 1) << endl;
                }
            }
        }
    }
    
    // Print current occupancy, entry/exit log, overflow queue, and per-car details.
    void displayStatus() {
        cout << "\n========== PARKING LOT STATUS ==========" << endl;
        
        // Display floors and parked cars
        cout << "\nFloors and Parked Cars:" << endl;
        for (int i = 0; i < floors.size(); i++) {
            cout << "Floor " << (i + 1) << " (" << floors[i].size() << "/" << maxCarsPerFloor << " spots): ";
            
            if (floors[i].empty()) {
                cout << "Empty";
            } else {
                stack<string> tempStack = floors[i];
                vector<string> cars;
                
                while (!tempStack.empty()) {
                    cars.push_back(tempStack.top());
                    tempStack.pop();
                }
                
                reverse(cars.begin(), cars.end());
                for (int j = 0; j < cars.size(); j++) {
                    cout << cars[j];
                    if (j < cars.size() - 1) cout << " -> ";
                }
            }
            cout << endl;
        }
        
        // Display entry queue
        cout << "\nEntry/Exit Record (" << entryQueue.size() << " total cars): ";
        if (entryQueue.empty()) {
            cout << "Empty";
        } else {
            cout << endl;
            for (const auto& entry : entryQueue) {
                cout << "  " << entry.licensePlate 
                     << " | Entry: " << formatTime(entry.entryTime);
                if (entry.exitTime > 0) {
                    cout << " | Exit: " << formatTime(entry.exitTime);
                    double duration = difftime(entry.exitTime, entry.entryTime);
                    int hours = (int)duration / 3600;
                    int minutes = ((int)duration % 3600) / 60;
                    cout << " (" << hours << "h " << minutes << "m)";
                } else {
                    cout << " | Exit: Still parked";
                }
                cout << endl;
            }
        }
        
        // Display overflow waitlist
        cout << "Overflow Waitlist (" << overflowWaitlist.size() << " cars): ";
        if (overflowWaitlist.empty()) {
            cout << "Empty";
        } else {
            for (const auto& car : overflowWaitlist) {
                cout << car << " ";
            }
        }
        cout << endl;
        
        // Display parked car details
        cout << "\nCar Details (currently parked):" << endl;
        for (const auto& car : carDetails) {
            cout << "  " << car.licensePlate << " - Floor " << (car.floorNumber + 1) 
                 << ", Position " << (car.position + 1);
            if (car.entryTime > 0) {
                cout << " | Entry: " << formatTime(car.entryTime);
            }
            cout << endl;
        }
        
        cout << "\n========================================\n" << endl;
    }
};

int main() {
    int maxCars = 3; // Max cars per floor
    ParkingLot lot(maxCars);
    
    cout << "===== PARKING LOT MANAGEMENT SYSTEM =====" << endl;
    cout << "Max cars per floor: " << maxCars << endl << endl;
    
    int choice;
    string carPlate;
    
    while (true) {
        try {
            cout << "\n===== MENU =====" << endl;
            cout << "1. Add a car" << endl;
            cout << "2. Remove a car" << endl;
            cout << "3. Display parking lot status" << endl;
            cout << "4. Expand parking lot" << endl;
            cout << "5. Exit" << endl;
            cout << "Enter your choice (1-5): ";
            
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "ERROR: Invalid input! Please enter a number between 1 and 5." << endl;
                continue;
            }
            cin.ignore(); // Clear input buffer
            
            if (choice < 1 || choice > 5) {
                cout << "ERROR: Choice must be between 1 and 5. Please try again." << endl;
                continue;
            }
            
            switch(choice) {
                case 1: {
                    cout << "Enter car license plate: ";
                    getline(cin, carPlate);
                    if (!carPlate.empty()) {
                        lot.addCar(carPlate);
                    } else {
                        cout << "ERROR: License plate cannot be empty!" << endl;
                    }
                    break;
                }
                case 2: {
                    cout << "Enter car license plate to remove: ";
                    getline(cin, carPlate);
                    if (!carPlate.empty()) {
                        lot.removeCar(carPlate);
                    } else {
                        cout << "ERROR: License plate cannot be empty!" << endl;
                    }
                    break;
                }
                case 3: {
                    lot.displayStatus();
                    break;
                }
                case 4: {
                    int numFloors;
                    cout << "Enter number of floors to add: ";
                    if (!(cin >> numFloors)) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "ERROR: Invalid input! Please enter a valid number." << endl;
                        break;
                    }
                    cin.ignore();
                    if (numFloors > 0) {
                        lot.expandFloors(numFloors);
                    } else {
                        cout << "ERROR: Number of floors must be greater than 0!" << endl;
                    }
                    break;
                }
                case 5: {
                    cout << "Exiting... Thank you!" << endl;
                    return 0;
                }
            }
        } catch (const exception& e) {
            cout << "ERROR: An unexpected error occurred: " << e.what() << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
    
    return 0;
}
