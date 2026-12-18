#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;
class Person
{
private:
    int id;
    string name;

public:
    Person(int id, string name)
    {
        if (id <= 0)
        {
            cout << "Invalid person id." << endl;
            this->id = 0;
            exit(0);
        }
        else
        {
            this->id = id;
        }
        if (name.empty())
        {
            cout << "Invalid person name." << endl;
            this->name = "Invalid";
            exit(0);
        }
        else
        {
            this->name = name;
        }
    }

    virtual ~Person() {};
    int getID() const
    {
        return id;
    }
    string getName() const
    {
        return name;
    }
};

class Driver : public Person
{
private:
    string licenseNumber;
    string vehicleDetails;
    string vehicleCategory;
    bool availability;
    double rating;
    int activeRideID;

public:
    Driver(int id, string name, string license, string vehicle, string Category, double rating)
        : Person(id, name)
    {
        if (license.empty())
        {
            cout << "Invalid license number." << endl;
            this->licenseNumber = "Invalid";
            exit(0);
        }
        else
        {
            this->licenseNumber = license;
        }
        if (vehicle.empty())
        {
            cout << "Invalid vehicle details." << endl;
            this->vehicleDetails = "Invalid";
            exit(0);
        }
        else
        {
            this->vehicleDetails = vehicle;
        }
        if (Category.empty())
        {
            cout << "Invalid vehicle category." << endl;
            this->vehicleCategory = "Invalid";
            exit(0);
        }
        else
        {
            this->vehicleCategory = Category;
        }
        this->rating = rating;
        this->availability = true;
        this->activeRideID = 0;
    }
    bool isAvailable() const
    {
        return availability && availability == 0;
    }
    string getCategory() const
    {
        return vehicleCategory;
    }
    bool acceptRide(int rideID)
    {
        if (!isAvailable())
        {
            return false;
        }
        activeRideID = rideID;
        return true;
    }
    bool completeRide(int rideID)
    {
        if (activeRideID != rideID)
        {
            return false;
        }
        activeRideID = 0;
        return true;
    }
    bool changeAvailability(bool status)
    {
        if (activeRideID != 0 && status == true)
        {
            return false;
        }
        availability = status;
        return true;
    }

    void display() const
    {
        cout << "\nDriver ID: " << getID()
             << "\nName: " << getName()
             << "\nLicense: " << licenseNumber
             << "\nVehicle: " << vehicleDetails
             << "\nCategory: " << vehicleCategory
             << "\nRating: " << rating
             << "Availibility: "
             << (availability ? "Available" : "Not Available")
             << endl;
    }
};
class Passenger : public Person
{
private:
    string phoneNumber;
    vector<int> rideHistory;

public:
    Passenger(int id, string name, string phone)
        : Person(id, name)
    {
        if (phone.empty())
        {
            cout << "Invalid phone number." << endl;
            this->phoneNumber = "Invalid";
            exit(0);
        }
        else
        {
            this->phoneNumber = phone;
        }
    }
    void requestRide(int rideID)
    {
        rideHistory.push_back(rideID);
    }
    void viewRideHistory() const
    {
        cout << "Passenger: " << getName() << endl;
        if (rideHistory.empty())
        {
            cout << "No ride history." << endl;
            return;
        }
        for (int i = 0; i < rideHistory.size(); i++)
        {
            cout << "Ride ID:" << rideHistory[i] << endl;
        }
    }
    void display() const
    {
        cout<<"\nPassenger ID: "<<getID()
            <<"\nPassenger Name: "<<getName()
            <<"\nPassenger Phone number: "<<phoneNumber
            <<endl;
    }
};
class Ride
{
private:
    int rideID;
    Passenger *passenger;
    Driver *driver;

    string pickupLocation;
    string destination;
    string vehicleCategory;

    double distance;
    double fare;
    string status;

public:
    Ride(int id, Passenger *p, string pickup, string destination, double distance, string category)
    {
        this->rideID = id;
        passenger = p;
        driver = nullptr;

        this->pickupLocation = pickup;
        this->destination = destination;
        this->distance = distance;
        this->vehicleCategory = category;

        fare = 0;
        status = "Requested";

        calculateFare();
    }
    int getID() const
    {
        return rideID;
    }
    string getStatus() const
    {
        return status;
    }
    void calculateFare()
    {
        fare = 50 + distance * 10;
        {
            if (vehicleCategory == "Premium")
            {
                fare *= 1.5;
            }
        }
    }
    bool assignDriver(Driver *d)
    {
        if (status != "Requested")
        {
            return false;
        }
        if (d == nullptr)
        {
            return false;
        }
        if (d->getCategory() != vehicleCategory)
        {
            return false;
        }
        if (!d->acceptRide(rideID))
        {
            return false;
        }
        driver = d;
        status = "Assigned";
        return true;
    }

    bool startRide()
    {
        if (status != "Assigned")
        {
            return false;
        }
        status = "In Progress";
        return true;
    }

    bool completeRide()
    {
        if (status != "In Progress")
        {
            return false;
        }
        if (driver == nullptr)
        {
            return false;
        }
        if (!driver->completeRide(rideID))
        {
            return false;
        }

        status = "Completed";
        return true;
    }

    bool cancelRide()
    {
        {
            if (status == "Completed" || status == "Cancelled")
                return false;
        }

        if (driver != nullptr)
        {
            if (!driver->completeRide(rideID))
            {
                return false;
            }
        }

        status = "Cancelled";
        return true;
    }
    void display() const
    {
        cout << "\nRide ID: " << rideID;
        cout << "\nPassenger: " << passenger->getName();
        if (driver != nullptr)
        {
            cout << "\nDriver: " << driver->getName();
        }
        else
        {
            cout << "\nDriver: Not Assigned";
        }
        cout << "\nPickup: " << pickupLocation;
        cout << "\nDestination: " << destination;
        cout << "\nDistance: " << distance;
        cout << "\nVehicle Category: " << vehicleCategory;
        cout << "\nFare: " << fare;
        cout << "\nStatus: " << status;
    }
};

class RideService
{
private:
    vector<unique_ptr<Driver>> drivers;
    vector<unique_ptr<Passenger>> passengers;
    vector<unique_ptr<Ride>> rides;

    bool idExists(int id) const
    {
        for (const auto &d : drivers)
        {
            if (d->getID() == id)
            {
                return true;
            }
        }
        for (const auto &p : passengers)
        {
            if (p->getID() == id)
            {
                return true;
            }
        }
        for (const auto &r : rides)
        {
            if (r->getID() == id)
            {
                return true;
            }
        }

        return false;
    }

    Driver *findDriver(int id) const
    {
        for (const auto &d : drivers)
        {
            if (d->getID() == id)
            {
                return d.get();
            }
        }
        return nullptr;
    };
    Passenger *findPassenger(int id) const
    {
        for (const auto &p : passengers)
        {
            if (p->getID() == id)
            {
                return p.get();
            }
        }
        return nullptr;
    }
    Ride *findRide(int id) const
    {
        for (const auto &r : rides)
        {
            if (r->getID() == id)
            {
                return r.get();
            }
        }
        return nullptr;
    }

public:
    bool registerDriver(int id, string name,
                        string licence, string vehicle,
                        string category, double rating)
    {
        if (id <= 0 || idExists(id) || name.empty())
        {
            return false;
        }
        if (licence.empty() || vehicle.empty())
        {
            return false;
        }
        if (category != "Economy" && category != "Premium")
        {
            return false;
        }
        if (!(rating >= 0 && rating <= 5))
        {
            return false;
        }
        drivers.push_back(make_unique<Driver>(id, name, licence, vehicle, category, rating));
        return true;
    }

    bool registerPassenger(int id, string name, string phone)
    {
        if (id <= 0 || idExists(id) || name.empty())
        {
            return false;
        }
        passengers.push_back(make_unique<Passenger>(id, name, phone));
        return true;
    }
    bool requestRide(int rideID, int passengerID, string pickup,
                     string destination, double distance, string category)
    {
        Passenger *p = findPassenger(passengerID);
        if (rideID <= 0 || idExists(rideID))
        {
            return false;
        }
        if (p == nullptr)
        {
            return false;
        }
        if (pickup.empty() || destination.empty())
        {
            return false;
        }
        if (!(distance > 0))
        {
            return false;
        }
        if (category != "Economy" && category != "Premium")
        {
            return false;
        }
        rides.push_back(make_unique<Ride>(rideID, p, pickup, destination, distance, category));
        p->requestRide(rideID);
        return true;
    }
    bool assignRide(int rideID, int driverID)
    {
        Ride *r = findRide(rideID);
        Driver *d = findDriver(driverID);
        if (r == nullptr || d == nullptr)
        {
            return false;
        }
        return r->assignDriver(d);
    }

    bool startRide(int rideID)
    {
        Ride *r = findRide(rideID);
        if (r == nullptr)
        {
            return false;
        }
        r->startRide();
    }

    bool completeRide(int rideID)
    {
        Ride *r = findRide(rideID);
        if (r == nullptr)
        {
            return false;
        }
        r->completeRide();
    }

    bool cancelRide(int rideID)
    {
        Ride *r = findRide(rideID);
        if (r == nullptr)
        {
            return false;
        }
        r->cancelRide();
    }

    bool changeDriverAvailability(int driverID, bool available)
    {
        Driver *d = findDriver(driverID);
        if (d == nullptr)
        {
            return false;
        }
        return d->changeAvailability(available);
    }

    void displayDrivers() const
    {
        for (const auto &d : drivers)
        {
            d->display();
        }
    }
    void displayRide() const
    {
        for (const auto &r : rides)
        {
            r->display();
        }
    }
    void displayPassenger() const
    {
        for(const auto& p: passengers)
        {
            p->display();
        }
    }
    void viewHistory(int passengerID) const
    {
        Passenger *p = findPassenger(passengerID);
        if (p == nullptr)
        {
            cout << "Passenger not found." << endl;
            return;
        }
        p->viewRideHistory();
    }
};
void test(string message, bool result, bool expected = true)
{
    if (result == expected)
    {
        cout << "[Pass]" << message << endl;
    }
    else
    {
        cout << "[Fail]" << message << endl;
    }
}
int main()
{

    RideService service;
    cout << "\n===== REGISTER DRIVERS =====\n";

    test("Register Ali",
         service.registerDriver(
             1, "Ali", "LIC101", "Toyota",
             "Economy", 4.8
         ));

    test("Register Sara",
         service.registerDriver(
             2, "Sara", "LIC102", "Honda",
             "Premium", 4.9
         ));

    // TEST 2: REGISTER PASSENGERS

    cout << "\n===== REGISTER PASSENGERS =====\n";

    test("Register Ahmed",
         service.registerPassenger(
             3, "Ahmed", "03001111111"
         ));

    test("Register Ayesha",
         service.registerPassenger(
             4, "Ayesha", "03002222222"
         ));

    // TEST 3: INVALID REGISTRATION

    cout << "\n===== INVALID REGISTRATION =====\n";

    test("Reject Duplicate ID",
         service.registerPassenger(
             1, "Usman", "0300"
         ), false);

    test("Reject Empty Name",
         service.registerPassenger(
             5, "", "0300"
         ), false);

    service.displayPassenger();
    // TEST 4: REQUEST RIDE

    cout << "\n===== REQUEST RIDE =====\n";

    test("Request Ride 101",
         service.requestRide(
             101, 3, "Home", "College",
             5, "Economy"
         ));

    // TEST 5: ASSIGN DRIVER

    cout << "\n===== ASSIGN DRIVER =====\n";

    test("Assign Ali to Ride 101",
         service.assignRide(101, 1));

    // TEST 6: BUSY DRIVER

    cout << "\n===== BUSY DRIVER TEST =====\n";

    test("Request Ride 102",
         service.requestRide(
             102, 4, "Mall", "Park",
             3, "Economy"
         ));

    test("Reject Busy Driver",
         service.assignRide(102, 1),
         false);
        // TEST 7: INVALID STATUS TRANSITION

    cout << "\n===== INVALID STATUS TEST =====\n";

    test("Cannot Start Unassigned Ride",
         service.startRide(102),
         false);

    // TEST 8: START RIDE

    cout << "\n===== START RIDE =====\n";

    test("Start Ride 101",
         service.startRide(101));

    test("Cannot Start Again",
         service.startRide(101),
         false);

    // TEST 9: COMPLETE RIDE

    cout << "\n===== COMPLETE RIDE =====\n";

    test("Complete Ride 101",
         service.completeRide(101));

    test("Cannot Complete Again",
         service.completeRide(101),
         false);

    test("Cannot Cancel Completed Ride",
         service.cancelRide(101),
         false);

    // TEST 10: AVAILABLE DRIVER AGAIN

    cout << "\n===== DRIVER AVAILABLE AGAIN =====\n";

    test("Assign Ali to Ride 102",
         service.assignRide(102, 1));

    cout << "\n===== CANCEL RIDE =====\n";

    test("Cancel Ride 102",
         service.cancelRide(102));

    test("Cannot Assign Cancelled Ride",
         service.assignRide(102, 1),
         false);

    test("Cannot Cancel Again",
         service.cancelRide(102),
         false);

    // TEST 12: PREMIUM RIDE

    cout << "\n===== PREMIUM RIDE =====\n";

    test("Request Ride 103",
         service.requestRide(
             103, 3, "Station", "Airport",
             12, "Premium"
         ));

    test("Assign Sara",
         service.assignRide(103, 2));

    test("Start Ride 103",
         service.startRide(103));

    test("Cancel In Progress Ride",
         service.cancelRide(103));

    // TEST 13: INVALID DISTANCE

    test("Assign Sara",
         service.assignRide(103, 2));

    test("Start Ride 103",
         service.startRide(103));

    test("Cancel In Progress Ride",
         service.cancelRide(103));

    // TEST 13: INVALID DISTANCE

    cout << "\n===== INVALID DISTANCE =====\n";

    test("Reject Zero Distance",
         service.requestRide(
             104, 3, "A", "B",
             0, "Economy"
         ), false);

    test("Reject Negative Distance",
         service.requestRide(
             105, 3, "A", "B",
             -5, "Economy"
         ), false);

    // TEST 14: DRIVER AVAILABILITY

    cout << "\n===== DRIVER AVAILABILITY =====\n";

    test("Make Ali Unavailable",
         service.changeDriverAvailability(1, false));

    test("Request Ride 106",
         service.requestRide(
             106, 4, "Home", "Mall",
             4, "Economy"
         ));

    test("Reject Unavailable Driver",
         service.assignRide(106, 1),
         false);

    test("Make Ali Available",
         service.changeDriverAvailability(1, true));

    test("Assign Available Ali",
         service.assignRide(106, 1));

    test("Reject Making Busy Ali Available",
         service.changeDriverAvailability(1, true),
         false);

    test("Reject Completion Before Start",
         service.completeRide(106),
         false);

    // FINAL DISPLAY

    cout << "\n===== ALL DRIVERS =====\n";
    service.displayDrivers();

    cout << "\n===== ALL RIDES =====\n";
    service.displayRide();

    cout << "\n===== PASSENGER HISTORY =====\n";

    service.viewHistory(3);
    service.viewHistory(4);

    return 0;
}