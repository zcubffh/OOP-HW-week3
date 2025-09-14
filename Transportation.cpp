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

    // Getter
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
    string type; // bus / train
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
    Vehicle bus("Route A", 40);
    ExpressBus express("Route B", 30, 60);
    Station station1("Central", "Downtown", "Bus");
    Passenger p1("Alice", 101);

    station1.addSchedule(&bus);
    station1.addSchedule(&express);

    cout << "\nBooking passenger for bus..." << endl;
    if (bus.bookPassenger())
        cout << "Booking successful!" << endl;
    else
        cout << "Bus is full!" << endl;

    cout << "\nBooking passenger for express bus..." << endl;
    if (express.bookPassenger())
        cout << "Booking successful!" << endl;
    else
        cout << "Express bus is full!" << endl;

    cout << "\n--- Passenger Info ---" << endl;
    p1.displayInfo();

    cout << "\n--- Station Info ---" << endl;
    station1.displaySchedules();

    double distance = 120.0; 
    cout << "\nTravel time (Bus): " << bus.calculateTravelTime(distance) << " hours" << endl;
    cout << "Travel time (Express Bus): " << express.calculateTravelTime(distance) << " hours" << endl;

    cout << "\n--- Create Your Own Express Bus ---" << endl;
    string userRoute, userStatus;
    int userCapacity;
    double userSpeed;

    cout << "Enter route: ";
    cin >> userRoute;
    cout << "Enter capacity: ";
    cin >> userCapacity;
    cout << "Enter speed (km/h): ";
    cin >> userSpeed;
    cout << "Enter status (On-Time/Delayed): ";
    cin >> userStatus;

    ExpressBus userExpress(userRoute, userCapacity, userSpeed, userStatus);

    cout << "\nYour Express Bus:" << endl;
    userExpress.displayInfo();
    cout << "Travel time for 100 km: " << userExpress.calculateTravelTime(100) << " hours" << endl;

    return 0;
}
