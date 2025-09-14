#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Vehicle {
protected:
    string route;
    int capacity;
    int currentPassengers;
    string status; 

public:
    Vehicle(string r, int c, string st = "On-Time") {
        route = r;
        capacity = c;
        status = st;
        currentPassengers = 0;
    }

    string getRoute() { return route; }
    int getCapacity() { return capacity; }
    int getCurrentPassengers() { return currentPassengers; }
    string getStatus() { return status; }

    bool bookPassenger() {
        if (currentPassengers < capacity) {
            currentPassengers++;
            return true;
        }
        return false;
    }

    virtual double calculateTravelTime(double distance, double speed = 40) {
        return distance / speed;
    }

    virtual void displayInfo() {
        cout << "Route: " << route
             << " | Capacity: " << capacity
             << " | Booked: " << currentPassengers
             << " | Status: " << status << endl;
    }
};

class ExpressBus : public Vehicle {
private:
    double speed;

public:
    ExpressBus(string r, int c, double s, string st = "On-Time")
        : Vehicle(r, c, st), speed(s) {}

    double calculateTravelTime(double distance, double baseSpeed = 40) override {
        return distance / (speed * 1.2);
    }

    void displayInfo() override {
        cout << "[Express Bus] Route: " << route
             << " | Capacity: " << capacity
             << " | Booked: " << currentPassengers
             << " | Speed: " << speed
             << " km/h | Status: " << status << endl;
    }
};

class Passenger {
private:
    string name;
    int id;

public:
    Passenger(string n, int i) {
        name = n;
        id = i;
    }

    void displayInfo() {
        cout << "Passenger: " << name
             << " | ID: " << id << endl;
    }
};

class Station {
private:
    string name;
    string location;
    string type;
    vector<Vehicle*> schedules;

public:
    Station(string n, string l, string t) {
        name = n;
        location = l;
        type = t;
    }

    bool addSchedule(Vehicle* v) {
        if (schedules.size() < 10) {
            schedules.push_back(v);
            return true;
        }
        return false;
    }

    void displaySchedules() {
        cout << "\nStation: " << name
             << " | Location: " << location
             << " | Type: " << type << endl;
        cout << "Schedules:" << endl;
        for (auto v : schedules) {
            v->displayInfo();
        }
    }
};

int main() {
    cout << "===== TESTING PUBLIC TRANSPORT SYSTEM =====\n";

    Vehicle bus("Route A", 2);
    ExpressBus express("Route B", 1, 60);
    Station central("Central Station", "Downtown", "Bus");
    Passenger p1("Alice", 101);
    Passenger p2("Bob", 102);

    cout << "\n--- Testing Schedule ---" << endl;
    for (int i = 0; i < 11; i++) {
        if (central.addSchedule(&bus))
            cout << "Added schedule " << i + 1 << endl;
        else
            cout << "Schedule limit reached (cannot add more)!" << endl;
    }
    central.displaySchedules();

    cout << "\n--- Testing Booking Bus ---" << endl;
    if (bus.bookPassenger()) cout << "Alice booked successfully!" << endl;
    if (bus.bookPassenger()) cout << "Bob booked successfully!" << endl;
    if (!bus.bookPassenger()) cout << "Booking failed: Bus is full!" << endl;
    bus.displayInfo();

    cout << "\n--- Testing Booking Express Bus ---" << endl;
    if (express.bookPassenger()) cout << "Alice booked Express successfully!" << endl;
    if (!express.bookPassenger()) cout << "Booking failed: Express bus is full!" << endl;
    express.displayInfo();

    cout << "\n--- Passenger Info ---" << endl;
    p1.displayInfo();
    p2.displayInfo();

    double distance = 120;
    cout << "\n--- Testing Travel Time ---" << endl;
    cout << "Bus time (120km): " << bus.calculateTravelTime(distance) << " hours" << endl;
    cout << "Express time (120km): " << express.calculateTravelTime(distance) << " hours" << endl;

    cout << "\n===== END TESTING =====\n";
    return 0;
}
