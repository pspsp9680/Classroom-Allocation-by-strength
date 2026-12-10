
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
        selectedRoom->occupyRoom(className);

        cout << "\n========================================\n";
        cout << "       CLASSROOM ALLOCATED!\n";
        cout << "========================================\n";

        cout << "Class Name : " << className << endl;
        cout << "Room Number: "
            << selectedRoom->getRoomNumber() << endl;
        cout << "Capacity   : "
            << selectedRoom->getCapacity() << endl;
        cout << "Floor      : "
            << selectedRoom->getFloor() << endl;
        cout << "Projector  : "
            << (selectedRoom->getProjectorStatus()
                ? "Yes" : "No") << endl;

        cout << "========================================\n";
    }

public:

    // Constructor
    AllocationDesk()
    {
        rooms[0] = Room(101, 40, 1, true);
        rooms[1] = Room(102, 30, 1, false);
        rooms[2] = Room(201, 60, 2, true);
        rooms[3] = Room(202, 50, 2, false);
        rooms[4] = Room(301, 80, 3, true);
    }

    // ======================================
    // FUNCTION OVERLOADING
    // ======================================

    // 1. Allocation by Student Strength
    void allocate(int strength, const string& className)
    {
        cout << "\nSearching classroom by strength...\n";

        allocateRoom(strength, className);
    }

    // 2. Allocation by Strength and Projector
    void allocate(
        int strength,
        bool projectorRequired,
        const string& className)
    {
        cout << "\nSearching classroom by strength and projector...\n";

        allocateRoom(
            strength,
            className,
            true,
            projectorRequired
        );
    }

    // 3. Allocation by Strength and Floor
    void allocate(
        int strength,
        int preferredFloor,
        const string& className)
    {
        cout << "\nSearching classroom by strength and floor...\n";

        allocateRoom(
            strength,
            className,
            false,
            false,
            true,
            preferredFloor
        );
    }

    // ======================================
    // DISPLAY ALL ROOMS
    // ======================================

    void displayRooms() const
    {
        cout << "\n========== CLASSROOM DETAILS ==========\n\n";

        cout << left
            << setw(12) << "Room No."
            << setw(12) << "Capacity"
            << setw(10) << "Floor"
            << setw(13) << "Projector"
            << setw(15) << "Status"
            << endl;

        cout << string(62, '-') << endl;

        for (int i = 0; i < 5; i++)
        {
            rooms[i].displayRoom();
        }
    }




        
