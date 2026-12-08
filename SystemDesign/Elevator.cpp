#include <bits/stdc++.h>
using namespace std;
#include <chrono>

enum class Direction {
    UP, DOWN, IDLE
};

class Elevator {
private:
    int id;
    int currentFloor;
    Direction direction;

    // Separate sets keep stops ordered in both directions.
    set<int> upRequests;
    set<int, greater<int>> downRequests;

public:
    Elevator(int id, int floor) {
        this->id = id;
        currentFloor = floor;
        direction = Direction::IDLE;
    }

    int getCurrentFloor() const {
        return currentFloor;
    }

    Direction getDirection() const {
        return direction;
    }

    int getId() const {
        return id;
    }

    void addRequest(int floor) {
        if (floor > currentFloor) {
            upRequests.insert(floor);
        } else if (floor < currentFloor) {
            downRequests.insert(floor);
        }
    }

    // Add a hall call with its desired direction.
    void addHallRequest(int floor, Direction requestedDirection) {
        if (requestedDirection == Direction::UP) {
            upRequests.insert(floor);
        } else if (requestedDirection == Direction::DOWN) {
            downRequests.insert(floor);
        }
    }

    void moveOneStep() {
        if (direction == Direction::IDLE) {
            if (!upRequests.empty()) {
                direction = Direction::UP;
            } else if (!downRequests.empty()) {
                direction = Direction::DOWN;
            } else {
                return;
            }
        }

        if (direction == Direction::UP) {
            if (upRequests.empty()) {
                direction = downRequests.empty()
                    ? Direction::IDLE : Direction::DOWN;
                return;
            }

            currentFloor++;

            if (upRequests.count(currentFloor)) {
                cout << "Elevator " << id
                     << " stops at " << currentFloor << endl;
                upRequests.erase(currentFloor);
            }
        }

        else if (direction == Direction::DOWN) {
            if (downRequests.empty()) {
                direction = upRequests.empty()
                    ? Direction::IDLE : Direction::UP;
                return;
            }

            currentFloor--;

            if (downRequests.count(currentFloor)) {
                cout << "Elevator " << id
                     << " stops at " << currentFloor << endl;
                downRequests.erase(currentFloor);
            }
        }
    }

    bool isIdle() const {
        return direction == Direction::IDLE &&
               upRequests.empty() &&
               downRequests.empty();
    }
};

class ElevatorSystem {
private:
    vector<Elevator> elevators;

public:
    ElevatorSystem(int count) {
        for (int i = 0; i < count; i++) {
            elevators.emplace_back(i + 1, 0);
        }
    }

    void requestElevator(int floor,
                         Direction requestedDirection) {

        int bestIndex = -1;
        int minDistance = INT_MAX;

        for (int i = 0; i < elevators.size(); i++) {
            auto& elevator = elevators[i];

            // Simple baseline: prioritize idle elevators.
            if (elevator.isIdle()) {
                int distance = abs(
                    elevator.getCurrentFloor() - floor
                );

                if (distance < minDistance) {
                    minDistance = distance;
                    bestIndex = i;
                }
            }
        }

        if (bestIndex == -1) {
            cout << "No idle elevator available\n";
            return;
        }

        elevators[bestIndex].addHallRequest(
            floor, requestedDirection
        );

        cout << "Assigned Elevator "
             << elevators[bestIndex].getId() << endl;
    }
};

void solve() {
    auto start = chrono::high_resolution_clock::now();

    ElevatorSystem system(2); // Creates 2 idle elevators at floor 0

    system.requestElevator(3, Direction::UP);   // Assigns Elevator 1
    system.requestElevator(5, Direction::DOWN); // Assigns Elevator 2
    system.requestElevator(2, Direction::UP);   // Prints "No idle elevator available"

    auto stop = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::nanoseconds>(stop - start);
    cout << "\n\nTime taken: " << duration.count() << " ns\n";
}


signed main() {
    #ifndef ONLINE_JUDGE
    freopen("./input.txt", "r", stdin);
    freopen("./output.txt", "w", stdout);
    #endif

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}