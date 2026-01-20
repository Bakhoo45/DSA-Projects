#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include <list>
#include <string>
#include <algorithm>

using namespace std;

struct Car {
    string licensePlate;
    int floorNumber;
    int position;
    
    Car(string plate = "", int floor = -1, int pos = -1)
        : licensePlate(plate), floorNumber(floor), position(pos) {}
};

class ParkingLot {
private:
    int maxCarsPerFloor;
    vector<stack<string>> floors;  // Dynamic array of stacks for each floor
    queue<string> entryQueue;      // Queue for cars entering
    list<string> overflowWaitlist; // Linked list for overflow
    vector<Car> carDetails;        // Dynamic array maintaining car details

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
                carDetails.push_back(Car(cars[pos], i, pos));
            }
        }
    }
    
public:
    ParkingLot(int n) : maxCarsPerFloor(n) {
        floors.push_back(stack<string>()); // Initialize first floor
    }
    
    // Check if parking lot is completely full
    bool isParkingLotFull() {
        for (const auto& floor : floors) {
            if (floor.size() < maxCarsPerFloor) {
                return false;
            }
        }
        return true;
    }
    
    // Find first available floor
    int findAvailableFloor() {
        for (int i = 0; i < floors.size(); i++) {
            if (floors[i].size() < maxCarsPerFloor) {
                return i;
            }
        }
        return -1; // No floor available
    }
    
    // Add a car to the parking lot
    void addCar(string licensePlate) {
        entryQueue.push(licensePlate);
        // Do not auto-park; keep arrival order visible in the entry queue.
    }
    
    // Process entry queue and park cars
    void parkCarsFromQueue() {
        while (!entryQueue.empty()) {
            int floorNum = findAvailableFloor();
            
            if (floorNum != -1) {
                string car = entryQueue.front();
                entryQueue.pop();
                
                floors[floorNum].push(car);
                
                cout << "Car " << car << " parked on Floor " << (floorNum + 1) << endl;
            } else {
                // Parking lot full, move remaining queue to overflow
                while (!entryQueue.empty()) {
                    string car = entryQueue.front();
                    entryQueue.pop();
                    overflowWaitlist.push_back(car);
                    cout << "Car " << car << " added to overflow waitlist." << endl;
                }
            }
        }

        // Refresh car details after any parking changes.
        rebuildCarDetails();
    }
    
    // Remove a car from the parking lot
    void removeCar(string licensePlate) {
        bool found = false;
        
        // Search for car in floors
        for (int i = 0; i < floors.size(); i++) {
            stack<string> tempStack;
            
            while (!floors[i].empty()) {
                string car = floors[i].top();
                floors[i].pop();
                
                if (car == licensePlate) {
                    found = true;
                    cout << "Car " << licensePlate << " removed from Floor " << (i + 1) << endl;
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
            entryQueue.push(waitingCar);
            parkCarsFromQueue();
        }

        // Refresh car details after removal (and any subsequent parking).
        rebuildCarDetails();
    }
    
    // Expand parking lot with new floor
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
                entryQueue.push(car);
            }
            parkCarsFromQueue();
        }
    }
    
    // Display parking lot status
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
        cout << "\nEntry Queue (" << entryQueue.size() << " cars): ";
        if (entryQueue.empty()) {
            cout << "Empty";
        } else {
            queue<string> tempQueue = entryQueue;
            while (!tempQueue.empty()) {
                cout << tempQueue.front() << " ";
                tempQueue.pop();
            }
        }
        cout << endl;
        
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
                 << ", Position " << (car.position + 1) << endl;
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
            cout << "5. Park waiting cars (process entry queue)" << endl;
            cout << "6. Exit" << endl;
            cout << "Enter your choice (1-6): ";
            
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "ERROR: Invalid input! Please enter a number between 1 and 5." << endl;
                continue;
            }
            cin.ignore(); // Clear input buffer
            
            if (choice < 1 || choice > 6) {
                cout << "ERROR: Choice must be between 1 and 6. Please try again." << endl;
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
                    lot.parkCarsFromQueue();
                    break;
                }
                case 6: {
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
