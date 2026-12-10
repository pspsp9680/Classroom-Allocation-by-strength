
#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace std;

// ==========================================
// STRUCTURE: CLASSROOM REQUEST
// ==========================================

struct Request
{
    string className;
    int strength;
    bool projectorRequired;
    int preferredFloor;
};

// ==========================================
// CLASS: ROOM
// ==========================================

class Room
{
private:

    int roomNumber;
    int capacity;
    int floor;
    bool hasProjector;
    bool isAvailable;
    string assignedClass;

public:

    // Default Constructor
    Room()
    {
        roomNumber = 0;
        capacity = 0;
        floor = 0;
        hasProjector = false;
        isAvailable = true;
        assignedClass = "None";
    }

   
    // Parameterized Constructor
    Room(int number, int cap, int fl, bool projector)
    {
        roomNumber = number;
        capacity = cap;
        floor = fl;
        hasProjector = projector;
        isAvailable = true;
        assignedClass = "None";
    }

    // Getter Functions
    int getRoomNumber() const
    {
        return roomNumber;
    }

    int getCapacity() const
    {
        return capacity;
    }

    int getFloor() const
    {
        return floor;
    }

    bool getProjectorStatus() const
    {
        return hasProjector;
    }

    bool getAvailability() const
    {
        return isAvailable;
    }

    string getAssignedClass() const
    {
        return assignedClass;
    }

    // Occupy Room
    void occupyRoom(const string& className)
    {
        if (!isAvailable)
        {
            throw runtime_error("Room is already occupied!");
        }

        isAvailable = false;
        assignedClass = className;
    }

    // Display Room
    void displayRoom() const
    {
        cout << left
            << setw(12) << roomNumber
            << setw(12) << capacity
            << setw(10) << floor
            << setw(13)
            << (hasProjector ? "Yes" : "No")
            << setw(15)
            << (isAvailable ? "Available" : "Occupied")
            << endl;
    }
};

// ==========================================
// CLASS: ALLOCATION DESK
// ==========================================

class AllocationDesk
{
private:

    // Array of Room Objects
    Room rooms[5];

    // Find Best Suitable Room
    Room* findBestRoom(
        int strength,
        bool checkProjector,
        bool projectorRequired,
        bool checkFloor,
        int preferredFloor)
    {
        Room* bestRoom = nullptr;

        for (int i = 0; i < 5; i++)
        {
            if (!rooms[i].getAvailability())
            {
                continue;
            }

            if (rooms[i].getCapacity() < strength)
            {
                continue;
            }

            if (checkProjector &&
                projectorRequired &&
                !rooms[i].getProjectorStatus())
            {
                continue;
            }

            if (checkFloor &&
                rooms[i].getFloor() != preferredFloor)
            {
                continue;
            }

            // Select smallest suitable room
            if (bestRoom == nullptr ||
                rooms[i].getCapacity() < bestRoom->getCapacity())
            {
                bestRoom = &rooms[i];
            }
        }

        return bestRoom;
    }

    // Common Allocation Function
    void allocateRoom(
        int strength,
        const string& className,
        bool checkProjector = false,
        bool projectorRequired = false,
        bool checkFloor = false,
        int preferredFloor = 0)
    {
        if (strength <= 0)
        {
            throw invalid_argument(
                "Student strength must be greater than zero!");
        }

        if (checkFloor &&
            (preferredFloor < 1 || preferredFloor > 3))
        {
            throw invalid_argument(
                "Invalid floor! Enter floor 1, 2 or 3.");
        }

        Room* selectedRoom = findBestRoom(
            strength,
            checkProjector,
            projectorRequired,
            checkFloor,
            preferredFloor
        );

        if (selectedRoom == nullptr)
        {
            throw runtime_error(
                "No suitable classroom available!");
        }

        
